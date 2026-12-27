"""Draw the Alfa System logo of the game's start and the title archive's spare ring at 4x.

The logo is flat: a square, a line, a brushed character and two rows of letters on white. The large letters
are arcs, curves and straight sides whose numbers were fitted until they cover as much of every pixel as on
the disc. The small print is the disc's words in a relative of its typeface, at its places, sizes and weight.
The ring is the same all the way round, so its shade by distance from the middle is all there is to it.
"""

import argparse
from pathlib import Path

import numpy as np
import outlines
from cards import colors, draw, hexed, ink, sheet
from copies import original
from lettering import face, outline
from pack import load_catalog
from PIL import Image
from scipy.interpolate import make_lsq_spline

SCALE = 4
OVER = 2
NAMES = "alfa", "title02"
SQUARE = 116.78, 199, 49.99, 57.03, 0.8  # x, y, width, height, radius of the corners
LINE = 243, ((0, 115.19), (168, 283), (294, 512))  # One pixel high.
# The sign after the character: its middle, and the radius of the white and of the blue.
DOT = 160.57, 249.88, 3.8, 1.28
EDGE = 1.2  # Pixels this close to the ring's sharp edge can lie on it.
LETTERS = (
    (
        "M174.53 241.31 V215.3 A10.87 12.64 0 0 1 198.16 215.3 V241.35 H189.67 V229.17 H184.36 V220.73 H189.7"
        " V214.2 A3.2 3.62 0 0 0 182.77 214.2 V241.32 Z"
    ),  # A
    "M199.63 201.49 H206.86 V241.36 H199.64 Z",  # l
    (
        "M208.77 241.36 V212.06 C208.41 206.03 214.2 201.19 218.38 201.21 C219.18 201.14 219.98 201.39 220.75"
        " 201.34 V209.42 C218.52 207.1 215.48 210.57 215.68 212.35 V214.35 H220.51 V222.39 H215.73 V241.36 Z"
    ),  # f
    (
        "M244.61 241.09 H237.64 V228.12 A5.15 6.07 0 1 0 235.55 232.5 V241.42 C234.6 241.51 233.7 241.53 "
        "232.38 241.55 C226 242.16 220.2 234.23 220.4 227.41 C219.84 219.78 226.21 212.15 233.13 212.87 "
        "C239.52 212.74 244.93 218.36 244.61 227 Z"
    ),  # a
    (
        "M271.34 209.72 C268.55 207.53 265.06 211.22 265.48 213.68 C265.58 217.93 269.3 223.62 268.95 229.57 "
        "C269.21 236.18 263.42 241.1 259.09 240.77 H254.73 V231.61 C257.09 234.18 261.32 231.47 260.84 227.55"
        " C260.9 224.27 256.92 218.44 257.36 212.55 C257.13 205.67 264.12 198.5 271.34 200.78 Z"
    ),  # S
    (
        "M271.26 214.09 H278.57 V229.49 A3.22 3.6 0 0 0 285.31 229.49 V214.13 H292.67 V240.68 C293.05 249.08 "
        "286.84 256.05 281.6 255.59 H277.75 V247.84 C282.87 247.98 285.7 244.44 285.43 239.56 C283.71 240.75 "
        "281.93 241.52 280.27 241.42 C275.74 241.64 270.94 236.57 271.25 231.83 Z"
    ),  # y
    (
        "M312.7 221.77 C309.19 220.44 307.22 223.75 306.68 229.05 C306.05 235.71 303.11 242.48 294.27 241.91 "
        "V233.38 C297.84 234.99 299.41 230.49 300.14 223.58 C300.53 217.28 306.14 211.63 312.7 212.77 Z"
    ),  # s
    (
        "M314.48 206.34 H322.2 V213.25 H326.86 V221.38 H322.27 V230 C322.17 232.61 323.65 233.39 326.79 "
        "232.53 V240.47 C319.64 244.06 314.11 237.51 314.48 233.01 Z"
    ),  # t
    (
        "M352.26 229.04 H336.68 V223.22 H344.69 A5.29 6.09 0 1 0 344 229.59 L349.24 235.79 C346.36 238.58 "
        "342.77 240.75 339.82 240.58 C332.96 240.99 326.61 233.65 327.14 225.76 C326.82 217.61 333.49 211.02 "
        "339.43 211.48 C346.2 211.19 352.43 216.84 352.26 229.44 Z"
    ),  # e
    (
        "M354.16 241.14 V225.1 A10.69 11.88 0 0 1 372.2 216.08 A10.49 11.26 0 0 1 390.27 224.28 V241.09 "
        "H382.75 V225.54 A3.14 3.66 0 0 0 375.83 225.54 V241.09 H368.46 V225.51 A3.07 3.71 0 0 0 361.67 "
        "225.51 V241.14 Z"
    ),  # m
)
# Text, x, baseline, width and height of an em, and how much wider the letters are set than drawn.
PRINT = (
    ("Game", 174.34, 254.9, 11.2, 12.85, 0.958),
    ("deveropment", 206.02, 254.86, 11.4, 12.75, 0.945),
    ("company", 291.44, 254.88, 11.1, 12.8, 0.967),
    ("since", 338.45, 254.86, 11.35, 12.75, 0.924),
    ("1988", 364.72, 254.87, 11.63, 11.65, 0.984),
)
PRINT_FACE = "DejaVu Sans", "Condensed"
WEIGHT = 0.42  # Added around the small print, as that typeface is lighter than the disc's.


