"""The lettering of the battle display, as outlines that are laid over the disc's words.

The disc's own words are 8 to 30 pixels high, too small to trace. So the letters come from where they are
large: the Japanese from the disc's text cards, which use the same typeface at two to three times the size,
the Latin from free cuts of Helvetica, and the squared letters of the unit names from strokes written here.
fit() only finds where every letter of a word lies and how heavy it is.

A letter is a shape of fitting.py, a list of parts with outlines in y-down coordinates.
"""

import json
from functools import lru_cache
from hashlib import sha256
from os import getpid

import cards
import numpy as np
import outlines
from copies import original
from fitting import NAMES, Collect, Part, bounds, closed, depth, letter, moved
from fontTools import t1Lib
from fontTools.pens.boundsPen import BoundsPen
from scipy.ndimage import gaussian_filter
from scipy.optimize import least_squares
from scipy.special import ndtr

NIMBUS = "/usr/share/ghostscript/Resource/Font/Nimbus"
NAMES = NAMES | {" ": "space", ",": "comma", "%": "percent", "–": "endash", "/": "slash"}
NAMES |= {"(": "parenleft", ")": "parenright"}
# The space that Helvetica takes out between capitals, in heights of a capital.
KERN = {"AV": -0.1, "VA": -0.1, "AT": -0.1, "TA": -0.1, "LT": -0.1, "AY": -0.1, "YA": -0.1, "TO": -0.03}
KERN |= {"PA": -0.1, "RT": -0.03, "RY": -0.03, "WA": -0.05, "AW": -0.05, "L ": -0.05, "LI": 0, "RV": -0.03}

# Where a card shows a letter: the card and the letter's left, top, right and bottom.
ON_CARDS = {
    "第": ("tnum03", 56, 130, 153, 330),
    "使": ("tnum03", 255, 130, 354, 330),
    "徒": ("tnum03", 354.5, 130, 454, 330),
    "参": ("tnum03", 154, 130, 254, 330),
    "四": ("tnum04", 154, 130, 254, 330),
    "伍": ("tnum05", 154, 130, 254, 330),
    "六": ("tnum06", 154, 130, 254, 330),
    "七": ("tnum07", 154, 130, 254, 330),
    "八": ("tnum08", 154, 130, 254, 330),
    "九": ("tnum09", 154, 130, 254, 330),
    "拾": ("tnum10", 154, 130, 254, 330),
    "壱": ("tnum11", 213, 130, 292, 330),
    "弐": ("tnum12", 213, 130, 292, 330),
    "初": ("n011_62a", 20, 170, 67, 280),
    "号": ("n011_62a", 67.5, 170, 108.5, 280),
    "機": ("n011_62a", 109, 170, 151, 280),
    "零": ("n008_55a", 86, 216, 121, 290),
    "産": ("st_t22", 354, 288, 478, 420),
    "度": ("n009_54a", 135, 145, 167, 216),
    "率": ("n013_52a", 84, 252, 121, 326),
    "御": ("n013_52a", 84, 116, 119, 184),
    "国": ("n000_54a", 31, 186, 65.5, 262),
    "連": ("n000_54a", 65.6, 186, 98.8, 262),
    "軍": ("n000_54a", 99, 186, 133, 262),
    "ネ": ("s004_02a", 60, 176, 97, 280),
    "ル": ("s004_02a", 97.5, 176, 133, 280),
    "フ": ("s004_02a", 134, 176, 166.5, 280),
    "本": ("s004_02a", 167, 176, 202.5, 280),
    "部": ("s004_02a", 203, 176, 239, 280),
    "武": ("n004_51a", 391, 146, 424.5, 216),
    "器": ("n004_51a", 425, 146, 457, 216),
    "設": ("f007_13a", 228, 176, 287, 270),
    "装": ("n008_54a", 102, 183, 135, 251),
}


@lru_cache(maxsize=1)
def card_keys(folder):
    return {card.name: key for key, card in cards.catalog(folder).items() if key == card.base}


