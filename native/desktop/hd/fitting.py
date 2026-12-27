"""Fit authored shapes to the disc's pixels.

A person decides what a picture is made of: which typeface, which strokes, which corners. The solver
here only finds where those shapes lie, by drawing them at the disc's size and comparing. It moves
points but never adds a shape, so it cannot invent detail. Straight edges stay straight, upright
ones upright, and smooth curves smooth.

A shape is a list of parts that may overlap. A part is a filled outline, or a round-ended stroke if
it has a width. Its contours are lists of points (x, y, kind) with y down, where kind is "line" or
"curve" for the end of a segment and "off" for the two handles before a curve's end.
"""

import re
from dataclasses import dataclass, replace
from functools import lru_cache
from pathlib import Path

import numpy as np
from fontTools import t1Lib
from fontTools.pens.basePen import BasePen
from fontTools.pens.boundsPen import BoundsPen
from lettering import face
from scipy.ndimage import gaussian_filter
from scipy.optimize import least_squares
from scipy.special import ndtr

# Ghostscript's free cuts of Helvetica. fontconfig does not list them.
NIMBUS = Path("/usr/share/ghostscript/Resource/Font")
NAMES = {"·": "periodcentered", ".": "period", "-": "hyphen", ":": "colon", "_": "underscore"}
NAMES |= dict(zip("0123456789", "zero one two three four five six seven eight nine".split(), strict=True))
CAP = 729  # Height of the capitals in Nimbus Sans.
# An edge that lies exactly between two pixels gives the solver no slope to follow, so it first
# compares both pictures blurred by this many pixels.
SOFT = 0.8
# A pixel averages the picture over its square, which blurs an edge about this much.
PIXEL = 0.29


@dataclass(frozen=True)
class Part:
    contours: tuple
    width: float | None = None


class Collect(BasePen):
    def __init__(self, glyphs):
        super().__init__(glyphs)
        self.contours = []

    def _moveTo(self, p):
        self.contours.append([(*p, "line")])

    def _lineTo(self, p):
        self.contours[-1].append((*p, "line"))

    def _curveToOne(self, a, b, c):
        self.contours[-1] += [(*a, "off"), (*b, "off"), (*c, "curve")]


def closed(contour):
    """Drop a start that repeats at the end, but keep how the last segment gets there."""
    if len(contour) > 1 and np.allclose(contour[0][:2], contour[-1][:2]):
        return [contour[-1], *contour[1:-1]]
    return contour


@lru_cache(maxsize=8)
def nimbus(style):
    return t1Lib.T1Font(str(NIMBUS / f"NimbusSans-{style}")).getGlyphSet()


def glyph(char, style):
    """A letter with its baseline at 0, in units of the height of the capitals."""
    glyphs = nimbus(style)
    pen = Collect(glyphs)
    glyphs[NAMES.get(char, char)].draw(pen)
    return [Part(tuple([(x / CAP, -y / CAP, kind) for x, y, kind in closed(c)] for c in pen.contours))]


def letter(char, family, style):
    """The same from an installed font."""
    font = face(family, style)
    glyphs = font.getGlyphSet()
    pen = BoundsPen(glyphs)
    names = font.getBestCmap()
    glyphs[names[ord("H")]].draw(pen)
    cap = pen.bounds[3]
    pen = Collect(glyphs)
    glyphs[names[ord(char)]].draw(pen)
    return [Part(tuple([(x / cap, -y / cap, kind) for x, y, kind in closed(c)] for c in pen.contours))]


def bounds(shape):
    spots = np.array([p[:2] for part in shape for c in part.contours for p in c])
    return (*spots.min(0).tolist(), *spots.max(0).tolist())


