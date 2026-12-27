"""Build the clock, action prompts and menu sheets directly from the player's texture catalog."""

import argparse
import json
import subprocess
from pathlib import Path
from xml.etree import ElementTree as ET

import cards
import clock
import contour_stills
import controls
import copies
import faces
import gauge
import logo
import menus
import redraws
import signs
from pack import compile_pack, load_catalog
from PIL import Image

# Drawn in the 144 by 34 logical frame. The vertical Mincho stems are
# heavier than the crossbars. Leave open space between the horizontal strokes.
HOUR = """
M6.45 5.2 L9.05 6.65 H10.85 L11.85 5.15 L13.95 7.1 L13.1 8.1
V26.5 Q12.6 27.25 11 27.35 V25.65 H8.65 V27.75 L6.45 28.4 Z
M8.65 8.15 V15.2 H11 V8.15 Z M8.65 16.65 V24.2 H11 V16.65 Z
M16.3 3.85 L19.85 4.5 L19.05 5.35 V13.35 H16.3 Z
M13.65 8.25 H20.2 L21.7 5.95 L23.85 8.95 L23.4 9.65 H13.95 Z
M13.2 12.95 H21.05 L22.6 10.7 L24.85 13.5 L24.45 14.35 H13.45 Z
M13.3 17.2 H21.65 L23 15.25 L24.95 17.85 L24.5 18.6 H13.65 Z
M18.7 14.35 L22.1 14.95 L21.35 15.85 V26.3
Q21.35 29.65 18.15 30.3 Q18.05 28.1 15.25 27.1 L15.25 26.35
Q18.7 26.85 18.7 25.95 Z
M13.95 19.15 Q17.55 20.65 16.9 23.45 Q16.1 25.6 14.6 24.15
Q14.7 21.7 13.7 19.65 Z
"""
MOMENT = """
M29.4 3.95 Q33.75 4.65 32.8 7.85 L30.25 7.95 Q30.35 6.2 29.15 4.35 Z
M26.1 8.1 H33.5 L35.05 5.95 L37.25 8.75 L36.85 9.5 H26.5 Z
M29.95 9.45 L33.2 10.1 L32.35 10.8 Q30.85 13.6 29.25 15.05
L28.5 14.55 Q29.6 12.05 29.95 9.45 Z
M26.85 13 Q31.25 14.45 31.6 17.55 L29.8 19.7
Q29.15 16.1 26.6 13.55 Z
M33.65 11.25 L36.65 13.6 L35.7 14.15 Q31.8 21.6 26.25 23.85 L25.95 23.2
Q30.65 19.3 33.65 11.25 Z
M34.35 18.25 L37.35 20.3 L36.35 20.95 Q32.3 27.65 26.45 30.2 L26.05 29.65
Q31.3 24.9 34.35 18.25 Z
M32.15 23.55 Q37.45 25.2 36.8 29.05 Q36 31.05 34.65 29.65
Q34.05 26.7 31.85 24.1 Z
M37.4 6.1 L40.65 6.95 L39.8 8.05 V22.85 L37.4 23.65 Z
M41.4 3.9 L44.95 4.75 L44.05 5.75 V26.15 Q44.05 29.7 40.85 30.3
Q40.7 28.2 37.8 26.6 V25.9 Q41.4 26.5 41.4 25.25 Z
"""
TIME = """
M0 0 H6.5 V1.8 H4.15 V13 H2.35 V1.8 H0 Z
M7.45 0 H9.35 V13 H7.45 Z
M10.9 13 V0 H13.6 L15.2 9.45 L16.85 0 H19.55 V13 H17.85 V3.25
L16.05 13 H14.35 L12.55 3.25 V13 Z
M21 0 H26.9 V1.8 H22.85 V5.5 H26.55 V7.25 H22.85 V11.2 H27 V13 H21 Z
"""


def rgb(color):
    return "#" + bytes(color[:3]).hex()