def card_shape(folder, name, left, top, right, bottom):
    """What cards.py traced in a part of a card, with its box's left and bottom at 0 and a height of 1."""
    base = original(folder, card_keys(folder)[name])
    parts = []
    for cover, (x, y) in outlines.pieces(cards.ink(base, *cards.colors(base))):
        rows, columns = np.nonzero(cover > 0.3)
        if not len(rows):
            continue
        middle = (columns.min() + columns.max()) / 2 + x, (rows.min() + rows.max()) / 2 + y
        if left <= middle[0] <= right and top <= middle[1] <= bottom:
            file = folder / "cards/letters" / (cards.fingerprint(cover) + ".json")
            for outline in json.loads(file.read_text())["shape"]:
                parts.append([(px + x, py + y, kind) for px, py, kind in outline])
    shape = [Part(tuple(parts))]
    x0, y0, x1, y1 = bounds(shape)
    return moved(shape, 1 / (y1 - y0), 1 / (y1 - y0), -x0 / (y1 - y0), -y1 / (y1 - y0))


@lru_cache(maxsize=None)
def mincho(folder, char):
    """A Japanese letter in a square of 1 that stands on 0, from a card or else from the nearest font."""
    if char in ON_CARDS:
        shape = card_shape(folder, *ON_CARDS[char])
        if char == "零":
            # The card's letter is half as wide, and its drop at the left would get as round as a ball.
            contours = shape[0].contours
            i = min(range(len(contours[0])), key=lambda i: contours[0][i][0] if contours[0][i][2] == "off" else 9)
            (x0, y0, _), (x1, y1, _) = contours[0][i], contours[0][i + 1]
            wide = bounds(shape)[2]
            outer = [*contours[0]]
            outer[i : i + 2] = [(x0 + 0.05 * wide, y0 - 0.01, "off"), (x1 - 0.12 * wide, y1 + 0.02, "off")]
            shape = [Part((outer, *contours[1:]))]
        # The cards squeeze their lines. A kanji fills its square again.
        return moved(shape, 0.95 / bounds(shape)[2], 0.95, 0.025, -0.025)
    return em(char, "Noto Serif CJK JP", "Black")


def em(char, family, style):
    """A letter of an installed Japanese font in a square of 1 that stands on 0."""
    return moved(letter(char, family, style), 0.733, 0.733, 0, -0.12)


@lru_cache(maxsize=None)
def nimbus(char, style):
    """A letter and its advance, in heights of a capital. The style is a font file without its Nimbus."""
    glyphs = t1(NIMBUS + style)
    pen = BoundsPen(glyphs)
    glyphs["H"].draw(pen)
    cap = pen.bounds[3]
    pen = Collect(glyphs)
    glyph = glyphs[NAMES.get(char, char)]
    glyph.draw(pen)
    contours = tuple([(x / cap, -y / cap, kind) for x, y, kind in closed(c)] for c in pen.contours)
    return [Part(contours)] if contours else [], glyph.width / cap


@lru_cache(maxsize=None)
def t1(path):
    return t1Lib.T1Font(path).getGlyphSet()


