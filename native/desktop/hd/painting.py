"""Cel drawings in layers: flat areas of color and ink lines, drawn by hand over the disc's picture.

A layer is a filled area or a tapered line through a few points. The solver moves the points of all
layers together until the drawing, under the disc's glow, matches the disc's picture, and finds the
one color of every kind of paint. It never adds or removes a line. The result is drawn at any size.

The pictures of the show are a crisp drawing with a wide soft copy of itself laid over it. GLOW has
both: (width in the disc's pixels, share). To take them for evenly blurred makes the lines too heavy
and the edges of shadows too hard. A drawing is text, back to front, one layer per line:

    area PAINT x,y x,y! x,y ...        a closed outline. ! marks a corner, other points are smooth
    line PAINT x,y,width x,y,width ... a line with round ends whose width changes from point to point

A PAINT that begins with @ is no single color but the disc's own paint inside that area, enlarged:
clouds, shading and the like, which have nothing sharp in them. Each area keeps its own, so nothing
runs over the drawn edges.

Lines that begin with "set" come first and say how to treat the picture:

    set base PAINT            what fills the picture behind all layers
    set glow WIDTH:SHARE ...  how soft the disc's picture is, see GLOW
    set draw WIDTH:SHARE ...  the same for the finished picture, if it should be crisper
    set graded PAINT ...      paints whose color changes evenly from top to bottom
    set grain WIDTH           how much to even out the disc's dots in its own paint
    set rounds N, set stiff N how long to look for the best places, and how firmly to hold the points
    set texture WIDTH         lay what the drawing leaves out back over it, evened out by so much:
                              grain, speckles and shading too fine to draw
    set without MEMBER PAINT ...  paints that this version of the scene does not have
    set grid yes              the picture lies under the white grid (grid.py)

A point that ends in = stays where it was drawn. That is for ends the disc's blur has hidden.
"""

from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass

import numpy as np
from scipy.ndimage import gaussian_filter, minimum_filter, zoom
from scipy.sparse import coo_matrix, vstack

GLOW = ((0.3, 0.3), (2.6, 0.7))
STEPS = 8
T = np.linspace(0, 1, STEPS + 1)[1:, None]
HERMITE = np.hstack([2 * T**3 - 3 * T**2 + 1, T**3 - 2 * T**2 + T, -2 * T**3 + 3 * T**2, T**3 - T**2])


@dataclass
class Layer:
    paint: str
    points: np.ndarray  # x and y, and the width of a line
    way: np.ndarray  # makes the corners of the fine outline from the points
    line: bool
    held: np.ndarray  # the points that stay where they were drawn


def through(points, corners, open_ended):
    """The matrix that lays a smooth curve through the points."""
    n = len(points)
    unit = np.eye(n)
    gap = np.hypot(*(np.roll(points, -1, 0) - points).T)
    gap = np.maximum(gap, 1e-6)

    def slope(i, side):
        """The direction of the curve at point i, for the segment before (-1) or after (1) it."""
        one, two = (i - 1) % n, (i + 1) % n
        ahead, behind = (unit[two] - unit[i]) / gap[i], (unit[i] - unit[one]) / gap[one]
        if open_ended and i in (0, n - 1):
            return ahead if i == 0 else behind
        if corners[i]:
            return ahead if side > 0 else behind
        return (behind * gap[i] + ahead * gap[one]) / (gap[i] + gap[one])

    rows = [unit[:1]] if open_ended else []
    for i in range(n - 1 if open_ended else n):
        j = (i + 1) % n
        rows.append(HERMITE @ np.stack([unit[i], slope(i, 1) * gap[i], unit[j], slope(j, -1) * gap[i]]))
    return np.concatenate(rows)


def read(text):
    """The settings and the layers of a drawing."""
    settings, layers = {}, []
    for row in text.strip().splitlines():
        kind, paint, *spots = row.split()
        if kind == "set":
            settings[paint] = spots
            continue
        corners = ["!" in s for s in spots]
        points = np.array([[float(v) for v in s.rstrip("!=").split(",")] for s in spots])
        held = np.array(["=" in s for s in spots])
        line = kind == "line"
        layers.append(Layer(paint, points, through(points[:, :2], corners, line), line, held))
    return settings, layers


