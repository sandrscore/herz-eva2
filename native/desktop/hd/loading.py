"""Draw the small logo and the running strip of the loading screen at 4x.

The logo is logo.py's title logo, laid over the small one. The strip repeats one word seven times, each the same
to the pixel. Its letters are 10 pixels high, so they are drawn: E, G, L, I, O and S are Noto Serif, whose
shapes and weight are the closest. V, A and N have thin and very thick strokes that no typeface has, and are
built from strokes and serifs. All places and widths were fitted to the disc.
"""

import argparse
from pathlib import Path
from xml.etree import ElementTree as ET

import logo
import numpy as np
from cards import draw, sheet
from copies import original
from lettering import face, outline
from maker import premultiplied
from pack import load_catalog

SCALE = 4
OVER = 2
NAMES = "nowload1", "nowload2"
# Where the small picture lies on the title logo: x, y and title pixels per small pixel.
PLACE = -0.704, -2.016, 2.1875, 2.176
OUTLINE = 3  # The white around the Mincho is a little stronger than on the title.
STEP = 92  # From word to word
TOP, BOTTOM = 0.47, 9.79
SERIF = 0.62
SHIFT = -6  # The numbers below were measured from 6 pixels before a word.
TYPE = "Noto Serif", "Bold"
# Letter, x, width
SET = [("E", 6.0, 8.73), ("G", 39.01, 9.68), ("E", 47.26, 9.0), ("L", 56.36, 7.76), ("I", 64.18, 4.33)]
SET += [("O", 68.06, 8.61), ("S", 86.13, 8.34)]
# Strokes: x at the top, x at the bottom, width. Then serifs: left, right, and whether at the top.
STROKES = [(15.08, 18.34, 0.95), (20.93, 17.41, 2.21)]  # V
STROKES += [(25.34, 21.27, 0.94), (24.74, 28.0, 3.38)]  # A
STROKES += [(31.1, 31.1, 0.59), (38.27, 38.27, 0.92), (30.93, 34.78, 3.99)]  # N
STROKES += [(77.54, 77.54, 0.96), (84.29, 84.29, 0.93), (77.52, 81.0, 3.72)]
SERIFS = [(14.3, 17.27, True), (20.05, 23.72, True), (21.66, 23.35, False), (26.54, 33.39, False)]
SERIFS += [(30.29, 33.19, False), (30.29, 31.5, True), (36.37, 40.28, True)]
SERIFS += [(76.41, 79.79, False), (76.41, 77.94, True), (82.62, 86.07, True)]


def catalog(folder):
    """{reference: name}"""
    rows = [r for r in load_catalog(folder) if r["archive"] == "GAME/SCREEN.HAR"]
    return {r["rgba"]: name for r in rows if (name := Path(r["member"]).stem) in NAMES}


def finished(folder):
    files = [(key, folder / "loading" / f"{name}.png") for key, name in catalog(folder).items()]
    return [(key, path) for key, path in files if path.is_file()]


def small_logo(title, size):
    """The title logo in the place and size of the small one."""
    x, y, across, down = PLACE
    svg = logo.logo(title, outline=OUTLINE)
    svg.set("viewBox", f"{x} {y} {size[0] * across} {size[1] * down}")
    svg.set("preserveAspectRatio", "none")
    svg.set("width", str(size[0] * SCALE * OVER))
    svg.set("height", str(size[1] * SCALE * OVER))
    art = draw(ET.tostring(svg, encoding="unicode"))
    return art.convert("RGBa").reduce(OVER).convert("RGBA")


def word():
    """One word as SVG."""
    tall = BOTTOM - TOP
    result = ""
    for top, bottom, wide in STROKES:
        result += f'<path d="M{top} {TOP}h{wide}L{bottom + wide:.2f} {BOTTOM}h{-wide}Z"/>'
    for left, right, up in SERIFS:
        y = TOP if up else BOTTOM - SERIF
        result += f'<rect x="{left}" y="{y:.2f}" width="{right - left:.2f}" height="{SERIF}"/>'
    capital = face(*TYPE)["OS/2"].sCapHeight
    for letter, x, wide in SET:
        path, (left, _, right, _), _ = outline(letter, *TYPE)
        scale = wide / (right - left)
        move = f"translate({x - left * scale:.4f} {BOTTOM}) scale({scale:.6f} {-tall / capital:.6f})"
        result += f'<path transform="{move}" d="{path}"/>'
    return result


def strip(size):
    words = "".join(
        f'<g transform="translate({x + SHIFT} 0)">{word()}</g>' for x in range(-STEP, size[0] + STEP, STEP)
    )
    body = f'<rect width="100%" height="100%" fill="#020202"/><g fill="#fefefe">{words}</g>'
    return draw(sheet(body, SCALE * OVER, size)).convert("RGB").reduce(OVER)


def render(folder):
    (folder / "loading").mkdir(exist_ok=True)
    keys = {Path(r["member"]).stem: r["rgba"] for r in load_catalog(folder) if r["archive"] == "GAME/TITLE.HAR"}
    title = original(folder, keys["title00"])
    for key, name in catalog(folder).items():
        image = original(folder, key)
        art = small_logo(title, image.size) if name == "nowload1" else strip(image.size)
        art.save(folder / "loading" / f"{name}.png", compress_level=1)
        off = np.abs(premultiplied(art.convert("RGBa").reduce(SCALE).convert("RGBA")) - premultiplied(image))
        print(f"{name}: average difference {off.mean():.1f}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--folder", type=Path, default=Path("build/native/hd"))
    render(parser.parse_args().folder)