# The squared letters of the unit names. A stroke runs through its points (x, y) from 0 to 1. A corner with
# a third number is round. An A has no bar, and an R and a P are open at the left.
STROKES = {
    "0": ["o", (0, 0, 1), (1, 0, 1), (1, 1, 1), (0, 1, 1)],
    "O": ["o", (0, 0, 1), (1, 0, 1), (1, 1, 1), (0, 1, 1)],
    "1": [(0, 0), (1, 0, 0.6), (1, 1)],
    "2": [(0, 0), (1, 0, 1), (1, 0.5, 1), (0, 0.5, 1), (0, 1), (1, 1)],
    "5": [(1, 0), (0, 0), (0, 0.45, 0.6), (1, 0.45, 1), (1, 1, 1), (0, 1)],
    "6": [(1, 0), (0, 0, 1), (0, 1, 1), (1, 1, 1), (1, 0.45, 1), (0, 0.45)],
    "7": [(0, 0), (1, 0, 0.6), (1, 1)],
    "9": [(0, 1), (1, 1, 1), (1, 0, 1), (0, 0, 1), (0, 0.55, 1), (1, 0.55)],
    "C": [(1, 0), (0, 0, 1), (0, 1, 1), (1, 1)],
    "D": ["o", (0, 0), (1, 0, 1), (1, 1, 1), (0, 1)],
    "G": [(1, 0), (0, 0, 1), (0, 1, 1), (1, 1), (1, 0.52), (0.6, 0.52)],
    "I": [(0, 0), (0, 1)],
    "J": [(1, 0), (1, 1, 1), (0, 1)],
    "L": [(0, 0), (0, 1, 0.6), (1, 1)],
    "P": [(0, 0), (1, 0, 1), (1, 0.52, 1), (0, 0.52, 1), (0, 1)],
    "S": [(1, 0), (0, 0, 1), (0, 0.5, 1), (1, 0.5, 1), (1, 1, 1), (0, 1)],
    "U": [(0, 0), (0, 1, 1), (1, 1, 1), (1, 0)],
}
MORE = {
    "3": [[(0, 0), (1, 0, 1), (1, 1, 1), (0, 1)], [(0.3, 0.5), (1, 0.5)]],
    "4": [["o", (1, 0), (0.62, 0), (0, 0.55, 0.5), (0, 0.72), (1, 0.72)], [(1, 0), (1, 1)]],
    "8": [["o", (0, 0, 1), (1, 0, 1), (1, 1, 1), (0, 1, 1)], [(0, 0.48), (1, 0.48)]],
    "E": [[(1, 0), (0, 0, 1), (0, 1, 1), (1, 1)], [(0, 0.5), (0.92, 0.5)]],
    "H": [[(0, 0), (0, 1)], [(1, 0), (1, 1)], [(0, 0.5), (1, 0.5)]],
    "R": [[(0, 0), (1, 0, 1), (1, 0.52, 1), (0, 0.52, 1), (0, 1)]],
    "T": [[(0, 0), (1, 0)], [(0.5, 0), (0.5, 1)]],
}
# Slanted legs, each from (x, y) to (x, y) with level ends.
LEGS = {
    "A": [(0, 1, 0.5, 0), (1, 1, 0.5, 0)],
    "V": [(0, 0, 0.5, 1), (1, 0, 0.5, 1)],
    "Y": [(0, 0, 0.5, 0.6), (1, 0, 0.5, 0.6), (0.5, 0.5, 0.5, 1)],
    "N": [(0, 0, 0, 1), (0, 0, 1, 1), (1, 0, 1, 1)],
    "M": [(0, 0, 0, 1), (0, 0, 0.5, 0.96), (1, 0, 0.5, 0.96), (1, 0, 1, 1)],
    "R": [(0.42, 0.52, 1, 1)],
}
WIDTHS = {"I": 0, "1": 0.45, "M": 1.35, "L": 1.05, " ": 0.55, "A": 1.15, "V": 1.15}


def ribbon(points, weight, radius, loop):
    """The outline of a stroke along points, with square ends."""
    line = []
    n = len(points)
    for i, (x, y, *bend) in enumerate(points):
        here = np.array((x, y), float)
        if not bend or (not loop and i in (0, n - 1)):
            line.append(here)
            continue
        ways = [np.array(points[j % n][:2], float) - here for j in (i - 1, i + 1)]
        long = [np.hypot(*way) for way in ways]
        r = min(radius * bend[0], long[0] / 2, long[1] / 2)
        a, b = (here + way / size * r for way, size in zip(ways, long, strict=True))
        t = np.linspace(0, 1, 9)[:, None]
        # Close to a quarter of a circle.
        c, d = a + (here - a) * 0.5523, b + (here - b) * 0.5523
        line += list((1 - t) ** 3 * a + 3 * t * (1 - t) ** 2 * c + 3 * t * t * (1 - t) * d + t**3 * b)
    line = np.array(line)
    line = line[np.hypot(*(line - np.roll(line, 1, 0)).T) > 1e-6] if loop else line
    if not loop:
        kept = np.append(True, np.hypot(*np.diff(line, axis=0).T) > 1e-6)
        line = line[kept]
        for end, near in ((0, 1), (-1, -2)):
            way = line[end] - line[near]
            line[end] = line[end] + way / np.hypot(*way) * weight / 2
    ahead = np.roll(line, -1, 0) - line
    ahead /= np.maximum(np.hypot(*ahead.T), 1e-9)[:, None]
    behind = np.roll(ahead, 1, 0)
    if not loop:
        ahead[-1], behind[0] = behind[-1], ahead[0]
    side = np.stack([-(ahead + behind)[:, 1], (ahead + behind)[:, 0]], 1)
    normal = np.stack([-ahead[:, 1], ahead[:, 0]], 1)
    side *= (weight / 2 / np.maximum((side * normal).sum(1), 0.4))[:, None]
    one, two = (line + side).tolist(), (line - side).tolist()
    if loop:
        return [[(*p, "line") for p in one], [(*p, "line") for p in two[::-1]]]
    return [[(*p, "line") for p in one + two[::-1]]]


