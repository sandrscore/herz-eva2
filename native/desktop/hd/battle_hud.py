"""Draw the battle display at 4x: name plates, tags, bubbles, bars, icons and their lettering.

Every picture is drawn anew. Frames, plates and icons are exact shapes at the places where the disc has
them, in the disc's colors. The words are real letters that hud_letters.py lays over the disc's. English
words of the translation are set again in the display's own Helvetica, in the places that ui.json gives them.

    battle_hud.py            draws all of them into hud/
    battle_hud.py b_f00 ic   only these
"""

import argparse
from concurrent.futures import ProcessPoolExecutor, as_completed
from io import BytesIO
from pathlib import Path

import cards
import numpy as np
import outlines
import panels
from copies import original
from fitting import Part, bounds, depths, moved
from hud_letters import cached, word
from pack import load_catalog
from PIL import Image
from scipy.ndimage import gaussian_filter, gaussian_filter1d, maximum_filter, minimum_filter, zoom

SCALE = 4
GOLD = "#f9d22f"
CREAM = "#fdf18d"
NARROW, BOLD, NARROW_BOLD, REGULAR = "SansNarrow-Regular", "Sans-Bold", "SansNarrow-Bold", "Sans-Regular"
ROMAN = "Roman-Bold"
# The rows of Angel names in b_f00, as numbers of the Angels, and their names in English.
ROWS = [3, 5, 9, 14, 17, 6, 10, 12, 4, 7, 13, 16, 8, 11, 15]
ENGLISH = "SACHIEL RAMIEL MATARAEL ZERUEL TABRIS GAGHIEL SAHAQUIEL LELIEL SHAMSHEL ISRAFEL".split()
ENGLISH += "BARDIEL ARMISAEL SANDALPHON IRUEL ARAEL".split()
PILOTS = ["REI AYANAMI", "SHINJI IKARI", "S.ASUKA.LANGLEY", "TOJI SUZUHARA", "KAWORU NAGISA"]
UNITS = "零初弐参四"
ORDINALS = "参四伍六七八九拾"


def inset(points, by):
    """A polygon with every side moved inwards. The points run clockwise on the screen."""
    p = np.array(points, float)
    way = np.roll(p, -1, 0) - p
    way /= np.hypot(*way.T)[:, None]
    normal = np.stack([-way[:, 1], way[:, 0]], 1)
    before, after = np.roll(normal, 1, 0), normal
    return (p + by * (before + after) / (1 + (before * after).sum(1))[:, None]).tolist()


def path(points, r=0, loop=True):
    """SVG path data of a polygon whose corners are rounded with a radius."""
    p, n = np.array(points, float), len(points)
    data = ""
    for i in range(n):
        ways = [p[(i + d) % n] - p[i] for d in (-1, 1)]
        if r and (loop or 0 < i < n - 1):
            long = [np.hypot(*w) for w in ways]
            cut = min(r, long[0] / 2, long[1] / 2)
            a, b = (p[i] + w / size * cut for w, size in zip(ways, long, strict=True))
            c, d = a + (p[i] - a) * 0.5523, b + (p[i] - b) * 0.5523
            curve = "C{:.3f} {:.3f} {:.3f} {:.3f} {:.3f} {:.3f}".format(*c, *d, *b)
            data += "{}{:.3f} {:.3f}".format("L" if i else "M", *a) + curve
        else:
            data += "{}{:.3f} {:.3f}".format("L" if i else "M", *p[i])
    return data + ("Z" if loop else "")


def ring(contour):
    """A contour of fitting.py in the order of outlines.py, which wants the end of the last curve last."""
    return contour if contour[-1][2] != "off" else [*contour[1:], contour[0]]


def box(x, y, w, h):
    return [(x, y), (x + w, y), (x + w, y + h), (x, y + h)]