def measure(layer, x, y):
    """For each place, how far it lies inside the layer (negative outside), and what moves its edge.

    For a line also the half width there. share says how much each point of the layer counts at the
    nearest spot of the edge, away is the direction in which that spot has to move, and foot is the spot.
    """
    way = layer.way if layer.line else np.concatenate([layer.way[-1:], layer.way])
    fine = way @ layer.points
    a, b = fine[:-1], fine[1:]
    d = b[:, :2] - a[:, :2]
    length = np.maximum((d * d).sum(1), 1e-12)
    normal = np.stack([d[:, 1], -d[:, 0]], 1) / np.sqrt(length)[:, None]
    inside, half = np.empty(len(x)), np.zeros(len(x))
    share, away = np.empty((len(x), len(layer.points))), np.empty((len(x), 2))
    foot = np.empty((len(x), 2))
    for i in range(0, len(x), 4096):
        at = slice(i, i + 4096)
        px, py = x[at, None] - a[:, 0], y[at, None] - a[:, 1]
        t = np.clip((px * d[:, 0] + py * d[:, 1]) / length, 0, 1)
        off = np.sqrt((px - t * d[:, 0]) ** 2 + (py - t * d[:, 1]) ** 2)
        wide = (a[:, 2] + t * (b[:, 2] - a[:, 2])) / 2 if layer.line else 0
        j, rows = (off - wide).argmin(1), np.arange(off.shape[0])
        near, s = off[rows, j], t[rows, j]
        out = np.stack([px[rows, j] - s * d[j, 0], py[rows, j] - s * d[j, 1]], 1)
        foot[at] = np.stack([x[at], y[at]], 1) - out
        if layer.line:
            sign = np.full(len(j), -1)
            half[at] = wide[rows, j]
        else:
            side = d[:, 0] * py - d[:, 1] * px
            up, down = (py >= 0) & (py < d[:, 1]), (py < 0) & (py >= d[:, 1])
            sign = np.where((up & (side > 0)).sum(1) - (down & (side < 0)).sum(1), 1, -1)
        inside[at] = near * sign
        touching = near < 1e-6
        out[touching] = normal[j[touching]]
        away[at] = out / np.maximum(np.hypot(*out.T), 1e-12)[:, None] * -sign[:, None]
        share[at] = way[j] * (1 - s[:, None]) + way[j + 1] * s[:, None]
    return inside, half, share, away, foot


def region(layer, size, scale, reach):
    """The part of a picture that a layer can touch, as slices, and the places of its pixels."""
    fine = layer.way @ layer.points
    room = reach + (fine[:, 2].max() / 2 if layer.line else 0)
    left, top = np.clip(((fine[:, :2].min(0) - room) * scale).astype(int), 0, (size[0] * scale, size[1] * scale))
    right, bottom = np.clip(((fine[:, :2].max(0) + room) * scale).astype(int) + 1, 0, (size[0] * scale, size[1] * scale))
    y, x = (np.mgrid[top:bottom, left:right] + 0.5) / scale
    return (slice(top, bottom), slice(left, right)), x, y


def covered(layer, size, scale, reach=2):
    """The layer's crisp opacity in a picture of size times scale, and what measure says around it."""
    result = np.zeros((size[1] * scale, size[0] * scale))
    at, x, y = region(layer, size, scale, reach)
    if not x.size:
        return result, None
    inside, half, *rest = measure(layer, x.ravel(), y.ravel())
    if layer.line:  # How much of a pixel lies between both edges.
        part = np.minimum(half * scale, 0.5 - inside * scale) - np.maximum(-half * scale, -0.5 - inside * scale)
    else:
        part = inside * scale + 0.5
    result[at] = np.clip(part, 0, 1).reshape(x.shape)
    return result, (at, inside, half, *rest)


def glow(plane, scale, soft=GLOW):
    return sum(share * gaussian_filter(plane, width * scale, mode="nearest") for width, share in soft)


