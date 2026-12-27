"""A picture of the battle display that is drawn anew at 4x: exact shapes, and letters laid over the disc's."""

from io import BytesIO
from pathlib import Path

import cards
import numpy as np
import outlines
import panels
from copies import original
from fitting import moved
from hud_letters import cached, word
from pack import load_catalog
from PIL import Image
from scipy.ndimage import gaussian_filter1d

SCALE = 4
GOLD = "#f9d22f"
CREAM = "#fdf18d"
NARROW, BOLD, NARROW_BOLD, REGULAR = "SansNarrow-Regular", "Sans-Bold", "SansNarrow-Bold", "Sans-Regular"
ROMAN = "Roman-Bold"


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
        place = f"{self.archive}:{row['member']}"
        self.patches = panels.translation().get(place, []) if self.english else []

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

    def plate(self, x, y, w, h, line, foot=None, cut=10.3):
        """A plate whose color changes to the right, with a cut corner and a line at the left and the top."""
        ground = self.across(y + 2, 4, x + max(12, round(cut) + 4), x + w, 6)
        self.shape([(x + cut, y), (x + w, y), (x + w, y + h), (x, y + h), (x, y + cut)], ground)
        if foot is not None:
            self.shape(box(x + 1, foot + 2, w - 1, y + h - foot - 2), self.across(foot + 4, 12, x + 3, x + w, 6))
            self.line([(x + 1, foot + 1), (x + w, foot + 1)], line, 2)
        self.line([(x + w, y + 1), (x + cut + 0.6, y + 1), (x + 1, y + cut + 0.6), (x + 1, y + h)], line, 2)

    # Words

    def ink(self, place, color, paper):
        """How much of the ink every pixel of a place has.

        The paper is clear, a color, or that of each column. A number is the channel that only the ink has.
        """
        x, y, w, h = place
        part = self.data[y : y + h, x : x + w]
        if paper is None:
            return part[..., 3] / 255
        part = part[..., :3] * part[..., 3:] / 255
        if isinstance(paper, int):
            return (part[..., paper] / color[paper]).clip(0, 1)
        if isinstance(paper, str):
            bright = paper == "columns bright"
            order = np.argsort(part.sum(-1) * (-1 if bright else 1), 0)[: max(h // 4, 1)]
            paper = np.median(np.take_along_axis(part, order[..., None], 0), 0)
            paper = gaussian_filter1d(paper, 4, axis=0, mode="nearest")[None]
        way = np.array(color, float) - np.array(paper, float)
        return (((part - paper) * way).sum(-1) / (way * way).sum(-1)).clip(0, 1)

    def word(self, text, face, place, color=CREAM, paper=None, size=None, pitch=None, rim=None, **options):
        """Letters laid over the word that the disc has in a place. A dash is a box of its own, for a space."""
        dash = options.get("dash")
        letters, heavy = self.fitted(text, face, place, color, paper, size, pitch, **options)
        if dash:
            self.shape(box(*dash), color)
        upright = 2.5 if face in ("mincho", "card") else 1
        self.letters(letters, color, *place[:2], heavy, options.get("upright", upright), rim)

    def fitted(self, text, face, place, color, paper=None, size=None, pitch=None, dash=None, slant=0, **options):
        h = place[3]
        seen = tuple(int(color[i : i + 2], 16) for i in (1, 3, 5))
        target = self.ink(place, seen, paper)
        if dash:
            x, y = int(dash[0]) - place[0], int(dash[1]) - place[1]
            target[max(y - 1, 0) : y + 3, x : x + int(dash[2]) + 1] = 0
        if face == "gothic":
            options = {"heavy": 0.12} | options
        if face in ("mincho", "card"):
            # Its upright strokes are the heavy ones. Small words close up if they are as heavy as on the disc.
            options = {"upright": 2.5, "heavy": 0.8 if h > 26 else 0.02} | options
        if pitch is None and " " in text:
            words = [len(w) for w in text.split()]
            options["breaks"] = [sum(words[:i]) for i in range(1, len(words))]
        letters, heavy, off = cached(self.folder, word(self.folder, text, face, size, pitch, slant), target, **options)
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

    def translated(self):
        """The English of the translation, set by its own renderer in the same fonts, sizes and places."""
        self.flush()
        for patch in self.patches:
            x, y, *_ = (SCALE * v for v in patch["rect"])
            text = panels.premultiplied(Image.frombytes("RGBA", *reversed(panels.words(patch, SCALE))))
            spot = self.art[y : y + text.shape[0], x : x + text.shape[1]]
            text = text[: spot.shape[0], : spot.shape[1]]
            spot += text - spot * text[..., 3:] / 255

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
        self.translated()
        data = BytesIO()
        panels.finish(self.art, self.disc).save(data, "PNG", compress_level=1)
        path.parent.mkdir(parents=True, exist_ok=True)
        cards.save(path, data.getvalue())