class Picture:
    def __init__(self, folder, row, base):
        """row is the picture's place in the catalog. base is the Japanese picture that it was made from."""
        self.folder, self.row, self.archive = folder, row, row["archive"]
        self.name, self.english = Path(row["member"] or "").stem, row["lang"] == "en"
        self.disc = original(folder, base).convert("RGBA")
        self.data = np.asarray(self.disc).astype(float)
        self.size = self.disc.size
        self.art = np.zeros((self.size[1] * SCALE, self.size[0] * SCALE, 4))
        self.body, self.defs, self.report = "", "", []

    def sister(self, name):
        """The pixels of another picture of the same archive."""
        rows = [r for r in load_catalog(self.folder) if r["archive"] == self.archive and r["lang"] == "base"]
        (key,) = {r["rgba"] for r in rows if Path(r["member"] or "").stem == name}
        return np.asarray(original(self.folder, key).convert("RGBA")).astype(float)

    # Colors of the disc

    def rgba(self, x, y):
        return self.data[int(y), int(x)]

    def fill(self, color, name="fill"):
        """SVG attributes for a hex color, the disc's pixel at (x, y), four numbers or a gradient's name."""
        if isinstance(color, str):
            return f'{name}="{color}"'
        color = np.asarray(color if len(color) == 4 else self.rgba(*color))
        return f'{name}="{cards.hexed(color[:3].round().astype(int))}" {name}-opacity="{color[3] / 255:.3f}"'

    def across(self, y, h, x0, x1, soft=8, share=50):
        """A level gradient with the colors that the columns of some rows have, without their bands."""
        band = self.data[y : y + h, x0:x1]
        alpha = band[..., 3]
        # The ground may be clearer than the letters on it, and the edges are clearer than the ground.
        seen = np.abs(alpha - np.median(alpha[alpha > 0])) < 20
        band = np.where(seen[..., None], band, np.nan)
        with np.errstate(all="ignore"):
            tones = np.nanpercentile(band, share, 0)
        known = np.nonzero(~np.isnan(tones[:, 0]))[0]
        tones = np.stack([np.interp(np.arange(x1 - x0), known, tones[known, c]) for c in range(4)], 1)
        tones = gaussian_filter1d(tones, soft, axis=0, mode="nearest")
        spots = np.linspace(0, x1 - x0 - 1, 24).round().astype(int)
        return self.gradient(f'x1="{x0}" x2="{x1}" y1="0" y2="0"', [(i / (x1 - x0 - 1), tones[i]) for i in spots])

    def around(self, x, y, r, step=1.0, soft=0.5, where=1):
        """A round gradient with the disc's average color at every distance from (x, y), of the pixels where says."""
        rows, columns = np.mgrid[: self.size[1], : self.size[0]] + 0.5
        far = np.hypot(columns - x, rows - y)
        stops = []
        for d in np.arange(0, r + 0.01, step):
            weight = np.exp(-(((far - d) / soft) ** 2) / 2) * (self.data[..., 3] / 255) * where
            if weight.sum() > 1e-3:
                stops.append((d / r, (self.data * weight[..., None]).sum((0, 1)) / weight.sum()))
        return self.gradient(f'cx="{x}" cy="{y}" r="{r}"', stops, "radialGradient")

    def gradient(self, place, stops, kind="linearGradient"):
        name = f"g{self.defs.count('Gradient id')}"
        inner = ""
        for at, tone in stops:
            color = self.fill(tone, "stop-color").replace("stop-color-", "stop-")
            inner += f'<stop offset="{at:.4f}" {color}/>'
        self.defs += f'<{kind} id="{name}" gradientUnits="userSpaceOnUse" {place}>{inner}</{kind}>'
        return f"url(#{name})"

    def blur(self, name, by):
        """A filter that shapes can name."""
        place = 'x="-40%" y="-40%" width="180%" height="180%"'
        self.defs += f'<filter id="{name}" {place}><feGaussianBlur stdDeviation="{by}"/></filter>'

    # Shapes

    def add(self, svg):
        self.body += svg

    def shape(self, points, color, r=0, extra=""):
        self.add(f'<path d="{path(points, r)}" {self.fill(color)} {extra}/>')

    def line(self, points, color, width, loop=False, r=0, extra=""):
        self.add(
            f'<path d="{path(points, r, loop)}" fill="none" {self.fill(color, "stroke")} stroke-width="{width}" '
            f'stroke-miterlimit="8" {extra}/>'
        )

    def frame(self, points, width, color, paper, r=2.5):
        """A closed frame with round corners, and what is inside it."""
        inner = inset(points, width)
        self.shape(inner, paper, max(r - width * 0.6, 0))
        hole = path(inner, max(r - width * 0.6, 0))
        self.add(f'<path fill-rule="evenodd" d="{path(points, r)}{hole}" {self.fill(color)}/>')

    # Words

    def ink(self, place, color, paper):
        """How much of the ink every pixel of a place has. The paper is clear, a color, or that of each column."""
        x, y, w, h = place
        part = self.data[y : y + h, x : x + w]
        if paper is None:
            return part[..., 3] / 255
        part = part[..., :3] * part[..., 3:] / 255
        if isinstance(paper, str):
            bright = paper == "columns bright"
            order = np.argsort(part.sum(-1) * (-1 if bright else 1), 0)[: max(h // 4, 1)]
            paper = np.median(np.take_along_axis(part, order[..., None], 0), 0)
            paper = gaussian_filter1d(paper, 4, axis=0, mode="nearest")[None]
        way = np.array(color, float) - np.array(paper, float)
        return (((part - paper) * way).sum(-1) / (way * way).sum(-1)).clip(0, 1)

    def word(self, text, face, place, color=CREAM, paper=None, size=None, pitch=None, rim=None, **options):
        """Letters laid over the word that the disc has in a place."""
        letters, heavy = self.fitted(text, face, place, color, paper, size, pitch, **options)
        upright = 2.5 if face in ("mincho", "card") else 1
        self.letters(letters, color, *place[:2], heavy, options.get("upright", upright), rim)

    def fitted(self, text, face, place, color, paper=None, size=None, pitch=None, **options):
        h = place[3]
        seen = tuple(int(color[i : i + 2], 16) for i in (1, 3, 5))
        target = self.ink(place, seen, paper)
        if face == "gothic":
            options = {"heavy": 0.12} | options
        if face in ("mincho", "card"):
            # Its upright strokes are the heavy ones. Small words close up if they are as heavy as on the disc.
            options = {"upright": 2.5, "heavy": 0.8 if h > 26 else 0.02} | options
        if pitch is None and " " in text:
            words = [len(w) for w in text.split()]
            options["breaks"] = [sum(words[:i]) for i in range(1, len(words))]
        letters, heavy, off = cached(self.folder, word(self.folder, text, face, size, pitch), target, **options)
        self.report.append((round(off, 3), text))
        return letters, heavy

    def letters(self, letters, color, x=0, y=0, heavy=0, upright=1, rim=None):
        def drawn(width, color, join='stroke-miterlimit="3"'):
            shapes = "".join(
                f'<path d="{outlines.path([ring(c) for c in part.contours])}"/>'
                for shape in letters
                for part in moved(shape, 1, upright)
            )
            return (
                f'<g transform="translate({x} {y}) scale(1 {1 / upright})" {self.fill(color)} '
                f'{self.fill(color, "stroke")} stroke-width="{width}" {join}>{shapes}</g>'
            )

        if rim:
            self.add(drawn(2 * heavy + 2 * rim[1], rim[0], 'stroke-linejoin="round"'))
        self.add(drawn(2 * heavy, color))

    def set(self, text, face, place, color=CREAM, cap=9, align="middle", heavy=0):
        """English that the disc does not have, with capitals of a height, in the middle of a place."""
        x, y, w, h = place
        lines = text.split("\n")
        for i, line in enumerate(lines):
            letters = word(self.folder, line, face)
            left, right = min(bounds(s)[0] for s in letters), max(bounds(s)[2] for s in letters)
            wide = min(cap, (w - 2 * heavy) / (right - left))
            long = (right - left) * wide
            start = x + heavy + {"left": 0, "middle": (w - 2 * heavy - long) / 2, "right": w - 2 * heavy - long}[align]
            foot = y + h * (i + 0.5) / len(lines) + cap / 2
            foot = round(foot * SCALE) / SCALE
            self.letters([moved(s, wide, cap, start - left * wide, foot) for s in letters], color, heavy=heavy)

    # The finished picture

    def flush(self):
        """Put the shapes so far on the art."""
        if self.body:
            svg = cards.sheet(f"<defs>{self.defs}</defs>{self.body}", SCALE * panels.OVER, self.size)
            layer = np.asarray(cards.draw(svg).convert("RGBa").reduce(panels.OVER)).astype(float)
            self.art = layer + self.art * (1 - layer[..., 3:] / 255)
            self.body = ""

    def taken(self):
        """The shapes so far as a mask, without putting them on the art."""
        svg = cards.sheet(f"<defs>{self.defs}</defs>{self.body}", SCALE * panels.OVER, self.size)
        self.body = ""
        return np.asarray(cards.draw(svg).getchannel("A").reduce(panels.OVER)).astype(float) / 255

    def paint(self, layer, color=None):
        """Put an array on the art: premultiplied colors, or how much of one color."""
        self.flush()
        if color is not None:
            layer = layer[..., None] * np.array((*color[:3], 255.0)) * (color[3] / 255 if len(color) > 3 else 1)
        self.art = layer + self.art * (1 - layer[..., 3:] / 255)

    def save(self, path):
        self.flush()
        data = BytesIO()
        panels.finish(self.art, self.disc).save(data, "PNG", compress_level=1)
        path.parent.mkdir(parents=True, exist_ok=True)
        cards.save(path, data.getvalue())


# Tags over the units


def tag(p, y=0):
    p.frame(box(0, y, 54, 16), 1, GOLD, "#000", 2.6)


def ic_ne001(p):
    tag(p)
    p.word("ES–0" if p.name == "ic_ne014" else "EVA–0", NARROW_BOLD, (4, 1, 38, 14), GOLD, (0, 0, 0))
    p.shape(box(0, 16, 100, 14), "#000")
    # The disc's 0 stands on the edge of its cell, and a rest of the dash with it.
    p.word("123456789", NARROW_BOLD, (7, 16, 93, 14), GOLD, (0, 0, 0), pitch=1.0)
    p.word("0", NARROW_BOLD, (1, 16, 6, 14), GOLD, (0, 0, 0), free=False)


def ic_ne01(p):
    p.shape(box(0, 0, 100, 14), "#000")
    p.word("123456789", NARROW_BOLD, (7, 0, 93, 14), GOLD, (0, 0, 0), pitch=1.0)
    p.word("0", NARROW_BOLD, (1, 0, 6, 14), GOLD, (0, 0, 0), free=False)


def small_tag(*words):
    def drawn(p):
        tag(p)
        for text, place in words:
            p.word(text, NARROW_BOLD, place, GOLD, (0, 0, 0))

    return drawn


def twice(p, x, color, paper):
    """EVA×2, whose sign is larger than the fonts have it."""
    h = 14 if x > 5 else 15
    p.word("EVA", NARROW_BOLD, (x, 1, 21, h), color, paper)
    p.word("2", NARROW_BOLD, (x + 32, 1, 10, h), color, paper)
    y = 8.7 if x > 5 else 9.7
    for way in (-1, 1):
        p.line([(x + 23, y - 3.9 * way), (x + 30.8, y + 3.9 * way)], color, 1.5)


def eva_twice(p):
    tag(p)
    twice(p, 7, GOLD, (0, 0, 0))


def ic_na001(p):
    tag(p)
    p.word("ANGEL", NARROW_BOLD, (18, 1, 35, 14), GOLD, (0, 0, 0))
    p.shape(box(0, 16, 40, 112), "#000")
    for i in range(15):
        n = i + 3
        x, y = (20, 16 + 14 * (i - 8)) if i > 7 else (0, 16 + 14 * i)
        text = f"{n}{'rd' if n == 3 else 'th'}"
        p.word(text, NARROW_BOLD, (x, y, 20 if x else 19, 14), GOLD, (0, 0, 0))


# Bubbles over the buildings


def build(p):
    names = [("電源ビル", "POWER"), ("武器庫ビル", "ARMORY"), ("兵装ビル", "WEAPONS")]
    names += [("防御施設", "DEFENSES"), ("ネルフ本部", "NERV HQ")]
    for i, (japanese, english) in enumerate(names):
        y = 30 * i
        p.frame(box(0, y, 62, 22), 2, CREAM, "#000", 11)
        if p.english:
            p.set(english, NARROW_BOLD, (7, y, 48, 22), CREAM, 10)
        else:
            p.word(japanese, "gothic", (5, y + 3, 52, 16), CREAM, (0, 0, 0))
    p.add(f'<circle cx="78" cy="8" r="8" fill="{CREAM}"/>')
    p.shape(box(73, 5, 10, 2), (78, 5))
    p.shape([(73.3, 8), (82.7, 8), (78, 13)], "#000")


# Time that is left


def power0(p):
    steps = [(0, 0), (144, 0), (144, 54), (47, 54), (47, 35), (25, 35), (25, 19), (0, 19)]
    p.frame(steps, 2, GOLD, "#000", 2.6)
    # The gold tab with the unit's name.
    p.add(f'<path d="M86.4 1H143V19H90Q88 19 88 17V3.6Q88 2 86.4 2Z" fill="{GOLD}"/>')
    unit = "EVA–01" if p.archive.endswith("JA.HAR") else "EVA–00"
    p.word(unit, NARROW_BOLD, (92, 2, 48, 15), "#000000", (249, 210, 47))
    if p.english:
        p.set("TIME TO LIMIT", NARROW_BOLD, (5, 2, 80, 15), GOLD, 10)
    else:
        p.word("活動限界まで", "gothic", (4, 3, 82, 14), GOLD, (0, 0, 0))
        p.word("あと", "gothic", (28, 19, 24, 13), GOLD, (0, 0, 0))


def power1(p):
    p.shape(box(0, 0, 80, 18), GOLD)
    for i in range(5):
        p.word(f"0{i}", NARROW_BOLD, (16 * i, 2, 16, 14), "#000000", (249, 210, 47))


def power2(p):
    p.shape(box(0, 0, 50, 18), GOLD)
    twice(p, 4, "#000000", (249, 210, 47))


def ja02(p):
    steps = [(0, 0), (82, 0), (82, 19), (168, 19), (168, 56), (35, 56), (35, 43), (0, 43)]
    p.frame(steps, 2, GOLD, "#000", 2.6)
    p.word("m", ROMAN, (146, 38, 20, 15), GOLD, (0, 0, 0))
    if p.english:
        p.set("TO J.A.", ROMAN, (7, 3, 70, 17), GOLD, 13, "left")
    else:
        p.word("J.A.", ROMAN, (6, 2, 38, 19), GOLD, (0, 0, 0))
        p.word("まで", "mincho", (46, 8, 28, 14), GOLD, (0, 0, 0))
        p.word("あと", "mincho", (6, 24, 29, 16), GOLD, (0, 0, 0))


# Notices


def yosou(p):
    p.frame(box(0, 0, 150, 35), 2, GOLD, (0, 0, 0, 128), 2.8)
    if p.english:
        p.set("PREDICTED ANGEL ZONE", NARROW_BOLD, (7, 0, 136, 35), GOLD, 13)
    else:
        p.word("使徒出現予想範囲", "mincho", (3, 2, 144, 31), GOLD, (0, 0, 0), heavy=0.15)


def ic(p):
    dark = (0, 0, 0, 153)
    # A shield that holds, one that breaks, and a unit that is slow.
    tone = p.across(0, 1, 16, 58, 4)
    body = "M13.2 0H59A11 11 0 0 1 59 22H13.2Q15 11 13.2 0Z"
    inner = "M15.2 2H59A9 9 0 0 1 59 20H15.2Q16.6 11 15.2 2Z"
    p.add(f'<path d="{inner}" {p.fill(dark)}/><path fill-rule="evenodd" d="{body}{inner}" fill="{tone}"/>')
    for x, w in ((0.6, 5.6), (7.4, 4.8)):
        bow = f"M{x} 0H{x + w - 0.8}Q{x + w + 2} 11 {x + w - 0.8} 22H{x}Q{x + 3.2} 11 {x} 0Z"
        p.add(f'<path d="{bow}" {p.fill((4, 10))}/>')
    tone = p.across(30, 1, 12, 64, 4)
    body = "M11 30H67.5L69 33 57.2 52H11A11 11 0 0 1 11 30Z"
    inner = "M11 32H66L55.8 50H11A9 9 0 0 1 11 32Z"
    p.add(f'<path d="{inner}" {p.fill(dark)}/><path fill-rule="evenodd" d="{body}{inner}" fill="{tone}"/>')
    for x in (59.4, 62.6, 65.8, 69):
        foot = [(x, 52), (x + 1.7, 52), (70, 52 - (70 - x - 1.7) * 1.62), (70, 52 - (70 - x) * 1.62)]
        p.shape(foot if x < 68 else [(69, 52), (70, 52), (70, 50.4)], (60, 31))
    tone = p.across(60, 1, 12, 48, 4)
    p.add(f'<path d="M11.5 62H48Q53.5 63 55.6 67V77H52.6Q51 79.4 48 80H11.5A9 9 0 0 1 11.5 62Z" {p.fill(dark)}/>')
    rim = "M50.6 80.6Q49.4 81 48 81H12A10 10 0 0 1 12 61H47Q52 61 55 65"
    p.add(f'<path d="{rim}" fill="none" stroke="{tone}" stroke-width="2"/>')
    blue = (57, 74)
    for y, h in ((60, 0.9), (61.8, 1.1), (63.8, 1.3), (66, 4), (70.8, 0.8)):
        p.shape(box(56, y, 3, h), blue)
    p.shape([(56, 72.2), (59, 72.2), (59, 77), (63, 77), (57.5, 82.4), (52, 77), (56, 77)], blue)
    p.word("Slow", BOLD, (7, 63, 45, 16), cards.hexed(p.data[72, 22, :3].astype(int)), (0, 0, 0))
    green, red = cards.hexed((206, 255, 108)), cards.hexed((252, 156, 173))
    if p.english:
        p.set("GUARDED", NARROW_BOLD, (19, 0, 46, 22), green, 11)
        p.set("BROKEN", NARROW_BOLD, (6, 30, 48, 22), red, 11)
    else:
        p.word("防御成功", "gothic", (15, 2, 53, 18), green, (0, 0, 0))
        p.word("防御失敗", "gothic", (3, 32, 57, 18), red, (0, 0, 0))


def demo(p):
    p.blur("glow", 1.7)
    paper = (0, 0, 0, 153)
    p.shape(box(1, 1, 98, 33), paper, 1.5)
    live = cached(p.folder, word(p.folder, "LIVE", BOLD), p.ink((4, 5, 92, 26), (249, 210, 47), (8, 8, 8)))
    p.defs += f'<clipPath id="frame"><path d="{path(box(1, 1, 98, 34), 2)}"/></clipPath>'
    for i, extra in enumerate(('filter="url(#glow)" opacity="0.4"', "")):
        clip = "" if i else 'clip-path="url(#frame)"'
        p.add(f"<g {clip}><g {extra}>")
        rim = path(box(0, 0, 100, 36), 2.6) + path(box(2, 2, 96, 31), 1.2)
        p.add(f'<path fill-rule="evenodd" d="{rim}" fill="{GOLD}"/>')
        p.letters(live[0], GOLD, 4, 5, live[1] + (0.5 if not i else 0))
        p.add("</g></g>")
    p.frame(box(101, 0, 100, 30), 2, GOLD, paper, 2.6)
    p.word("GEO FRONT", NARROW_BOLD, (2, 38, 97, 28), GOLD)
    p.word("CENTRAL DOGMA", NARROW_BOLD, (2, 78, 97, 28), GOLD)
    for i, letter in enumerate("ABCDEFGH"):
        p.word(letter, BOLD, (100 + 30 * i, 40, 28, 25), GOLD)
    for i in range(10):
        p.word(str(i), BOLD, (100 + 30 * (i % 5), 70 + 30 * (i // 5), 24, 25), GOLD)
    p.word("-", BOLD, (251, 100, 20, 25), GOLD, free=False)


# Digits of a display


def seven(p, digit, right, top, w, h, t, color):
    """A digit of seven segments whose right edge lies at right."""
    m, c, d, g = h / 2, t * 0.6, t / 2, 0.16
    k = c / 2
    sides = {
        "a": [(k, k), (c, 0), (w - c, 0), (w - k, k), (w - t, t), (t, t)],
        "f": [(k, k), (t, t), (t, m - d), (d, m), (0, m), (0, c)],
        "g": [(d, m), (t, m - d), (w - t, m - d), (w - d, m), (w - t, m + d), (t, m + d)],
    }
    sides["b"] = [(w - x, y) for x, y in reversed(sides["f"])]
    sides["e"] = [(x, h - y) for x, y in reversed(sides["f"])]
    sides["c"] = [(w - x, h - y) for x, y in sides["f"]]
    sides["d"] = [(x, h - y) for x, y in reversed(sides["a"])]
    for name in ("abcdef", "bc", "abged", "abgcd", "fgbc", "afgcd", "afgecd", "abc", "abcdefg", "abfgcd")[digit]:
        p.shape([(x + right - w, y + top) for x, y in inset(sides[name], g)], color)


def edges(p, place):
    """Where the ink in a place starts and ends, to a part of a pixel."""
    x, y, w, h = place
    part = p.data[y : y + h, x : x + w, 3] / 255
    level, upright = part.max(0), part.max(1)
    result = []
    for start, line in ((x, level), (y, upright)):
        full = np.nonzero(line > 0.9)[0]
        a, b = full.min(), full.max() + 1
        result += [start + a - (line[a - 1] if a else 0), start + b + (line[b] if b < len(line) else 0)]
    return result


def readout(p, cells, w, h, t, color):
    for digit, place in enumerate(cells):
        _, right, top, foot = edges(p, place)
        seven(p, digit, right, (top + foot - h) / 2, w, h, t, color)


def num_pow(p):
    readout(p, [(20 * (i % 5), 30 * (i // 5), 20, 30) for i in range(10)], 18, 28.4, 4, GOLD)
    readout(p, [(20 * (i % 5), 62 + 30 * (i // 5), 20, 26) for i in range(10)], 12.4, 20.4, 2.4, GOLD)
    for x, y, w, h in ((102, 36.4, 4, 6), (102, 49.2, 4, 6), (104, 99, 2, 3), (104, 106, 2, 3)):
        p.shape(box(x, y, w, h), GOLD)


def ja01(p):
    readout(p, [(20 * (i % 5), 30 * (i // 5), 20, 30) for i in range(10)], 16, 26, 3.8, "#fff")


# Names of the units and the Angels


def b_f00(p):
    for i, (unit, pilot) in enumerate(zip(UNITS, PILOTS, strict=True)):
        y = 40 * i
        p.word(unit, "mincho", (0, y, 35, 38))
        p.word(pilot, NARROW, (35, y + 1, 72, 16))
        p.word("号機", "mincho", (35, y + 17, 38, 19))
        p.word(unit, "mincho", (0 if i % 2 == 0 else 40, 220 + 40 * (i // 2), 36, 38))
    # The scenario with Jet Alone writes the numbers from ten on with everyday letters.
    plain = p.archive.endswith("JA.HAR")
    ten, ones = ("十", "一二三四五六七") if plain else ("拾", "壱弐参四伍六七")
    for i, letters in enumerate([*ORDINALS, *(ten + c for c in ones)]):
        x, y = (198, 40 * (i - 8)) if i > 7 else (108, 40 * i)
        second = len(letters) > 1
        # The tail of the first letter reaches into the next one.
        p.word("第", "mincho", (x + 2, y, 32 if second else 34, 38), until=31)
        if second:
            p.word(ten, "mincho", (x + 35, y + (0 if plain else 1), 18, 17 if plain else 18))
            p.word(letters[1], "mincho", (x + 35, y + 19, 18, 21 if plain else 20))
            p.word("使徒", "mincho", (x + 53, y + 17, 36, 19))
        else:
            tenth = ten if letters == "拾" else letters
            p.word(tenth, "mincho", (x + 36, y + 7, 16 if letters != "拾" else 17, 30), heavy=0.3)
            p.word("使徒", "mincho", (x + 53, y + 17, 36, 19))
    p.word("EVA", ROMAN, (199, 291, 49, 35), upright=2.5, until=46)
    p.word("量産機", "mincho", (244, 291, 44, 20))
    for text, x, y in (("012", 300, 299), ("3456789", 199, 329)):
        for i, digit in enumerate(text):
            p.word(digit, ROMAN, (x + 20 * i, y, 17, 19), upright=2.5, heavy=0.6)
    p.word("km", NARROW_BOLD, (157, 338, 18, 14))
    p.word("%", NARROW, (59, 360, 15, 14), heavy=0.25)
    readout(p, [(110 + 20 * i, 360, 14, 20) for i in range(10)], 10.4, 17.4, 2, "#fff")
    p.shape([(313.6, 374.4), (315.7, 374.4), (313.9, 380), (311.9, 380)], "#fff")
    for i, (number, name) in enumerate(zip(ROWS, ENGLISH, strict=True)):
        if p.english:
            p.set(name, NARROW, (301, 20 * i, 53, 20), CREAM, 12.5, heavy=0.2)
        else:
            p.word(f"tangel{number:02}", "card", (297, 20 * i, 60, 20))
    if p.english:
        p.set("BOTH", NARROW_BOLD, (3, 200, 32, 16), CREAM, 11, "left")
        p.set("SYNC", NARROW_BOLD, (2, 339, 42, 13), CREAM, 10, "left")
        p.set("TO ZERO AREA", NARROW_BOLD, (1, 361, 46, 13), CREAM, 9, "left")
        p.set("ARMOR", NARROW_BOLD, (111, 319, 37, 15), CREAM, 10, "left")
    else:
        p.word("両機", "mincho", (2, 200, 33, 16))
        p.word("シンクロ率", "mincho", (0, 338, 45, 15))
        p.word("ゼロエリアまで", "mincho", (0, 360, 50, 15))
        p.word("耐久度", "mincho", (109, 318, 43, 17))


def b_f01(p):
    navy, blue = (57, 68, 105), cards.hexed((122, 172, 210))
    for i in range(15):
        n = i + 3
        x, y = 60 * (i % 2), 20 * (i // 2)
        text = f"{n}{'RD' if n == 3 else 'TH'} ANGEL"
        size = (5.6 if n < 10 else 5, 13, 1.9)
        p.word(text, "squared", (x + 1, y, 59, 16), blue, navy, size, rim=(cards.hexed(navy), 1.1), heavy=0.25)


def b_f02(p):
    for text, x, w, until in (("J", 0, 27, 25), ("A", 38, 42, None)):
        p.word(text, ROMAN, (x, 0, w, 38), upright=1.5, until=until)
    for x in (32, 87):
        p.add(f'<circle cx="{x}" cy="31.5" r="4.9" fill="{CREAM}"/>')


# Silhouettes


def smooth(share):
    """A flat shape enlarged, with even curves as sharp as the disc's. Lines thinner than a pixel stay."""
    big = zoom(gaussian_filter(share, 0.55, mode="nearest"), SCALE, order=3, grid_mode=True, mode="nearest")
    high, low = (
        zoom(gaussian_filter(f(share, 3), 0.6, mode="nearest"), SCALE, order=1, grid_mode=True, mode="nearest")
        for f in (maximum_filter, minimum_filter)
    )
    tone = (big - (high + low) / 2) / np.maximum(high - low, 0.35)
    return ((low + (high - low) * (tone * 4 + 0.5).clip(0, 1) - 0.05) / 0.9).clip(0, 1)


def full(p):
    """The full color of a flat picture."""
    return p.data[p.data[..., 3] == 255][0]


def silhouette(p):
    p.paint(smooth(p.data[..., 3] / 255), full(p))


def without(alpha, places):
    alpha = alpha.copy()
    for x, y, w, h in places:
        alpha[y : y + h, x : x + w] = 0
    return alpha


def outlined(p, words, share):
    """A head and the names beside it. Where a name lies on the head, a faint rim parts them."""
    ink = full(p)
    color, whole = cards.hexed(ink[:3].astype(int)), smooth(share)
    masks = []
    laid = [(p.fitted(text, "squared", place, color, None, size, **more), place) for text, place, size, more in words]
    for more in (0, 0.8):
        for (letters, heavy), (x, y, *_) in laid:
            p.letters(letters, "#fff", x, y, heavy + more)
        masks.append(p.taken())
    letters, rim = masks[0], masks[1] - masks[0]
    p.paint((whole * (1 - 0.55 * rim) * (1 - letters) + letters).clip(0, 1), ink)


def named(texts, member, dx, clear=()):
    """A unit's head from the picture that has it without a name, and its name."""

    def drawn(p):
        share = without(p.data[..., 3] / 255, [place for _, place, _ in texts] if member else [(14, 31, 91, 17)])
        if member:
            alpha = without(p.sister(member)[..., 3] / 255, clear)
            for _, (x, y, w, h), _ in texts:
                a = max(x, dx)
                share[y : y + h, a : x + w] = alpha[y : y + h, a - dx : x + w - dx]
        outlined(p, [(text, place, (5.6, 13, 1.9), {"heavy": 0.15} | more) for text, place, more in texts], share)

    return drawn


def left_half(p):
    """A darker head beside the start of its name."""
    word = [("EVA", (0, 30, 23, 13), (6.8, 9, 1.8), {"heavy": 0.15})]
    outlined(p, word, without(p.data[..., 3] / 255, EVA_CUT))


def over(lines, edge):
    """A silhouette with a name on dark blue over it. edge is the head's hidden outline as (y, x)."""

    def drawn(p):
        head = p.data[p.data[..., 3] == 255]
        ink = head[np.abs(head[:, :3] - (128, 164, 199)).sum(1).argmin()]
        navy, blue = (57, 68, 105), (131, 209, 240)
        share = np.where(np.abs(p.data[..., :3] - ink[:3]).sum(-1) < 60, p.data[..., 3] / 255, 0)
        # What the words hide of the head goes on to where its outline would be.
        y, x = np.mgrid[: share.shape[0], : share.shape[1]] + 0.5
        for x0, y0, w, h in (place for _, place in lines):
            here = (x > x0 - 1) & (x < x0 + w + 2) & (y > y0 - 1) & (y < y0 + h + 1)
            share[here] = (x < np.interp(y, *zip(*edge, strict=True)))[here]
        p.paint(smooth(share), ink)
        for text, place in lines:
            rim = cards.hexed(navy), 1.4
            p.word(text, "squared", place, cards.hexed(blue), navy, (6.6, 7.6, 1.5), heavy=0.1, rim=rim)

    return drawn


# Plates of the units and buildings


def plate(p, x, y, w, h, line, foot=None):
    """A plate that gets darker to the right, with a cut corner."""
    ground = p.across(y + 2, 4, x + 12, x + w, 6)
    corner = [(x + 10.3, y), (x + w, y), (x + w, y + h), (x, y + h), (x, y + 10.3)]
    p.shape(corner, ground)
    if foot is not None:
        p.shape(box(x + 1, foot + 2, w - 1, y + h - foot - 2), p.across(foot + 4, 12, x + 3, x + w, 6))
        p.line([(x + 1, foot + 1), (x + w, foot + 1)], line, 2)
    p.line([(x + w, y + 1), (x + 10.9, y + 1), (x + 1, y + 10.9), (x + 1, y + h)], line, 2)


def vunit1(p):
    pale, aqua = "#fdfabd", "#bdfcfe"
    for i in range(7):
        y, color = 40 * i, pale if i < 6 else aqua
        plate(p, 0, y, 150, 40, (60, y))
        if p.english:
            p.set("ARMOR", NARROW_BOLD, (110, y + 4, 36, 14), color, 10, "right")
        else:
            p.word("耐久度", "mincho", (106, y + 3, 42, 17), color, "columns")
        if i < 5:
            # The tip of the first letter reaches to where most of the names start.
            x = 36 if i else 37
            p.word(PILOTS[i], NARROW, (x, y + 6, 106 - x, 15), color, "columns")
            if p.english:
                p.set(f"0{i}", ROMAN, (9, y + 5, 26, 30), color, 21, heavy=0.3)
                p.set("UNIT", NARROW_BOLD, (37, y + 22, 32, 13), color, 11, "left")
            else:
                p.word(UNITS[i], "mincho", (7, y + 6, 28, 30), color, "columns")
                p.word("号機", "mincho", (35, y + 20, 31, 17), color, "columns")
        else:
            wide, until = ((50, 44), (41, None))[i - 5]
            p.word("EVA", ROMAN, (8, y + 6, wide, 34), color, "columns", upright=2.5, until=until)
            if i == 6:
                p.word("dummy system", NARROW, (46, y + 5, 61, 17), color, "columns")
            word = (("BOTH", (56, y + 6, 40, 14)), ("SERIES", (54, y + 22, 50, 14)))[i - 5]
            if p.english:
                p.set(word[0], NARROW_BOLD, word[1], color, 11, "left")
            else:
                word = (("両機", (53, y + 4, 34, 17)), ("量産機", (50, y + 21, 46, 19)))[i - 5]
                p.word(word[0], "mincho", word[1], color, "columns")


def vunit2(p):
    gray, tan = "#d9e2e0", "#fcdabc"
    rows = [("電", "源ビル", "POWER\nBUILDING", 0, 52), ("武", "器庫ビル", "ARMORY\nBUILDING", 40, 52)]
    rows += [("兵", "装ビル", "WEAPON\nBUILDING", 100, 52), ("防", "御施設", "DEFENSE\nFACILITY", 140, 52)]
    rows += [("国", "連軍", "UN\nFORCES", 180, 32), ("ネルフ", "本部", "NERV\nHQ", 220, 30)]
    for first, rest, english, y, wide in rows:
        color = tan if first == "国" else gray
        plate(p, 0, y, 130, 55 if y == 40 else 40, (60, y), 76 if y == 40 else None)
        if p.english:
            p.set(english, NARROW_BOLD, (9, y + 5, 74, 31), color, 11.5, "left")
            p.set("ARMOR", NARROW_BOLD, (84, y + 4, 40, 14), color, 10, "right")
            continue
        p.word("耐久度", "mincho", (86, y + 3, 41, 17), color, "columns")
        if first == "ネルフ":
            p.word(first, "mincho", (4, y + 5, 53, 31), color, "columns", until=48)
            p.word(rest, "mincho", (52, y + 19, 30, 17), color, "columns")
        else:
            p.word(first, "mincho", (8, y + 6, 28, 30), color, "columns", heavy=0.4)
            p.word(rest, "mincho", (36, y + 20, wide - 6, 15 if y == 40 else 17), color, "columns")
    plate(p, 130, 220, 130, 40, (190, 220))
    p.word("J", ROMAN, (137, 224, 22, 34), tan, "columns", upright=1.5, until=19)
    p.word("A", ROMAN, (160, 224, 28, 34), tan, "columns", upright=1.5, until=26)
    for x in (158.3, 190):
        p.add(f'<circle cx="{x}" cy="255" r="1.9" fill="{tan}"/>')
    p.word("2", ROMAN, (184, 221, 13, 19), tan, "columns", upright=1.5)
    if p.english:
        p.set("ARMOR", NARROW_BOLD, (214, 224, 40, 14), tan, 10, "right")
    else:
        p.word("耐久度", "mincho", (216, 223, 41, 17), tan, "columns")
    weapons = [("EVA量産機の剣", "MP Eva Blade"), ("パレットライフル", "Pallet Rifle"), ("ライフル", "Rifle")]
    weapons += [("ポジトロンライフル", "Positron Rifle"), ("ポジトロン・S", "Positron S"), ("シールド", "Shield")]
    weapons += [("強化シールド", "Strong Shield"), ("マステマ", "Mastema"), ("デュアルソー", "Dual Saw")]
    for i, (japanese, english) in enumerate(weapons):
        if p.english:
            p.set(english, NARROW_BOLD, (134, 20 * i, 122, 20), gray, 11.5)
        else:
            p.word(japanese, "mincho", (131, 20 * i, 128, 20), gray, heavy=0.15)


# Bars at the top and the bottom


def window(p, outside, light, dark, light_from, paper):
    """A cut in a bar with a light edge below and right and a dark one above and left."""
    inner, middle = inset(outside, 2), inset(outside, 1)
    if paper:
        p.shape(inner, paper)
    p.add(f'<path fill-rule="evenodd" d="{path(outside)}{path(inner)}" {p.fill(light)}/>')
    edge = [middle[1], middle[0], *middle[: light_from - 1 : -1]]
    a, b = edge[-1], edge[-2]
    p.line([(edge[0][0] + 1, edge[0][1]), *edge[1:-1], (a[0], a[1] + (1 if b[1] < a[1] else 0))], dark, 2)


def bars(p):
    """The dark teal bar for the Angel above the gold one for the unit."""
    y = 0
    teal = [(159, y), (512, y), (512, y + 45), (107, y + 45)]
    gauge = [(161, 6), (334, 6), (334, 18), (328, 25), (182, 25), (182, 34)]
    gauge += [(176, 41), (130, 41), (130, 30), (136, 23), (154, 23), (154, 13)]
    panel = [(357.5, 6), (400, 6), (400, 33.5), (393.5, 41), (327, 41), (327, 30), (333, 23), (352, 23), (352, 12.5)]
    ends = [(108, y + 44), (512, y + 44)]
    bar(p, y, teal, gauge, panel, (250, y + 24), (250, y + 7), (250, y + 44), ends, (112, 512))
    for text, x, w in (("Durability", 192, 52), ("Hayflick", 248, 45), ("AT", 299, 17)):
        p.word(text, REGULAR, (x, y + 28, w, 12), color_of(p, y + 30, x, w), "columns")
    y += 50
    gold = [(0, y), (394, y), (343, y + 45), (0, y + 45)]
    panel = [(122.5, 5), (162, 5), (162, 32.5), (155.5, 40), (84, 40), (84, 29), (89.5, 22), (117, 22), (117, 11.5)]
    gauge = [(194.5, 5), (368, 5), (368, 17), (362, 24), (216, 24), (216, 33)]
    gauge += [(209.5, 40), (164, 40), (164, 29), (170, 22), (188, 22), (188, 12)]
    ends = [(0, y + 1), (393, y + 1)]
    bar(p, y, gold, gauge, panel, (250, y + 23), (250, y + 6), (250, y + 1), ends, (4, 394))
    for text, x, w in (("Durability", 225, 53), ("Hayflick", 280, 46), ("AT", 327, 18)):
        p.word(text, REGULAR, (x, y + 27, w, 12), color_of(p, y + 29, x, w), "columns")


def color_of(p, y, x, w):
    """The color of the brightest pixels of a dim word."""
    part = p.data[y : y + 6, x : x + w].reshape(-1, 4)
    part = part[:, :3] * part[:, 3:] / 255
    return cards.hexed(part[np.argsort(part.sum(1))[-6:]].mean(0).round().astype(int))


def bar(p, y, whole, gauge, panel, light, dark, glow, line, span):
    """One of them. light, dark and glow are places with the colors of the edges and the line along the bar."""
    gauge, panel = ([(a, b + y) for a, b in points] for points in (gauge, panel))
    hole = path(inset(gauge, 1))
    ground = p.across(y + 42, 1, *span, 10)
    p.add(f'<path fill-rule="evenodd" d="{path(whole)}{hole}" fill="{ground}"/>')
    left, right = gauge[0][0], gauge[1][0]
    shade = p.gradient(f'x1="{left}" x2="{right}" y1="0" y2="0"', [(0, (0, 0, 0, 0)), (1, (0, 0, 0, 215))])
    p.shape(box(left, gauge[0][1] - 1, right - left, 1), shade)
    dark_paper = p.across(int(panel[4][1]) - 14, 8, int(panel[4][0]) + 3, int(panel[1][0]) - 3, 5)
    window(p, gauge, light, dark, 7, None)
    window(p, panel, light, dark, 4, dark_paper)
    a, b = line
    way = 1.13
    ends = [(a[0] + way, a[1] - 1), (b[0], a[1] - 1), (b[0], a[1] + 1), (a[0] - way, a[1] + 1)]
    if a[0] == 0:
        ends = [(0, a[1] - 1), (b[0] + way, a[1] - 1), (b[0] - way, a[1] + 1), (0, a[1] + 1)]
    p.shape(ends, glow)


def well(p, x, y):
    """The dark ground of a gauge."""
    upper = [(30, 0), (200, 0), (200, 8.5), (194, 15), (24, 15), (24, 7)]
    lower = [(6, 17), (24, 17), (24, 15), (48, 15), (48, 24), (41.5, 31), (0, 31), (0, 24)]
    for points, row, x0, x1 in ((upper, 6, 25, 194), (lower, 21, 3, 48)):
        p.shape([(a + x, b + y) for a, b in points], p.across(y + row, 5, x + x0, x + x1, 6))


def status(p):
    bars(p)
    well(p, 0, 100)
    well(p, 200, 100)


def strip(p):
    """The blue band behind a silhouette, along its slanted end."""
    if p.name == "b_a00":
        ground = [(0, 0), (512, 0), (512, 9), (158, 9), (107.6, 54), (0, 54)]
        line, rows, at = [(0, 54), (107.6, 54), (158, 9), (512, 9)], (2, 4, 0, 512), 9
        tones = [(x, p.data[54, x] if x < 107 else p.data[9, max(x, 160)]) for x in range(0, 512, 22)]
    else:
        ground = [(0, 46), (343.4, 46), (393.8, 1), (512, 1), (512, 55), (0, 55)]
        line, rows = [(0, 46), (343.4, 46), (393.8, 1), (512, 1)], (50, 4, 0, 512)
        tones = [(x, p.data[46, x] if x < 343 else p.data[1, max(x, 396)]) for x in range(0, 512, 22)]
    p.shape(ground, p.across(*rows, 10))
    p.line(line, p.gradient('x1="0" x2="512" y1="0" y2="0"', [(x / 512, tone) for x, tone in tones]), 2)


# Gauges, arrows and marks


def btl02(p):
    p.frame(box(0, 0, 24, 10), 2, GOLD, "#000", 3)
    for x, y in ((27, 2), (2, 13)):
        stops = [((i + 0.5) / 6, p.data[y + i, x + 10]) for i in range(6)]
        tone = p.gradient(f'x1="0" x2="0" y1="{y}" y2="{y + 6}"', stops)
        p.shape(box(x, y, 20, 6), tone, 1.6)


def gem(p, points, tip, x):
    """A dark jewel that points down at a unit."""
    p.shape(inset(points, -0.9), (30, 16, 40, 130))
    p.flush()
    by_depth(p, points, (x, 0, 32, 21))
    p.add(f'<path fill-rule="evenodd" d="{path(points)}{path(inset(points, 1.1))}" {p.fill((x + 16, 1))}/>')
    p.shape(tip, (x + 16, 23))


def unit2(p):
    for i, x in enumerate((0, 40, 80)):
        body = [(x + a, b) for a, b in ((5, 1), (27, 1), (31, 9), (23.2, 20), (8.8, 20), (1.2, 9))]
        tip = [(x + a, b) for a, b in ((10, 21.6), (22, 21.6), (16.9, 28.4), (15.1, 28.4))]
        p.shape([(x + 9, 20), (x + 23, 20), (x + 22.6, 22), (x + 9.4, 22)], (30, 16, 40, 170))
        p.shape(inset(tip, -0.9), (30, 16, 40, 130))
        gem(p, body, tip, x)
    for i in range(5):
        p.word(f"0{i}", BOLD, (20 * i, 30, 17, 11), cards.hexed(p.data[36, 1, :3].astype(int)))
    p.word("EVA", NARROW_BOLD, (100, 30, 19, 11), cards.hexed(p.data[36, 102, :3].astype(int)))


def home(p, x, y, apex=16.0, text=None):
    """A unit's mark: a house shape with light along its left slope."""
    points = [(x + apex + a, y + b) for a, b in ((0, 0), (16, 21.6), (10.8, 32), (-10.8, 32), (-16, 21.6))]
    p.shape(points, "#000", 0.8)
    inner = inset(points, 1.25)
    row = y + 20
    left, right = int(x + apex - 10), int(x + apex + 10)
    tones = [(0, p.data[row, left]), (1, p.data[row, right])]
    p.shape(inner, p.gradient(f'x1="{left}" x2="{right}" y1="0" y2="0"', tones), 0.4)
    a, b = np.array(inner[4]), np.array(inner[0])
    way = (b - a) / np.hypot(*(b - a))
    side = np.array((-way[1], way[0]))
    light = [a, b, b + side * 2 - way * 1.2, a + side * 2 + way * 2.4]
    bright, plain = p.data[y + 9, int(x + apex - 6)].copy(), p.data[row, left]
    bright = np.maximum(bright, (plain * 0.3 + 255 * 0.7))
    tone = p.gradient(
        'x1="{:.2f}" y1="{:.2f}" x2="{:.2f}" y2="{:.2f}"'.format(*a, *(a + side * 2.2)),
        [(0, (*bright[:3], 255)), (0.45, (*bright[:3], 255)), (1, (*bright[:3], 0))],
    )
    p.shape([tuple(q) for q in light], tone)


def target(p, x, y, big):
    """An arrow at a mark in a broken ring."""
    yellow, brown = "#ffff00", (133, 14)
    p.add('<g stroke="#4a3500" stroke-opacity="0.45" stroke-width="0.9">')
    arrow = [(x - 13.2, y - 14.2), (x - 0.4, y - 8), (x - 4.4, y - 5.4), (x - 7.2, y - 1.4)]
    p.shape(arrow, yellow)
    p.add("</g>")
    p.shape(inset(arrow, 1.2), (160, 140, 28, 255))
    p.add(f'<circle cx="{x}" cy="{y}" r="2.9" {p.fill(brown)} stroke="{yellow}" stroke-width="1.5"/>')
    r = 8.2 if big else 7.6
    for start in (-76, 14, 104):
        a, b = np.radians(start), np.radians(start + 62)
        ends = x + r * np.cos(a), y + r * np.sin(a), x + r * np.cos(b), y + r * np.sin(b)
        arc = "M{:.3f} {:.3f}A{} {} 0 0 1 {:.3f} {:.3f}".format(*ends[:2], r, r, *ends[2:])
        p.add(f'<path d="{arc}" fill="none" stroke="{yellow}" stroke-width="3"/>')
        dashes = 'stroke-dasharray="1.6 1.2" stroke-dashoffset="-1"'
        p.add(f'<path d="{arc}" fill="none" stroke="#c98a00" stroke-width="0.9" {dashes}/>')


def octagon(x, y, r, cut):
    half = [(-cut, -r), (cut, -r), (r, -cut), (r, cut)]
    return [(x + a, y + b) for a, b in half] + [(x - a, y - b) for a, b in half]


def by_depth(p, points, place):
    """A shape whose color depends on how far a spot lies inside it, above and below its middle, as on the disc."""
    x, y, w, h = place
    part = [Part(([(a - x, b - y, "line") for a, b in points],))]
    small, big = depths(part, (w, h)), depths(part, (w, h), SCALE)
    seen = p.data[y : y + h, x : x + w].copy()
    seen[..., :3] *= seen[..., 3:] / 255
    spots = np.arange(-1, 14, 0.25)
    low = ((np.arange(h) + 0.5) / h)[:, None]
    layer = 0
    fine = ((np.arange(h * SCALE) + 0.5) / (h * SCALE))[:, None]
    for half, whole in ((1 - low, 1 - fine), (low, fine)):
        tones = []
        for spot in spots:
            weight = np.exp(-(((small - spot) / 0.32) ** 2) / 2) * half**2 + 1e-9
            tones.append((seen * weight[..., None]).sum((0, 1)) / weight.sum())
        tones = np.array(tones)
        layer = layer + np.stack([np.interp(big, spots, tones[:, c]) for c in range(4)], -1) * whole[..., None]
    share = (big * SCALE + 0.5 * SCALE).clip(0, 1)
    whole = np.zeros_like(p.art)
    whole[y * SCALE : (y + h) * SCALE, x * SCALE : (x + w) * SCALE] = layer * share[..., None]
    p.paint(whole)


def units(p):
    p.add(f'<circle cx="16" cy="16" r="15.5" fill="{p.around(16, 16, 14.25, 0.75, 0.4)}"/>')
    p.blur("halo", 1.1)
    pink = cards.hexed(p.data[12, 56, :3].astype(int))
    letter = cached(p.folder, word(p.folder, "A", BOLD), p.ink((44, 4, 24, 24), None, None))
    p.add('<g filter="url(#halo)" opacity="0.8">')
    p.letters(letter[0], pink, 44, 4, letter[1])
    p.add("</g>")
    p.letters(letter[0], pink, 44, 4, max(letter[1] - 0.2, 0))
    cross = [(89, 0), (103, 0), (103, 9), (112, 9), (112, 23), (80, 23), (80, 9), (89, 9)]
    p.shape(cross, "#000")
    p.shape(inset(cross, 1), (96, 1))
    p.shape(inset(cross, 2), (84, 12))
    p.blur("deep", 1.5)
    p.defs += f'<clipPath id="cross"><path d="{path(inset(cross, 2))}"/></clipPath>'
    p.add('<g clip-path="url(#cross)"><g filter="url(#deep)">')
    p.line([(96, 7), (96, 16)], "#000", 4.5, extra='stroke-linecap="round"')
    p.line([(86, 16), (106, 16)], "#000", 5.4, extra='stroke-linecap="round"')
    p.add("</g></g>")
    target(p, 133.5, 14.5, True)
    target(p, 133.5, 44.5, False)
    ja = p.archive.endswith("JA.HAR")
    for x in (0, 40, 80):
        home(p, x, 40)
        home(p, x + 1, 100)
        if ja:
            p.word("01", BOLD, (x + 6, 54, 21, 15), "#000000", "columns bright")
        p.word("J.A.", BOLD, (x + 5, 115, 24, 14), "#000000", "columns bright")
    p.word("EVA", NARROW_BOLD, (120, 60, 21, 13), "#000000")
    for i in range(5):
        p.word(f"0{i}", BOLD, (30 * i, 79, 22, 15), "#000000")
    if not ja:
        thin = octagon(167, 16, 14.5, 8)
        p.line(thin, cards.hexed(p.data[1, 167, :3].astype(int)), 1, True)
        by_depth(p, octagon(167, 49, 15, 7.4), (151, 33, 32, 32))


def guide(p):
    for x, y in ((15.5, 8), (47.5, 4), (79.5, 1)):
        corners = (0, -0.4), (11.6, 29), (5.8, 29), (0, 21), (-5.8, 29), (-11.6, 29)
        points = [(x + a, y + b) for a, b in corners]
        left, top = int(x - 15.5), 0
        p.shape(inset(points, -1.1), (40, 14, 30, 170), 0.8)
        p.shape(points, (int(x) - 5, y + 14))
        inner = inset(points, 1.5)
        stops = [(i / 24, p.data[y + 4 + i, left + 15]) for i in range(0, 14, 2)]
        stops += [(i / 24, stops[1][1]) for i in (19, 24)]
        p.shape(inner, p.gradient(f'x1="0" x2="0" y1="{y + 4}" y2="{y + 28}"', stops))


def bugyo1(p):
    """A square target with stripes. The city's map has the same one in white."""
    n = 64
    seen = p.data.copy()
    seen[..., :3] *= seen[..., 3:] / 255
    y, x = (np.mgrid[: n * SCALE, : n * SCALE] + 0.5) / SCALE
    away = np.minimum(np.minimum(x, n - x), np.minimum(y, n - y))
    # Inside, the rings only depend on how far they lie from the edge, as in the middle row.
    ring = np.array([seen[32, int(d)] for d in np.arange(0, 32)])
    soft = np.stack([np.interp(away, np.arange(32) + 0.5, ring[:, c]) for c in range(4)], -1)
    solid = ring[[0, 10, 13, 16]].mean(0)
    whole = np.isin(np.floor(away), (0, 10, 13, 16))
    beside = np.isin(np.floor(away), (11, 12, 14, 15))
    soft = np.where(beside[..., None], ring[np.floor(away).astype(int)], soft)
    # The stripes depend on x + y, and come back after 17 pixels.
    column, row = np.mgrid[1:10, 11:53]
    phase = (column + row + 1) % 17
    tones = np.array([seen[column[phase == k], row[phase == k]].mean(0) for k in range(17)])
    spots = np.arange(18)
    at = (x + y) % 17
    stripes = np.stack([np.interp(at, spots, np.append(tones[:, c], tones[0, c])) for c in range(4)], -1)
    art = np.where(whole[..., None], solid, np.where((away < 10)[..., None], stripes, soft))
    p.paint(art)


def cross(p):
    """The white square with four dark bars and a dot that marks a place on the map."""
    p.shape(box(0, 0, 64, 64), "#fff")
    for x, y, w, h in ((27, 2, 9, 22), (27, 39, 9, 23), (2, 27, 22, 9), (39, 27, 23, 9)):
        by_depth(p, box(x, y, w, h), (x, y, w, h))
    p.add(f'<circle cx="31.5" cy="31.5" r="5.5" fill="{p.around(31.5, 31.5, 5.5, 0.75, 0.5)}"/>')


def arms(p):
    """Four blades around a target."""
    if p.name == "bugyo2":
        blade = [(1, 0), (15.6, 0), (37.2, 37.4), (37.4, 39), (35.4, 38.4), (0, 14.6)]
    else:
        blade = [(4, 3), (18, 3), (39.4, 41.4), (39, 42), (3, 17)]
    inside = np.zeros((84, 84))
    shapes = []
    for flip in ((1, 1), (-1, 1), (1, -1), (-1, -1)):
        points = [(a if flip[0] > 0 else 84 - a, b if flip[1] > 0 else 84 - b) for a, b in blade]
        shapes.append(points[:: flip[0] * flip[1]])
        inside = np.maximum(inside, depths([Part(([(a, b, "line") for a, b in points],))], (84, 84)))
    edge = p.around(42, 42, 58, 2, 1.5, (inside > 0.4) & (inside < 1.6))
    fill = p.around(42, 42, 58, 2, 2, inside > 2.6)
    for points in shapes:
        inner = inset(points, 2) if p.name == "bugyo2" else inset(points, 1.7)
        # Close to the tip the edges meet, and an inset would turn over.
        near = [q for q in inner if np.hypot(q[0] - 42, q[1] - 42) > 15]
        hidden = [q for q in inner if np.hypot(q[0] - 42, q[1] - 42) <= 15]
        if len(hidden) > 1:
            place = inner.index(hidden[0])
            near.insert(place, np.mean(hidden, 0).tolist())
            inner = near
        p.shape(inner, fill)
        p.add(f'<path fill-rule="evenodd" d="{path(points)}{path(inner)}" fill="{edge}"/>')


def smap00(p):
    """The small map: its picture from the models, with the frame, letters and marks drawn on it."""
    ground = p.folder / "hud/smap00-ground.png"
    with Image.open(ground) as image:
        p.art[:] = np.asarray(image.convert("RGBa")).astype(float)
    orange = "#ffb000"
    lines = [(122 - (6 if i % 3 == 0 else 4), y) for i, y in enumerate(np.arange(16) * 12 + 13)]
    for x, y in lines:
        p.shape(box(x, y - 1.2, 120 - x, 2.4), orange)
    p.word("ABCDEFGH", BOLD, (7, 2, 110, 11), orange, (22, 60, 40), pitch=1.6, heavy=0.6)
    p.add(f'<path fill-rule="evenodd" d="{path(box(0, 0, 122, 202))}{path(box(2, 2, 118, 198))}" fill="#00ff00"/>')
    p.flush()
    p.art[202 * SCALE :] = 0
    for x, y, r, spot in ((3, 206.2, 2.7, (3, 206)), (9, 205.2, 1.7, (9, 205)), (15, 206.2, 2.7, (15, 206))):
        p.add(f'<circle cx="{x}" cy="{y}" r="{r}" {p.fill(spot)}/>')


EVA_CUT = [(0, 30, 23, 13)]
MODEL = "PRODUCTION MODEL"
BATTLE = {
    "ic_ne001": ic_ne001,
    "ic_ne014": ic_ne001,
    "ic_ne01": ic_ne01,
    "ic_ne02": eva_twice,
    "ic_ne03": small_tag(("J.A.", (8, 1, 18, 14)), ("–2", (26, 1, 16, 14))),
    "ic_ne00": small_tag(("EVA–01", (4, 1, 46, 14))),
    "ic_ne05": small_tag(("J.A.", (4, 1, 46, 14))),
    "ic_na001": ic_na001,
    "build": build,
    "power0": power0,
    "power1": power1,
    "power2": power2,
    "ja02": ja02,
    "yosou": yosou,
    "ic": ic,
    "demo": demo,
    "num_pow": num_pow,
    "ja01": ja01,
    "b_f00": b_f00,
    "b_f01": b_f01,
    "b_f02": b_f02,
    "vunit1": vunit1,
    "vunit2": vunit2,
    "status": status,
    "b_status": bars,
    "b_stat0": lambda p: well(p, 0, 0),
    "b_stat1": lambda p: well(p, 0, 0),
    "b_a00": strip,
    "b_e": strip,
    "btl02": btl02,
    "unit2": unit2,
    "units": units,
    "unit": units,
    "guide": guide,
    "bugyo1": bugyo1,
    "bugyo2": arms,
    "bugyo3": arms,
    "smap00": smap00,
    "b_ja": silhouette,
    "b_e00": named([("EVA 00 PROTO TYPE", (15, 32, 95, 17), {"span": (3, 90), "until": 78})], "b_e10l", 67, EVA_CUT),
    "b_e01": named([("EVA 01 TEST TYPE", (14, 31, 96, 17), {"span": (3, 93), "until": 91})], None, 0),
    "b_e02": named(
        [("EVA 02", (36, 18, 38, 16), {}), (MODEL, (17, 33, 96, 17), {"span": (3, 93), "until": 86})], "b_e12r", 52
    ),
    "b_e03": named(
        [("EVA 03", (35, 17, 38, 16), {}), (MODEL, (15, 32, 98, 17), {"span": (2, 95), "until": 76})], "b_e13r", 33
    ),
    "b_e04": named(
        [("EVA 04", (35, 17, 38, 16), {}), (MODEL, (15, 32, 98, 17), {"span": (2, 95), "until": 76})], "b_e13r", 33
    ),
    "b_a10": over(
        [("EVA 02", (70, 6, 42, 8)), ("PRODUCTION", (70, 14, 70, 9)), ("MODEL", (70, 23, 44, 8))],
        [(4, 75), (8, 78), (32, 83)],
    ),
    "b_a11": over(
        [("MASS", (75, 6, 34, 8)), ("PRODUCTION", (75, 14, 66, 9)), ("MODEL", (75, 23, 41, 8))],
        [(6, 72), (12, 75), (30, 75), (33, 74)],
    ),
}
BATTLE |= {f"b_a0{i}": silhouette for i in (1, 2, 3, 5, 6, 7, 8, 9)}
BATTLE |= {f"b_e1{i}r": silhouette for i in (1, 2, 3)}
BATTLE |= {f"b_e1{i}l": left_half for i in range(4)}
ARCHIVES = {"BTL/BTL2D.HAR", "GAME/JA.HAR"}
# Two marks on the ground of the maps have no name.
MARKS = {"c5e076": cross, "91d199": bugyo1}


def catalog(folder):
    """{reference: (row, the Japanese picture's reference, how to draw it)}"""
    rows = [row for row in load_catalog(folder) if row.get("rgba")]
    base = {(row["archive"], row["index"]): row["rgba"] for row in rows if row["lang"] == "base"}
    found = {}
    for row in rows:
        way = MARKS.get(row["rgba"][:6])
        if row["archive"] in ARCHIVES and row["member"]:
            way = BATTLE.get(Path(row["member"]).stem)
        if way:
            found.setdefault(row["rgba"], (row, base[row["archive"], row["index"]], way))
    return found


def targets(folder):
    files = {}
    for key, (row, *_) in catalog(folder).items():
        language = "en-" if row["lang"] == "en" else ""
        files[key] = folder / "hud" / f"{Path(row['member'] or 'mark').stem}-{language}{key[:8]}.png"
    return files


def finished(folder):
    return [(key, path) for key, path in targets(folder).items() if path.is_file()]


def ground_of_map(folder, tools):
    """The small map goes through the models of the rooms once."""
    file = folder / "hud/smap00-ground.png"
    if file.exists():
        return
    import rooms  # It needs the models, which nothing else here does.

    (key,) = (key for key, (row, *_) in catalog(folder).items() if Path(row["member"] or "").stem == "smap00")
    small = rooms.opaque(original(folder, key).convert("RGBA"))
    art = rooms.steady({key: small}, tools, ["soft", "close"])[key]
    file.parent.mkdir(parents=True, exist_ok=True)
    Image.blend(art["soft"].convert("RGBA"), art["close"].convert("RGBA"), 0.5).save(file)


def draw_one(folder, key, path):
    row, base, way = catalog(folder)[key]
    picture = Picture(folder, row, base)
    way(picture)
    picture.save(path)
    return path.stem, picture.report


def render(folder, workers, tools, names):
    files, known = targets(folder), catalog(folder)
    todo = {k: p for k, p in files.items() if not names or p.stem.split("-")[0] in names}
    if any(Path(known[key][0]["member"] or "").stem == "smap00" for key in todo):
        ground_of_map(folder, tools)
    with ProcessPoolExecutor(workers) as pool:
        jobs = {pool.submit(draw_one, folder, key, path): path for key, path in todo.items()}
        for job in as_completed(jobs):
            name, report = job.result()
            print(name, *(f"{text} {off}" for off, text in sorted(report, reverse=True)[:4]), sep=", ", flush=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--folder", type=Path, default=Path("build/native/hd"))
    parser.add_argument("--workers", type=int, default=10)
    parser.add_argument("--tools", type=Path, default=Path("build/native/hd/upscalers"))
    parser.add_argument("names", nargs="*", help="only these, for example b_f00")
    render(**vars(parser.parse_args()))