def drawn(text, width=None):
    """A shape from SVG path data with the commands M, L, C and Z. Every M starts a stroke if there is
    a width. Otherwise it starts a part, except right after a Z on the same line, where it cuts a hole."""
    parts = []
    for line in text.strip().splitlines():
        contours = []
        for command, numbers in re.findall(r"([MLC])([^MLCZ]*)", line):
            p = np.array(numbers.split(), float).reshape(-1, 2)
            if command == "M":
                contours.append([(*p[0], "line")])
            elif command == "L":
                contours[-1] += [(*q, "line") for q in p]
            else:
                contours[-1] += [(*q, ("off", "off", "curve")[i % 3]) for i, q in enumerate(p)]
        if width:
            parts += [Part((c,), width) for c in contours]
        elif contours:
            parts.append(Part(tuple(closed(c) for c in contours)))
    return parts


def moved(shape, sx=1.0, sy=1.0, x=0.0, y=0.0):
    return [
        Part(
            tuple([(px * sx + x, py * sy + y, kind) for px, py, kind in c] for c in part.contours),
            part.width and part.width * (sx * sy) ** 0.5,
        )
        for part in shape
    ]


@lru_cache(maxsize=4)
def curve(steps):
    t = np.linspace(0, 1, steps + 1)[1:, None]
    return np.hstack([(1 - t) ** 3, 3 * t * (1 - t) ** 2, 3 * t * t * (1 - t), t**3])


def pieces(kinds, stroke, steps):
    """A contour as straight pieces: two matrices that make their start and end points from its points."""
    ends = [i for i, k in enumerate(kinds) if k != "off"]
    unit = np.eye(len(kinds))
    parts = [unit[ends[:1]]] if stroke else []
    pairs = zip(ends[:-1], ends[1:], strict=True) if stroke else zip([ends[-1], *ends[:-1]], ends, strict=True)
    for before, i in pairs:
        parts.append(curve(steps) @ unit[[before, i - 2, i - 1, i]] if kinds[i] == "curve" else unit[[i]])
    way = np.concatenate(parts)
    return (way[:-1], way[1:]) if stroke else (np.roll(way, 1, 0), way)


def inside(a, b, width, x, y):
    """How far the points lie inside one part made of the pieces a to b, negative outside.

    Also returns the piece that is nearest to each point, how far along it (0 to 1), and the
    direction in which that spot has to move for the depth to grow.
    """
    result, piece, along = np.empty(len(x)), np.empty(len(x), int), np.empty(len(x))
    away = np.empty((len(x), 2))
    d = b - a
    length = np.maximum((d * d).sum(1), 1e-12)
    normal = np.stack([d[:, 1], -d[:, 0]], 1) / np.sqrt(length)[:, None]
    for i in range(0, len(x), 4096):
        at = slice(i, i + 4096)
        px, py = x[at, None] - a[:, 0], y[at, None] - a[:, 1]
        t = np.clip((px * d[:, 0] + py * d[:, 1]) / length, 0, 1)
        off = (px - t * d[:, 0]) ** 2 + (py - t * d[:, 1]) ** 2
        j = off.argmin(1)
        rows = np.arange(len(j))
        near, t = np.sqrt(off[rows, j]), t[rows, j]
        out = np.stack([px[rows, j] - t * d[j, 0], py[rows, j] - t * d[j, 1]], 1)
        if width:
            sign = np.full(len(j), -1)
            result[at] = width / 2 - near
        else:
            side = d[:, 0] * py - d[:, 1] * px
            up, down = (py >= 0) & (py < d[:, 1]), (py < 0) & (py >= d[:, 1])
            sign = np.where((up & (side > 0)).sum(1) - (down & (side < 0)).sum(1), 1, -1)
            result[at] = near * sign
        touching = near < 1e-6
        out[touching] = normal[j[touching]]
        away[at] = out / np.maximum(np.hypot(*out.T), 1e-12)[:, None] * -sign[:, None]
        piece[at], along[at] = j, t
    return result, piece, along, away


def depth(shape, x, y, steps=24):
    """How far the points (x, y) lie inside the shape, negative outside."""
    best = np.full(len(x), -np.inf)
    for part in shape:
        a, b = [], []
        for c in part.contours:
            points = np.array([p[:2] for p in c], float)
            one, two = pieces([p[2] for p in c], part.width, steps)
            a.append(one @ points)
            b.append(two @ points)
        best = np.maximum(best, inside(np.concatenate(a), np.concatenate(b), part.width, x, y)[0])
    return best


