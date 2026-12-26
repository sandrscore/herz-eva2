"""Draw the clock's numeral sheet from editable curves in local cell coordinates."""

import argparse
import subprocess
from collections import Counter
from pathlib import Path
from xml.etree import ElementTree as ET

from pack import load_catalog
from PIL import Image

# Each path is a stroke centre line. The left and right bowls have slightly
# different widths. Preserve the open 4, the raised hook of 1 and the empty cell.
DIGITS = [
    "M12.7 7.2 C6.5 7.2 6.5 27.2 12.7 27.2 S18.9 7.2 12.7 7.2 Z",
    "M8.6 12.5 Q11.8 10.5 13.7 7.1 L13.7 28",
    "M7.8 12.9 C8.5 4.6 17.1 5.8 17.1 12 C17.1 17.7 8.3 21.8 7.9 27 H18",
    (
        "M7.9 11.2 C9.5 4.5 16.9 6.8 16.9 11.8 Q16.9 16.1 12.1 16.2 "
        "C20.1 16.2 18.4 27.2 12.6 27.2 Q8.9 27.2 7.9 22.3"
    ),
    "M18.4 21.6 H6.6 V20 L13.9 7.1 V28",
    "M17.9 7.7 H10.1 L8.9 16.6 C11.9 12.7 18 14.7 18 20.6 C18 28.3 10.3 29.8 8.6 22.5",
    "M17.2 10.9 Q16.1 7.1 13.2 7.1 C6.9 7.1 6.3 27.1 12.8 27.1 C18.9 27.1 19.2 15 13 15 Q9.8 15 8.2 18.4",
    "M7 7.7 H17.4 V8.6 Q11.9 17.3 10.2 28",
    "M13 16.1 C7.7 16.1 7.7 7.2 13 7.2 S18.3 16.1 13 16.1 C6.8 16.1 6.8 27.2 13 27.2 S19.2 16.1 13 16.1 Z",
    (
        "M7.8 23.2 Q9.1 27.2 12.2 27.2 C18.6 27.2 19.3 7.2 12.6 7.2 "
        "C6.6 7.2 6.6 19.3 12.5 19.3 Q15.7 19.3 17.3 15.8"
    ),
    "M12.3 12.8 V15.3 M12.3 25.4 V28",
    "",
]


def render(folder):
    row = next(
        r
        for r in load_catalog(folder)
        if r["archive"] == "GAME/SCREEN.HAR" and r["member"] == "time_num.zpt" and r["lang"] == "base"
    )
    w, h = row["size"]
    cells = row["cells"]
    if len(cells) != len(DIGITS) or any(c[-2:] != [20, 30] for c in cells):
        raise ValueError("unexpected time_num layout")
    with Image.open(folder / "original" / f"{row['rgba']}-{w}.png") as image:
        colors = Counter({c[:3]: n for n, c in image.getcolors(w * h) if c[3] == 255})
    color = "#{:02x}{:02x}{:02x}".format(*colors.most_common(1)[0][0])
    svg = ET.Element(
        "svg",
        xmlns="http://www.w3.org/2000/svg",
        viewBox=f"0 0 {w} {h}",
        width=str(w * 4),
        height=str(h * 4),
        fill="none",
        stroke=color,
        **{"stroke-width": "1.85", "stroke-linejoin": "round"},
    )
    for (_, _, i, x, y, _, _), path in zip(cells, DIGITS):
        if path:
            ET.SubElement(svg, "path", id=f"cell{i}", transform=f"translate({x} {y})", d=path)
    ET.indent(svg)
    ET.ElementTree(svg).write(folder / "digits.svg")
    subprocess.run(["rsvg-convert", folder / "digits.svg", "-o", folder / "digits.png"], check=True)
    # The rasterizer unpremultiplies partially covered pixels with rounding.
    # Use the palette colour exactly at every nonzero coverage.
    with Image.open(folder / "digits.png") as image:
        alpha = image.getchannel("A")
        result = Image.new("RGBA", image.size, color)
        result.putalpha(alpha)
        result.paste((0, 0, 0, 0), mask=alpha.point(lambda a: 255 if not a else 0))
        result.save(folder / "digits.png")
    print(row["rgba"])


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--folder", type=Path, default=Path("build/native/hd"))
    render(parser.parse_args().folder)