def squared(char, width, height, weight):
    """A squared letter of a size in pixels, and its advance. Its box's bottom left is at 0."""
    wide = width * WIDTHS.get(char, 1)
    if char == " ":
        return [], wide + weight
    if char == ".":
        # A little wider than a stroke.
        side = weight * 1.15
        return [Part(([(0, -side, "line"), (side, -side, "line"), (side, 0, "line"), (0, 0, "line")],))], side * 1.2
    if char in "I1":
        wide = max(wide, weight)

    def spot(x, y):
        return x * (wide - weight) + weight / 2, y * (height - weight) + weight / 2 - height

    parts = []
    for stroke in MORE.get(char, [STROKES[char]] if char in STROKES else []):
        loop = stroke[0] == "o"
        points = [(*spot(*p[:2]), *p[2:]) for p in stroke[loop:]]
        for i, outline in enumerate([ribbon(points, weight, 0.36 * min(wide, height), loop)]):
            parts.append(Part(tuple(outline)))
    for x0, y0, x1, y1 in LEGS.get(char, ()):
        a, b = spot(x0, 0)[0], spot(x1, 0)[0]
        # A leg is cut level, so its level width grows with its slant.
        rise = abs(y1 - y0) * height
        half = weight / 2 * min(np.hypot(rise, b - a) / rise, 1.25)
        top, bottom = y0 * height - height, y1 * height - height
        leg = [(a - half, top), (a + half, top), (b + half, bottom), (b - half, bottom)]
        parts.append(Part(([(min(max(x, 0), wide), y, "line") for x, y in leg],)))
    return parts, wide + weight * 0.55


def word(folder, text, face, size=None, pitch=None, slant=0):
    """The letters of a word, side by side on the baseline 0.

    The face is mincho, gothic, squared, card for a whole line of the card that text names, or a font of
    nimbus(). The size is for the squared face. With a pitch the letters are that far apart.
    With a slant they lean to the right by that share of their height.
    """
    if face == "card":
        return [card_shape(folder, text, 0, 0, 512, 448)]
    result, x = [], 0
    for i, char in enumerate(text):
        if face == "squared":
            shape, advance = squared(char, *size)
        elif face == "mincho":
            # Beside kana of the font, the two that the cards have for ネルフ would be too heavy.
            single = char in "ルフ" and "ネ" not in text
            shape, advance = em(char, "Noto Serif CJK JP", "Black") if single else mincho(folder, char), 1
        elif face == "gothic":
            shape, advance = em(char, "Noto Sans CJK JP", "Bold"), 1
        elif face == "light gothic":
            shape, advance = em(char, "Noto Sans CJK JP", "Medium"), 1
        else:
            shape, advance = nimbus(char, face)
            advance += KERN.get(text[i : i + 2], 0)
        if shape and slant:
            shape = [Part(tuple([(a - b * slant, b, kind) for a, b, kind in c] for c in p.contours)) for p in shape]
        if shape:
            left, _, right, _ = bounds(shape)
            result.append(moved(shape, x=i * pitch - (left + right) / 2 if pitch else x))
        x += advance
    return result


def pressed(deep):
    """The brightness of a pixel whose middle lies this deep in the ink, for edges as soft as the disc's."""
    return ndtr(deep / SOFT)


SOFT = 0.45