def depths(shape, size, scale=1, reach=None):
    """depth for every pixel of a picture of size times scale, in the disc's pixels.

    Pixels more than reach outside the shape's bounds are only marked as far away, to save time.
    """
    w, h = size[0] * scale, size[1] * scale
    result = np.full((h, w), -1e3)
    for part in shape:
        spots = np.array([p[:2] for c in part.contours for p in c])
        room = (2 if reach is None else reach) + (part.width or 0)
        left, top = np.maximum(((spots.min(0) - room) * scale).astype(int), 0)
        right, bottom = np.minimum(((spots.max(0) + room) * scale).astype(int) + 1, (w, h))
        if right > left and bottom > top:
            y, x = (np.mgrid[top:bottom, left:right] + 0.5) / scale
            found = depth([part], x.ravel(), y.ravel()).reshape(x.shape)
            result[top:bottom, left:right] = np.maximum(result[top:bottom, left:right], found)
    return result


def coverage(shape, size, scale=1):
    """The share of each pixel that the shape covers, for a picture of size times scale."""
    return np.clip(depths(shape, size, scale) * scale + 0.5, 0, 1)


def spots_of(target):
    h, w = target.shape
    return (v.ravel() for v in np.mgrid[:h, :w] + 0.5)


def place(shape, target, start, reach=6):
    """The (sx, sy, x, y) near start that lay the whole shape best over the pixels of target."""
    y, x = spots_of(target)
    near = depth(moved(shape, *start), x, y, 6) > -reach
    x, y = x[near], y[near]
    want = gaussian_filter(target, SOFT, mode="nearest").ravel()[near]

    def miss(p):
        return ndtr(depth(moved(shape, *p), x, y, 6) / np.hypot(SOFT, PIXEL)) - want

    return tuple(least_squares(miss, start, x_scale=(1, 1, 1, 1), diff_step=1e-4).x)


