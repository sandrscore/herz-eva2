"""The title logo and the copyright lines below it.

The logo is flat artwork in three layers: white Latin letters, the long strokes with a
gradient from top to bottom, and black Mincho with a white rim. Its colors tell the layers
apart, so the first two are traced from the disc image at build time. The Mincho's thin
strokes are too fine to trace at this size and are set in type instead.
"""

from xml.etree import ElementTree as ET

import numpy as np
from lettering import lettering
from menus import canvas, color, ink
from PIL import Image, ImageDraw
from tracing import area, contours, curves, path, polygon

MINCHO = "Noto Serif CJK JP", "Bold"
# Rows of the Mincho. The Latin letters start right below.
TOP, BOTTOM = 10, 46
CENTURY = [("新", (153.5, 12.6, 57, 31.8)), ("世", (207.1, 12.6, 47.6, 32)), ("紀", (252.5, 12.9, 54.5, 31.9))]
# Straight strokes that the Mincho covers in part
COVERED = [(180, 0, 206, 75), (238, 37, 253, 60)]
RIM = 0.75
COPYRIGHT = [
    (0, [(1, 16, "©"), (22, 67, "GAINAX"), (89, 10, "/"), (100, 54, "Project"), (159, 39, "Eva."), (199, 9, "・"), (210, 69, "テレビ東京")]),
    (21, [(1, 16, "©"), (24, 44, "1997"), (72, 66, "GAINAX"), (138, 10, "/"), (152, 37, "EVA"), (190, 74, "製作委員会")]),
    (41, [(1, 16, "©"), (22, 66, "BANDAI"), (94, 45, "2003")]),
]


def around(field):
    """The highest value among a pixel and its neighbors."""
    f = np.pad(field, 1)
    return np.max([np.roll(f, (y, x), (0, 1)) for y in (-1, 0, 1) for x in (-1, 0, 1)], 0)[1:-1, 1:-1]


def layers(pixels):
    """Coverage of the gradient strokes, the white and the black, and the gradient's colors."""
    alpha = pixels[..., 3] / 255
    paint = pixels[..., :3] * alpha[..., None]
    solid = (pixels[..., 3] == 255) & (pixels[..., 0] > 200) & (pixels[..., 2] < 60)
    rows = np.flatnonzero(solid.sum(1) > 6)
    known = np.array([np.median(pixels[y][solid[y]], 0)[:3] for y in rows])
    heat = np.stack([np.interp(range(len(pixels)), rows, known[:, k]) for k in range(3)], 1)
    red, blue = heat[:, None, 0], heat[:, None, 2]
    strokes = ((paint[..., 0] - paint[..., 2]) / (red - blue)).clip(0, 1)
    white = ((paint[..., 2] - strokes * blue) / 255).clip(0, 1)
    return strokes, white, (alpha - strokes - white).clip(0, 1), heat


def convex(mask):
    """Fill in the convex hull of a mask."""
    points = sorted((int(x), int(y)) for y, x in zip(*np.nonzero(mask), strict=True))

    def half(points):
        out = []
        for x, y in points:
            while len(out) > 1:
                (ax, ay), (bx, by) = out[-2:]
                if (bx - ax) * (y - ay) - (by - ay) * (x - ax) > 0:
                    break
                out.pop()
            out.append((x, y))
        return out[:-1]

    image = Image.new("L", mask.shape[::-1])
    ImageDraw.Draw(image).polygon(half(points) + half(points[::-1]), fill=1, outline=1)
    return np.asarray(image) > 0


def shape(field, fit, level=0.5):
    return "".join(fit(c) for c in contours(field, level) if area(c) > 1.5)


def draw(parent, d, **style):
    style = {k.replace("_", "-"): v for k, v in style.items()}
    return ET.SubElement(parent, "path", d=d, **{"fill-rule": "evenodd"}, **style)


def logo(image, rim=RIM, outline=2.2):
    pixels = np.asarray(image.convert("RGBA")).astype(float)
    height, width = pixels.shape[:2]
    strokes, white, _, heat = layers(pixels)
    svg = canvas(width, height)
    # Trace the letters by their dark rims, as many of their own lines are thinner than a pixel.
    latin = white.copy()
    latin[:BOTTOM] = 0
    whole = pixels[..., 3] / 255 * (around(around(latin)) > 0.2)
    whole[:BOTTOM] *= strokes[:BOTTOM] > 0
    edge = shape(whole, curves)
    clip = ET.SubElement(svg, "clipPath", id="latin")
    ET.SubElement(clip, "path", d=edge, **{"clip-rule": "evenodd"})
    letters = ET.SubElement(svg, "g", **{"clip-path": "url(#latin)"})
    draw(letters, edge, fill="#000000")
    draw(letters, shape(latin, path, 0.12), fill="#ffffff")
    draw(letters, edge, fill="none", stroke="#000000", stroke_width=str(2 * rim))

    fill = ET.SubElement(svg, "linearGradient", id="heat", gradientUnits="userSpaceOnUse")
    for k, v in {"x1": "0", "x2": "0", "y1": "0", "y2": str(height)}.items():
        fill.set(k, v)
    for y in range(1, height, 2):
        middle = heat[max(0, y - 2) : y + 3].mean(0)
        ET.SubElement(fill, "stop", offset=f"{(y + 0.5) / height:.4f}", **{"stop-color": color(middle)})
    for x0, y0, x1, y1 in COVERED:
        part = np.zeros(strokes.shape, bool)
        part[y0:y1, x0:x1] = True
        hidden = (white > 0) | (pixels[..., 3] == 255)
        hidden[BOTTOM:] = False
        # The edge below the Mincho is unknown. Halfway across its pixels is the best guess.
        edge = convex((strokes > 0.6) & part) & hidden
        core = convex((strokes > 0.97) & part)
        strokes = np.where(core, 1, np.where(edge, np.maximum(strokes, 0.5), strokes))
    draw(
        svg,
        shape(strokes, lambda c: path(polygon(c, 0.6))),
        fill="url(#heat)",
        stroke="#000000",
        stroke_width=str(2 * rim),
        stroke_miterlimit="6",
        paint_order="stroke",
    )
    for outlined in (("#ffffff", outline), None):
        for text, box in CENTURY:
            lettering(svg, text, box, "#000000", *MINCHO, outlined=outlined)
    return svg


def copyright_lines(image):
    pixels = np.asarray(image.convert("RGBA")).astype(float)
    svg = canvas(*image.size)
    glow = ET.SubElement(svg, "filter", id="glow", x="-5%", y="-20%", width="110%", height="140%")
    ET.SubElement(glow, "feGaussianBlur", stdDeviation="0.6")
    back = ET.SubElement(svg, "g", filter="url(#glow)")
    coverage = pixels[..., 2] / 255 * pixels[..., 3] / 255
    for y, words in COPYRIGHT:
        for x, w, text in words:
            box = ink(coverage, (x, y, w, 19), 0.4)
            lettering(back, text, box, "#000000", *MINCHO, outlined=("#000000", 3))
            lettering(svg, text, box, "#ffffff", *MINCHO)
    return svg


SHEETS = {"title00": logo, "title10": copyright_lines}