def catalog(folder):
    """{reference: name}"""
    rows = [r for r in load_catalog(folder) if r["archive"] == "GAME/TITLE.HAR"]
    return {r["rgba"]: name for r in rows if (name := Path(r["member"]).stem) in NAMES}


def finished(folder):
    files = [(key, folder / "maker" / f"{name}.png") for key, name in catalog(folder).items()]
    return [(key, path) for key, path in files if path.is_file()]


def words(lines, weight):
    """The small print as SVG."""
    em = face(*PRINT_FACE)["head"].unitsPerEm
    result = ""
    for text, x, y, wide, high, room in lines:
        for letter in text:
            path, _, advance = outline(letter, *PRINT_FACE)
            move = f"translate({x:.3f} {y}) scale({wide / em:.6f} {-high / em:.6f})"
            result += f'<path transform="{move}" stroke-width="{weight * em / (wide * high) ** 0.5:.2f}" d="{path}"/>'
            x += advance / em * wide * room
    return f'<g stroke-linejoin="round">{result}</g>'


def character(cover):
    """The brushed character, white on the square, traced from the disc."""
    x, y, w, h, _ = (round(v) for v in SQUARE)
    white = 1 - cover[y : y + h, x : x + w]
    white[:, [0, -1]] = white[[0, -1]] = 0
    parts = outlines.pieces(np.where(white < 0.04, 0, white))
    brush, spot = max(parts, key=lambda p: p[0].sum())
    return outlines.path(outlines.trace(brush)[0], spot[0] + x, spot[1] + y)


def logo(image):
    paper, blue = colors(image)
    x, y, w, h, round_ = SQUARE
    dot_x, dot_y, white, inner = DOT
    row, runs = LINE
    paper, blue = hexed(paper), hexed(blue)
    body = (
        f'<rect width="100%" height="100%" fill="{paper}"/><g fill="{blue}" stroke="{blue}" stroke-width="0">'
        f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="{round_}"/>'
        + "".join(f'<rect x="{a}" y="{row}" width="{b - a}" height="1"/>' for a, b in runs)
        + "".join(f'<path d="{d}"/>' for d in LETTERS)
        + words(PRINT, WEIGHT)
        + f'<path fill="{paper}" d="{character(ink(image, *colors(image)))}"/>'
        f'<circle cx="{dot_x}" cy="{dot_y}" r="{white}" fill="{paper}"/>'
        f'<circle cx="{dot_x}" cy="{dot_y}" r="{inner}"/></g>'
    )
    return draw(sheet(body, SCALE * OVER, image.size)).convert("RGB").reduce(OVER)


def distance(size, count):
    """How far count by count points lie from the middle of a square."""
    at = (np.arange(count) + 0.5) * size / count - size / 2
    return np.hypot(at, at[:, None])


def side(far, alpha):
    """The shade by distance on one side of the ring's edge, which goes on level past its ends."""
    order = np.argsort(far, kind="stable")
    far, alpha = far[order], alpha[order]
    low, high = far[0], far[-1]
    inner = np.linspace(low, high, max(3, round((high - low) / 1.5)))[1:-1]
    shade = make_lsq_spline(far, alpha, np.r_[[low] * 4, inner, [high] * 4])
    return lambda at: shade(np.clip(at, low, high))


def ring(image):
    """It gets brighter outward, stops at a sharp edge, and a faint glow follows."""
    data = np.asarray(image.convert("RGBA")).astype(float)
    size, alpha = len(data), data[..., 3]
    far = distance(size, size)
    rough = np.array([alpha[abs(far - r) < 0.5].mean() for r in range(1, size // 2)])
    drop = np.argmin(np.diff(rough)) + 1.5
    ends = far[alpha > 0].min() - 2, far[alpha > 0].max() + 2
    within = (far > ends[0]) & (far < drop - EDGE)
    beyond = (far > drop + EDGE) & (far < ends[1])
    inside, outside = side(far[within], alpha[within]), side(far[beyond], alpha[beyond])
    # The pixels on the edge say how much of them lies inside it.
    on = abs(far - drop) <= EDGE
    share = (alpha[on] - outside(far[on])) / (inside(far[on]) - outside(far[on]))
    edge = drop - EDGE + 2 * EDGE * share.mean()
    large = distance(size, size * SCALE)
    share = ((edge - large) * SCALE + 0.5).clip(0, 1)
    art = np.empty((*large.shape, 4))
    art[..., :3] = data[alpha > 0][0, :3]
    art[..., 3] = share * inside(large) + (1 - share) * outside(large)
    return Image.fromarray(art.round().clip(0, 255).astype(np.uint8))


def premultiplied(image):
    return np.asarray(image.convert("RGBA").convert("RGBa")).astype(int)


def render(folder):
    (folder / "maker").mkdir(exist_ok=True)
    for key, name in catalog(folder).items():
        image = original(folder, key)
        art = (logo if name == "alfa" else ring)(image)
        art.save(folder / "maker" / f"{name}.png", compress_level=1)
        off = np.abs(premultiplied(art.convert("RGBa").reduce(SCALE).convert("RGBA")) - premultiplied(image)).max(2)
        print(f"{name}: largest difference {off.max()}, {(off > 64).sum()} pixels differ by more than 64")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--folder", type=Path, default=Path("build/native/hd"))
    render(parser.parse_args().folder)