def refine(shape, target, stiff=0.06, reach=3, blur=0.0):
    """Move the points of a shape until it covers the pixels of target (0 to 1) as on the disc.

    stiff is the price of moving a point. Only pixels within reach of the outline are compared, so
    other things in the picture do not pull at it. blur is how soft the disc's own edges are. Returns
    the shape and the root mean square difference that is left.
    """
    y, x = spots_of(target)
    near = np.abs(depth(shape, x, y)) < reach
    x, y, want = x[near], y[near], target.ravel()[near]
    blurred = gaussian_filter(target, SOFT, mode="nearest").ravel()[near]
    start = np.array([p[:2] for part in shape for c in part.contours for p in c], float)
    widths = np.array([part.width for part in shape if part.width], float)
    level, upright, smooth = [], [], []
    layout, first, total = [], 0, len(start)
    for part in shape:
        a, b = [], []
        for c in part.contours:
            kinds, n = [p[2] for p in c], len(c)
            for pile, ends in zip((a, b), pieces(kinds, part.width, 12), strict=True):
                wide = np.zeros((len(ends), total))
                wide[:, first : first + n] = ends
                pile.append(wide)
            for i in range(n - 1 if part.width else n):
                here, after = first + i, first + (i + 1) % n
                step = start[after] - start[here]
                # Straight edges, and handles that leave a curve's extremes along an axis.
                if abs(step[1]) < 1e-3 * abs(step[0]):
                    level.append((here, after))
                elif abs(step[0]) < 1e-3 * abs(step[1]):
                    upright.append((here, after))
                before = first + (i - 1) % n
                if kinds[i] != "off" and "off" in (kinds[i - 1], kinds[(i + 1) % n]) and (i or not part.width):
                    one, two = start[here] - start[before], start[after] - start[here]
                    if one @ two > 0.99 * np.hypot(*one) * np.hypot(*two):
                        smooth.append((before, here, after))
            first += n
        layout.append((np.concatenate(a), np.concatenate(b), bool(part.width)))
    level, upright = np.array(level, int).reshape(-1, 2), np.array(upright, int).reshape(-1, 2)
    smooth = np.array(smooth, int).reshape(-1, 3)

    def deep(p, slope=False):
        """The depth of every pixel, or how it changes with every number in p."""
        points, width = p[: 2 * total].reshape(-1, 2), p[2 * total :]
        best, change, nth = np.full(len(x), -np.inf), np.zeros((len(x), len(p))) if slope else None, 0
        for one, two, stroke in layout:
            w = width[nth] if stroke else None
            found, piece, along, away = inside(one @ points, two @ points, w, x, y)
            wins = found > best
            best[wins] = found[wins]
            if slope:
                share = one[piece[wins]] * (1 - along[wins, None]) + two[piece[wins]] * along[wins, None]
                rows = np.zeros((wins.sum(), len(p)))
                rows[:, : 2 * total] = (share[:, :, None] * away[wins, None, :]).reshape(len(rows), -1)
                if stroke:
                    rows[:, 2 * total + nth] = 0.5
                change[wins] = rows
            nth += stroke
        return change if slope else best

    def shade(found, width, slope=False):
        """The brightness at a depth for an edge blurred by width, or an exact one for 0."""
        if width:
            width = np.hypot(width, PIXEL)
            return np.exp(-((found / width) ** 2) / 2) / (width * np.sqrt(2 * np.pi)) if slope else ndtr(found / width)
        return (np.abs(found) < 0.5).astype(float) if slope else np.clip(found + 0.5, 0, 1)

    def rules(p):
        points = p[: 2 * total].reshape(-1, 2)
        one, two = points[smooth[:, 1]] - points[smooth[:, 0]], points[smooth[:, 2]] - points[smooth[:, 1]]
        bend = one[:, 0] * two[:, 1] - one[:, 1] * two[:, 0]
        bend /= np.maximum(np.hypot(*one.T) * np.hypot(*two.T), 1e-6)
        return np.concatenate([
            stiff * (p - begin),
            3 * (points[level[:, 0], 1] - points[level[:, 1], 1]),
            3 * (points[upright[:, 0], 0] - points[upright[:, 1], 0]),
            20 * bend,
        ])  # fmt: skip

    def miss(p, soft):
        width = np.hypot(SOFT, blur) if soft else blur
        return np.concatenate([shade(deep(p), width) - (blurred if soft else want), rules(p)])

    def slopes(p, soft):
        width = np.hypot(SOFT, blur) if soft else blur
        still, small = rules(p), 1e-6
        moves = [(rules(p + small * unit) - still) / small for unit in np.eye(len(p))]
        return np.concatenate([deep(p, slope=True) * shade(deep(p), width, slope=True)[:, None], np.stack(moves, 1)])

    begin = p = np.concatenate([start.ravel(), widths])
    for soft in (True, False):
        p = least_squares(miss, p, jac=slopes, x_scale=1.0, max_nfev=40, args=(soft,)).x
    points, width = p[: 2 * total].reshape(-1, 2), p[2 * total :]
    left = float(np.sqrt(np.mean((shade(deep(p), blur) - want) ** 2)))
    spots, width = iter(points.tolist()), iter(width.tolist())
    result = []
    for part in shape:
        contours = tuple([(*next(spots), p[2]) for p in c] for c in part.contours)
        result.append(replace(part, contours=contours, width=next(width) if part.width else None))
    return result, left


def close_up(shape, target, room=10, **options):
    """refine, on just the piece of the picture around the shape."""
    room += max(part.width or 0 for part in shape)
    box = np.array(bounds(shape))
    left, top = np.maximum((box[:2] - room).astype(int), 0).tolist()
    right, bottom = (box[2:] + room).astype(int).tolist()
    found, miss = refine(moved(shape, x=-left, y=-top), target[top:bottom, left:right], **options)
    return moved(found, x=left, y=top), miss