def fit(letters, target, free=True, heavy=0.8, wobble=0.35, upright=1, span=None, until=None, breaks=()):
    """Lay the letters of a word over target, an array of how much ink the pixels have.

    First the word as a whole, then with free every letter, which may shift and widen a little. Returns the
    letters in the target's pixels, how much heavier than drawn they are, and the difference that is left.
    Level strokes only grow by the share 1 / upright of what the upright ones do. span is the word's left and
    right if other things hide them, and pixels from the column until on do not count. breaks are the letters
    that come after a space, whose width is free.
    """
    rows, columns = np.nonzero(target > 0.45)
    left, right = span or (columns.min(), columns.max() + 1)
    box = left, rows.min(), right, rows.max() + 1
    whole = np.array([bounds(shape) for shape in letters])
    left, top, right, bottom = *whole[:, :2].min(0), *whole[:, 2:].max(0)
    sx, sy = (box[2] - box[0]) / (right - left), (box[3] - box[1]) / (bottom - top)
    start = np.array([sx, sy, box[0] - left * sx, box[1] - top * sy, 0.05, *(0 for _ in breaks)])
    h, w = target.shape
    y, x = (v.ravel() for v in np.mgrid[:h, :w] + 0.5)
    want = gaussian_filter(target, 0.3, mode="nearest").ravel()
    counts = x < (until or w)
    x, y, want = x[counts], y[counts], want[counts]
    n = len(letters)
    b = 5 + len(breaks)
    middles = whole[:, [0, 2]].mean(1)

    def laid(p, i):
        """Letter i: the word's place, with the letter's own shift and widening around its middle."""
        shift, wide = (p[b + i], p[b + n + i]) if len(p) > b else (0, 0)
        shift += sum(p[5 + j] for j, first in enumerate(breaks) if i >= first)
        size = p[0] * (1 + wide)
        return size, p[1], p[2] + middles[i] * (p[0] - size) + shift, p[3]

    def deep(p, i):
        found = np.full(len(x), -9.0)
        a, d, c, e = laid(p, i)
        near = (x > whole[i, 0] * a + c - 3) & (x < whole[i, 2] * a + c + 3)
        if near.any():
            found[near] = depth(moved(letters[i], a, d * tall, c, e * tall), x[near], y[near] * tall, 5)
        return found

    def held(p):
        """What keeps the letters where a word has them, its weight low and its ends at the span."""
        rest = [wobble * p[b : b + n], 4 * wobble * p[b + n :], [0.3 * p[4]], 0.05 * p[5:b]]
        # Letters do not run into each other.
        ends = np.array([(whole[i, [0, 2]] * v[0] + v[2]) for i, v in enumerate(laid(p, i) for i in range(n))])
        gaps, drawn = ends[1:, 0] - ends[:-1, 1], (whole[1:, 0] - whole[:-1, 2]) * p[0]
        rest.append(3 * np.maximum(drawn - gaps - 0.25, 0))
        if span:
            (first, _, start, _), (last, _, end, _) = laid(p, 0), laid(p, n - 1)
            rest.append([whole[0, 0] * first + start - span[0], whole[-1, 2] * last + end - span[1]])
        return np.concatenate(rest)

    def miss(p):
        best = np.max([deep(p, i) for i in range(n)], 0)
        return np.concatenate([pressed(best + p[4]) - want, held(p)])

    def slopes(p):
        base = np.array([deep(p, i) for i in range(n)])
        best, step = base.max(0), 1e-3
        still = miss(p)
        result = np.zeros((len(still), len(p)))
        for j in range(len(p)):
            q = p.copy()
            q[j] += step * (0.1 if j < 2 or j >= b + n else 1)
            if j >= b:
                # Only one letter moves.
                i = (j - b) % n
                others = np.max(np.delete(base, i, 0), 0) if n > 1 else np.full(len(x), -9.0)
                new = np.maximum(others, deep(q, i))
            elif j == 4:
                new = best
            else:
                new = np.max([deep(q, i) for i in range(n)], 0)
            change = np.concatenate([pressed(new + q[4]) - want, held(q)])
            result[:, j] = (change - still) / (q[j] - p[j])
        return result

    p = start
    # Weight that only grows sideways is a poor guide at first, and the fit would stop far from the disc's letter.
    for more, tall in ((False, 1), (free, upright)):
        if more:
            p = np.concatenate([p, np.zeros(2 * n)])
        low, high = np.full(len(p), -np.inf), np.full(len(p), np.inf)
        low[4], high[4] = 0, heavy
        low[:2] = 0
        if more:
            low[b:], high[b:] = -2.5, 2.5
            low[b + n :], high[b + n :] = -0.25, 0.25
        p = least_squares(miss, p.clip(low + 1e-9, high - 1e-9), jac=slopes, bounds=(low, high), max_nfev=25).x
    best = np.max([deep(p, i) for i in range(n)], 0)
    off = float(np.sqrt(np.mean((pressed(best + p[4]) - want) ** 2)))
    return [moved(letters[i], *laid(p, i)) for i in range(n)], float(p[4]), off


def cached(folder, letters, target, **options):
    """fit, remembered in hud/letters."""
    seed = repr(letters) + repr(sorted(options.items())) + str(target.shape)
    name = sha256(seed.encode() + np.round(target * 255).astype(np.uint8).tobytes()).hexdigest()[:24]
    path = folder / "hud/letters" / f"{name}.json"
    if not path.exists():
        shapes, heavy, off = fit(letters, target, **options)
        path.parent.mkdir(parents=True, exist_ok=True)
        # Sheets that are drawn side by side share words.
        part = path.with_suffix(f".{getpid()}")
        part.write_text(json.dumps([[[list(p.contours) for p in s] for s in shapes], heavy, off]))
        part.replace(path)
    shapes, heavy, off = json.loads(path.read_text())
    return [[Part(tuple(contours)) for contours in shape] for shape in shapes], heavy, off