def panel(size, x, y, w, h, gold, glass):
    width, height = size
    svg = ET.Element(
        "svg",
        xmlns="http://www.w3.org/2000/svg",
        viewBox=f"0 0 {width} {height}",
        width=str(width * 4),
        height=str(height * 4),
        fill=rgb(gold),
    )
    ET.SubElement(
        svg,
        "rect",
        x=str(x + 1),
        y=str(y + 1),
        width=str(w - 2),
        height=str(h - 2),
        rx="3.4",
        fill=rgb(glass),
        opacity=str(glass[3] / 255),
    )
    ET.SubElement(
        svg,
        "rect",
        x=str(x + 1),
        y=str(y + 1),
        width=str(w - 2),
        height=str(h - 2),
        rx="3.4",
        fill="none",
        stroke=rgb(gold),
        **{"stroke-width": "2"},
    )
    return svg


def frame(image):
    if image.size != (144, 34):
        raise ValueError("unexpected clock frame dimensions")
    svg = panel(image.size, 0, 0, 144, 33, image.getpixel((72, 0)), image.getpixel((72, 16)))
    ET.SubElement(svg, "path", id="hour", d=HOUR)
    ET.SubElement(svg, "path", id="moment", d=MOMENT)
    ET.SubElement(svg, "path", id="time", d=TIME, transform="translate(49 30) rotate(-90)")
    return svg


def prompt(image, i):
    if image.size != ((194, 120) if i % 2 else (236, 58)):
        raise ValueError("unexpected action prompt dimensions")
    x, y = [(42, 0), (0, 62), (0, 0), (0, 0)][i]
    gold = image.getpixel((x + 50, y))
    svg = panel(image.size, x, y, 193, 57, gold, image.getpixel((x + 50, y + 20)))
    # The printed symbols are offset from the axes of the four pointers.
    # Rotate the housing around its tip, then draw the button upright.
    tx, ty, angle, stem, cx, cy = [
        (0, 29, 0, 42, 21.5, 29.5),
        (97, 0, 90, 62, 97.5, 21.5),
        (235, 29, 180, 42, 214.5, 29.5),
        (97, 120, 270, 63, 97.5, 98.5),
    ][i]
    ET.SubElement(
        svg,
        "path",
        transform=f"translate({tx} {ty}) rotate({angle})",
        d=(f"M0 -.5 L14.5 -15 H31.6 Q36 -15 36 -10.6 V-2 H{stem} V2 H36 V10.6 Q36 15 31.6 15 H14.5 L0 .5 Z"),
    )
    badge = ET.SubElement(svg, "g", transform=f"translate({cx} {cy})")
    colors = sorted(image.getcolors(image.width * image.height), reverse=True)
    disk, ink = [c for n, c in colors if c[3] == 255 and c != gold][:2]
    ET.SubElement(badge, "circle", r="10.5", fill=rgb(disk))
    symbol = ET.SubElement(badge, "g", fill="none", stroke=rgb(ink), **{"stroke-width": "2"})
    if i == 0:
        ET.SubElement(symbol, "circle", r="6.45")
    else:
        ET.SubElement(
            symbol,
            "path",
            d=["", "M-6 -6 L6 6 M-6 6 L6 -6", "M-5.5 -5.5 H5.5 V5.5 H-5.5 Z", "M0 -7 L7 5 H-7 Z"][i],
        )
    return svg


def save_master(folder, name, svg):
    ET.indent(svg)
    master = folder / (name + ".svg")
    png = folder / (name + ".png")
    ET.ElementTree(svg).write(master)
    subprocess.run(["rsvg-convert", master, "-o", png], check=True)
    return png


def story_references(rows):
    """Also catch full-screen scene art filed under a different texture family."""
    return {
        r["rgba"] for r in rows
        if r.get("rgba") and r["archive"].startswith(("EVENT/", "IM/"))
        and r["size"][0] >= 512 and r["size"][1] >= 256
    }