def shades(paints, graded, size, scale):
    """What to multiply the solved colors with: 1, and for paints that change downward also the height."""
    y = np.broadcast_to(((np.arange(size[1] * scale) + 0.5) / scale / size[1])[:, None], (size[1] * scale, size[0] * scale))
    return [(p, k) for p in paints for k in ((0, 1) if p in graded else (0,))], y


def stack(layers, size, scale, base, reach=2):
    """How much of the crisp picture each layer makes up, after what lies over it. The base comes first."""
    with ThreadPoolExecutor(6) as pool:
        results = list(pool.map(lambda k: covered(k, size, scale, reach), layers))
    opacity = [np.ones((size[1] * scale, size[0] * scale))] + [o for o, _ in results]
    above = np.ones_like(opacity[0])
    seen = []
    for o in reversed(opacity):
        seen.append(o * above)
        above = above * (1 - o)
    return [base, *(k.paint for k in layers)], seen[::-1], opacity, [m for _, m in results]


def glow3(picture, scale, soft):
    return np.stack([glow(picture[..., i], scale, soft) for i in range(3)], 2)


def mix(names, seen, columns, height, scale, soft):
    """The picture under its glow as a sum: one plane for each solved color."""
    planes = []
    for paint, graded in columns:
        total = sum(s for n, s in zip(names, seen, strict=True) if n == paint)
        planes.append(glow(total * height if graded else total, scale, soft))
    return planes


def own_paint(disc, where, clear, grain):
    """The disc's paint in an area, carried on smoothly past its edges and under what covers it.

    grain is the width that evens out the disc's dots, in pixels.
    """
    whole = np.zeros_like(disc)
    rows, columns = np.nonzero(where.any(1))[0], np.nonzero(where.any(0))[0]
    if not len(rows):
        return whole
    at = tuple(slice(max(v[0] - 8, 0), v[-1] + 9) for v in (rows, columns))
    disc, where, clear = disc[at], where[at], clear[at]
    # Pixels at an edge hold some of what is beside it. Small areas have no others.
    for known in ((minimum_filter(where, 5) > 0.98) & clear, (minimum_filter(where, 3) > 0.98) & clear, where > 0.5):
        if known.sum() > 12:
            break
    even = lambda v, w: gaussian_filter(v, w, mode="nearest")  # noqa: E731
    result, done = np.zeros_like(disc), np.zeros(known.shape)
    for width in (grain, *(w for w in (1.2, 2.5, 5, 10, 20, 40, 80, 160) if w > grain)):
        weight = even(known.astype(float), width)
        here = np.stack([even(disc[..., i] * known, width) for i in range(3)], 2) / np.maximum(weight, 1e-9)[..., None]
        # Take the finest width that has enough paint around it.
        share = np.clip((weight - 0.15) / 0.35, 0, 1) if width < 160 else np.ones_like(weight)
        share = share * (1 - done)
        result += here * share[..., None]
        done += share
    whole[at] = result
    return whole


def solve(layers, disc, base, graded=(), rounds=14, stiff=0.02, clear=None, grain=0.6, soft=GLOW, log=print):
    """Fit layers to the disc's picture (RGB, 0 to 255). Returns the layers and the paints' colors.

    clear tells which pixels of the disc can be trusted, if something lay over the others.
    """
    clear = np.ones(disc.shape[:2], bool) if clear is None else clear
    size = disc.shape[1], disc.shape[0]
    paints = [base, *dict.fromkeys(k.paint for k in layers if k.paint != base)]
    columns, height = shades([p for p in paints if p[0] != "@"], graded, size, 1)
    begin = [k.points.copy() for k in layers]
    for turn in range(rounds + 1):
        names, seen, opacity, measured = stack(layers, size, 1, base, 7)
        planes = np.stack([p.ravel() for p in mix(names, seen, columns, height, 1, soft)] or [np.zeros(disc[..., 0].size)], 1)
        where = {p: sum(s for n, s in zip(names, seen, strict=True) if n == p) for p in paints if p[0] == "@"}
        with ThreadPoolExecutor(6) as pool:
            own = dict(zip(where, pool.map(lambda w: own_paint(disc, w, clear, grain), where.values()), strict=True))
        under = glow3(sum((where[p][..., None] * own[p] for p in own), np.zeros_like(disc)), 1, soft)
        trusted = clear.ravel()[:, None]
        colors = np.linalg.solve(
            planes.T @ (planes * trusted) + 1e-3 * np.eye(len(columns)),
            planes.T @ ((disc - under).reshape(-1, 3) * trusted),
        )
        rest = (disc - under - (planes @ colors).reshape(disc.shape)) * clear[..., None]
        log(f"round {turn}: {np.abs(rest).mean():.2f} of 255 from the disc")
        if turn == rounds:
            break
        tint = {p: sum(colors[i] * (height[..., None] if k else 1) for i, (q, k) in enumerate(columns) if q == p) for p in paints}
        tint.update(own)
        below = np.broadcast_to(tint[base], disc.shape).copy()
        blocks, wants, first = [], [], 0
        total = sum(k.points.size for k in layers)
        above = [np.ones(disc.shape[:2])]
        for o in reversed(opacity[2:]):
            above.append(above[-1] * (1 - o))
        above = above[::-1]
        rows, cols, values = [], [], []
        index = np.arange(size[0] * size[1]).reshape(size[1], size[0])
        # How much a pixel changes when an edge that is so far away moves by one pixel.
        widths = [(np.hypot(w, 0.35), part) for w, part in soft]
        bell = lambda v: sum(part * np.exp(-((v / w) ** 2) / 2) / (w * np.sqrt(2 * np.pi)) for w, part in widths)  # noqa: E731
        for k, over, o, m in zip(layers, above, opacity[1:], measured, strict=True):
            wide = k.points.shape[1]
            if m:
                at, *m = m
                near = np.abs(m[0] + m[1]) < 7
                inside, half, share, away, foot = (v[near] for v in m)
                far = bell(half - inside) if k.line else 0  # The other edge of a line.
                step = bell(inside + half) - far
                # What the edge separates, looked up at the edge itself.
                fx = np.clip(foot[:, 0].astype(int), 0, size[0] - 1)
                fy = np.clip(foot[:, 1].astype(int), 0, size[1] - 1)
                contrast = (np.broadcast_to(tint[k.paint], disc.shape)[fy, fx] - below[fy, fx]) * over[fy, fx, None]
                change = [share * (away[:, i] * step)[:, None] for i in (0, 1)]
                if k.line:
                    change.append(share * ((bell(inside + half) + far) / 2)[:, None])
                change = np.stack(change, 2).reshape(len(inside), -1)
                r, c = np.nonzero(np.abs(change) > 1e-3)
                spots = index[at].ravel()[near][r]
                for channel in range(3):
                    rows.append(spots * 3 + channel)
                    cols.append(first + c)
                    values.append(change[r, c] * contrast[r, channel])
            below += (tint[k.paint] - below) * o[..., None]
            first += k.points.size
            # Hold every point near where it was drawn, and neighbors together.
            n = len(k.points)
            hold = np.diag(np.where(k.held, 100, 1)) * stiff * 255
            tie = (np.eye(n) - (np.roll(np.eye(n), 1, 1) + np.roll(np.eye(n), -1, 1)) / 2) * stiff * 510
            tie[k.held] = 0
            if k.line:
                tie[[0, -1]] = 0
            rule = np.kron(np.concatenate([hold, tie]), np.eye(wide))
            blocks.append((first - k.points.size, rule))
            wants.append(-rule @ (k.points - begin[len(wants)]).ravel())
        main = coo_matrix(
            (np.concatenate(values), (np.concatenate(rows), np.concatenate(cols))), shape=(disc.size, total)
        ).tocsr()
        pieces = []
        for start, rule in blocks:
            r, c = np.nonzero(rule)
            pieces.append(coo_matrix((rule[r, c], (r, c + start)), shape=(len(rule), total)))
        # A pixel that is far off says that a line is missing, not that others should come to it.
        trust = np.repeat(1 / np.maximum(np.abs(rest).max(2) / 40, 1), 3)
        rules, want = vstack(pieces).tocsr(), np.concatenate(wants)
        square = (main.T @ main.multiply(trust[:, None]).tocsr() + rules.T @ rules).toarray()
        square[np.diag_indices(total)] += 1e2
        move = np.linalg.solve(square, main.T @ (rest.ravel() * trust) + rules.T @ want)
        move = np.clip(move, -1, 1)
        first = 0
        for i, k in enumerate(layers):
            points = k.points + move[first : first + k.points.size].reshape(k.points.shape)
            first += k.points.size
            if k.line:
                points[:, 2] = np.maximum(points[:, 2], 0.3)
            layers[i] = Layer(k.paint, points, k.way, k.line, k.held)
    return layers, dict(zip(columns, colors, strict=True)) | own