def render(folder, glyphs=None):
    rows = load_catalog(folder)
    clock.render(folder)
    custom = []
    duel = []
    symbols = []
    prompts = ["imwin_00", "imwin_01", "imwin_02", "imwin_03"]
    drawn, used = set(), set()
    for row in rows:
        name = Path(row["member"]).stem
        title = row["archive"] == "GAME/TITLE.HAR" and logo.SHEETS.get(name)
        plate = row["archive"] == "GAME/TITLE.HAR" and name in menus.PLATES
        face = folder / "copies" / f"{copies.SAME.get(name, name)}.png" if plate else None
        if plate and not face.exists():
            print(f"No face for {name}. Run copies.py first to include it.")
            continue
        if title or plate or name in menus.SHEETS.get(row["archive"], ()):
            # Many translated sheets have no text to translate and equal the base ones.
            if row["rgba"] not in drawn:
                drawn.add(row["rgba"])
                with Image.open(folder / "original" / f"{row['rgba']}-{row['size'][0]}.png") as image:
                    master = f"{name}-{row['lang']}"
                    if master in used:
                        master += "-" + Path(row["archive"]).stem
                    used.add(master)
                    svg = title(image) if title else menus.sheet(name, image, row, face)
                    png = save_master(folder, master, svg)
                custom.append((row["rgba"], png))
            continue
        if row["archive"] == "SYS/SYSTEM.HAR" and row["lang"] == "base" and name.startswith(
            ("window01", "button", "arrow")
        ):
            with Image.open(folder / "original" / f"{row['rgba']}-{row['size'][0]}.png") as image:
                png = save_master(folder, name, controls.render(name, image))
            target = custom if name == "window01" else symbols
            target.append((row["rgba"], png))
            continue
        if row["archive"] != "GAME/SCREEN.HAR":
            continue
        if name not in ("atbar_ft", "atbar_bt"):
            if row["lang"] != "base":
                continue
            if name == "time_num":
                custom.append((row["rgba"], folder / "digits.png"))
                continue
            if name not in prompts and name != "time_bar":
                continue
        with Image.open(folder / "original" / f"{row['rgba']}-{row['size'][0]}.png") as image:
            if name in prompts:
                svg = prompt(image, prompts.index(name))
            elif name == "time_bar":
                svg = frame(image)
            else:
                svg = gauge.sheet(image, row)
                name += "-" + row["lang"]
        png = save_master(folder, name, svg)
        target = duel if row["member"] == "atbar_bt.zpt" else custom
        target.append((row["rgba"], png))
    if symbols:
        compile_pack(folder, [], symbols, folder / "controls-test.hd")
    if duel:
        compile_pack(folder, [], duel, folder / "duel-test.hd")
    # Model-enlarged stills and skins stay in the review library only.
    for tool in (faces, copies):
        art = tool.finished(folder)
        if not art:
            print(f"No pictures from {tool.__name__}.py. Run it first to include them.")
        custom += art
    if any(row.get("rgba") == signs.SHOP for row in rows):
        with Image.open(folder / "original" / f"{signs.SHOP}-128.png") as image:
            custom.append((signs.SHOP, save_master(folder, "shop-window", signs.shop(image))))
    # The loader keys on pixels, so a shared map background can also
    # override a scene even when no stills directory is included.
    native = story_references(rows)
    custom = [(key, png) for key, png in custom if key not in native]
    for tool in (redraws, contour_stills, cards):
        art = tool.finished(folder)
        if not art:
            print(f"No pictures from {tool.__name__}.py. Run it first to include them.")
        custom += art
    write_preview(folder, custom, glyphs)


def write_preview(folder, custom, glyphs):
    compile_pack(folder, [], custom, folder / "preview.hd", glyphs)
    masters = {key: file.relative_to(folder).with_suffix("").as_posix() for key, file in custom}
    (folder / "masters.js").write_text("const masters=" + json.dumps(masters) + ";\n")
    (folder / "index.html").write_bytes(Path(__file__).with_name("index.html").read_bytes())


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--folder", type=Path, default=Path("build/native/hd"))
    parser.add_argument("--glyphs", type=Path)
    render(**vars(parser.parse_args()))