def tuck(layers, reach=1.0):
    """Let paint run on under the ink beside it, to the middle of the line, so that no gap shows."""
    result = []
    for i, k in enumerate(layers):
        points = k.points.copy()
        if not k.line:
            best = np.full(len(points), np.inf)
            for ink in layers[i + 1 :]:
                if not ink.line:
                    continue
                fine = ink.way @ ink.points
                off = np.hypot(*(k.points[:, None, :2] - fine[None, :, :2]).transpose(2, 0, 1))
                j, rows = off.argmin(1), np.arange(len(points))
                closer = (off[rows, j] < fine[j, 2] / 2 + reach) & (off[rows, j] < best)
                points[closer] = fine[j[closer], :2]
                best[closer] = off[rows, j][closer]
        result.append(Layer(k.paint, points, k.way, k.line, k.held))
    return result


def render(layers, colors, size, scale, base, soft=GLOW):
    """The finished drawing at size times scale."""
    names, seen, *_ = stack(layers, size, scale, base)
    height = shades([base], (), size, scale)[1]
    flat = {k: c for k, c in colors.items() if isinstance(k, tuple)}
    result = np.zeros((size[1] * scale, size[0] * scale, 3))
    for plane, color in zip(mix(names, seen, list(flat), height, scale, soft), flat.values(), strict=True):
        result += plane[..., None] * color
    painted = np.zeros_like(result)
    for paint in colors.keys() - flat.keys():
        where = sum(s for n, s in zip(names, seen, strict=True) if n == paint)
        rows, columns = np.nonzero(where.any(1))[0], np.nonzero(where.any(0))[0]
        if len(rows):  # Enlarge only the part that shows, with a little around it.
            top, left = (max(v[0] // scale - 6, 0) for v in (rows, columns))
            part = colors[paint][top : rows[-1] // scale + 7, left : columns[-1] // scale + 7]
            large = zoom(part, (scale, scale, 1), order=3, mode="nearest", grid_mode=True)
            at = slice(top * scale, top * scale + large.shape[0]), slice(left * scale, left * scale + large.shape[1])
            painted[at] += where[at][..., None] * large
    return result + glow3(painted, scale, soft)


def paint(text, discs, scale, clear=None, log=print):
    """Draw every one of discs, {name: RGB}, from one drawing: the same scene by day and by night.

    The first one says where the lines are. The others only have their own paint.
    """
    settings, layers = read(text)
    widths = lambda name, other: [tuple(map(float, v.split(":"))) for v in settings[name]] if name in settings else other  # noqa: E731
    number = lambda name, other: float(settings[name][0]) if name in settings else other  # noqa: E731
    base, soft = settings["base"][0], widths("glow", GLOW)
    rounds, pictures = int(number("rounds", 12)), {}
    other, *missing = settings.get("without", [None])
    for name, disc in discs.items():
        kept = [k for k in layers if name != other or k.paint not in missing]
        kept, colors = solve(
            kept, disc, base, settings.get("graded", ()), rounds, number("stiff", 0.02), clear, number("grain", 0.6), soft, log
        )
        size = disc.shape[1], disc.shape[0]
        finished = tuck(kept)
        picture = render(finished, colors, size, scale, base, widths("draw", soft))
        if "texture" in settings:
            rest = disc - render(finished, colors, size, 1, base, soft)
            if clear is not None:
                rest = rest * clear[..., None]
            width = number("texture", 0.6)
            rest = np.stack([gaussian_filter(rest[..., i], width, mode="nearest") for i in range(3)], 2)
            picture += zoom(rest, (scale, scale, 1), order=3, mode="nearest", grid_mode=True)
        pictures[name] = picture
        if rounds:
            layers, rounds = kept, 0
    return pictures
