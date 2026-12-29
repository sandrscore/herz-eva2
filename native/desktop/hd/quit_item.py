"""The title menu's Quit, which the disc does not have, set like the menu's other items.

It has a sheet of its own. In the PS2's resolution it is part of the program: without options this
writes native/desktop/quit_item.inc. The HD pack gets a sharp one. hud.py puts it into every pack
that it builds, and --add PACK into one that is there already, without building it again."""

import argparse
import json
import subprocess
import zlib
from pathlib import Path
from xml.etree import ElementTree as ET

import menus
import numpy as np
import packfile
from catalog import assets, digest
from lettering import outline
from PIL import Image

SIZE = 160, 48
SCALE = 4
# The disc's lettering is slightly heavier than the fonts. In its pixels, around each stroke.
HEAVIER = 0.12
# Pixels for each unit of the font across and down, and the baseline: the averages of the disc's items.
JAPANESE = "ゲーム終了", menus.MINCHO, 0.0217, 0.0218, 21.7
ENGLISH = "QUIT", menus.LATIN, 0.0113, 0.01224, 37.88
LEFT, RIGHT = 2.5, 146.97
INCLUDE = Path(__file__).resolve().parents[1] / "quit_item.inc"


def line(svg, words, left=None, right=None, outlined=0):
    text, font, sx, sy, baseline = words
    pen, glyphs = 0, []
    for c in text:
        path, bounds, advance = outline(c, *font)
        glyphs.append((pen, path, bounds))
        pen += advance
    start = left - (glyphs[0][0] + glyphs[0][2][0]) * sx if right is None else right - (glyphs[-1][0] + glyphs[-1][2][2]) * sx
    group = ET.SubElement(svg, "g", fill="#ffffff", transform=f"translate({start:.4f} {baseline}) scale({sx} {-sy})")
    if outlined:
        group.set("stroke", "#ffffff")
        group.set("stroke-width", f"{2 * outlined / (sx * sy) ** 0.5:.3f}")
    ET.SubElement(group, "title").text = text
    for x, path, _ in glyphs:
        ET.SubElement(group, "path", d=path, transform=f"translate({x} 0)")


def draw(outlined=0):
    w, h = SIZE
    svg = ET.Element("svg", xmlns="http://www.w3.org/2000/svg", width=str(w), height=str(h), viewBox=f"0 0 {w} {h}")
    line(svg, JAPANESE, left=LEFT, outlined=outlined)
    line(svg, ENGLISH, right=RIGHT, outlined=outlined)
    return svg


def render(svg, file, scale):
    ET.ElementTree(svg).write(file.with_suffix(".svg"))
    subprocess.run(["rsvg-convert", "-z", str(scale), file.with_suffix(".svg"), "-o", file], check=True)
    return Image.open(file).convert("RGBA")


def original():
    """In the PS2's resolution and its 129 steps of alpha. Drawn 8 times as large and averaged."""
    w, h = SIZE
    with_edges = render(draw(HEAVIER), INCLUDE.parents[2] / "build/native/hd/quit-sd.png", 8)
    alpha = np.asarray(with_edges)[..., 3].reshape(h, 8, w, 8).mean((1, 3)) / 255
    return (alpha * 128 + 0.5).astype(np.uint8)


def write_include():
    rows = ["    " + "".join(f"{v}," for v in row) for row in original()]
    text = "/* Made by hd/quit_item.py: the title menu's Quit, one byte of alpha for each pixel */\n"
    INCLUDE.write_text(text + f"enum {{ QUIT_WIDTH = {SIZE[0]}, QUIT_HEIGHT = {SIZE[1]} }};\n"
                       "static const unsigned char quit_alpha[] = {\n" + "\n".join(rows) + "\n};\n")


def finished(folder):
    """A row like the catalog's and the sharp sheet, for pack.py. The key is that of the program's pixels."""
    text = INCLUDE.read_text()
    alpha = [int(v) for v in text[text.index("[] = {") + 6 : text.rindex("}")].replace("\n", "").split(",") if v.strip()]
    data = np.full((SIZE[1], SIZE[0], 4), 255, np.uint8)
    data[..., 3] = np.array([assets.ps2_to_png_alpha(a) for a in alpha]).reshape(SIZE[::-1])
    key = digest(data.tobytes())
    Image.fromarray(data).save(folder / "original" / f"{key}-{SIZE[0]}.png")
    art = folder / "quit-item.png"
    render(draw(), art, SCALE)
    row = {"rgba": key, "size": list(SIZE), "bits": 8, "cells": [[-1, "quit", 0, 0, 0, 150, 44]], "archive": "", "member": "quit item"}
    return row, art


def add(folder, path):
    """Copy a pack with this entry in it. The other entries stay as they are, byte by byte."""
    from pack import prepare

    row, art = finished(folder)
    (fields, samples, data), report = prepare(folder, row["rgba"], row, art, row["member"])
    temp = path.with_suffix(".tmp")
    with path.open("rb") as old, temp.open("wb") as new:
        tag, count, length, crc, fonts = packfile.HEADER.unpack(old.read(packfile.HEADER.size))
        index = old.read(length)
        if tag != packfile.TAG or len(index) != length or zlib.crc32(index) != crc:
            raise ValueError("not a pack, or a damaged one")
        end = path.stat().st_size
        shift = packfile.ENTRY.size + len(samples)
        moved, pos = bytearray(), 0
        for _ in range(count):
            *entry, at = packfile.ENTRY.unpack_from(index, pos)
            size = packfile.ENTRY.size + entry[0] * 4 * packfile.SAMPLES
            if tuple(entry[:4]) == fields[:4]:
                raise ValueError("it is in this pack already. Build the pack again to change it")
            moved += packfile.ENTRY.pack(*entry, at + shift) + index[pos + packfile.ENTRY.size : pos + size]
            pos += size
        # The new pictures go before the fonts, which are at the end.
        place = fonts or end
        moved += packfile.ENTRY.pack(*fields, place + shift) + samples
        new.write(packfile.HEADER.pack(tag, count + 1, len(moved), zlib.crc32(moved), place + shift + len(data) if fonts else 0) + moved)
        left = place - old.tell()
        while left:
            block = old.read(min(left, 16 << 20))
            new.write(block)
            left -= len(block)
        new.write(data)
        new.write(old.read())
    temp.replace(path)
    sheet = path.with_suffix(path.suffix + ".json")
    if sheet.exists():
        sheet.write_text(json.dumps(json.loads(sheet.read_text()) | {row["rgba"]: report}, indent=2) + "\n")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--folder", type=Path, default=Path("build/native/hd"))
    parser.add_argument("--add", type=Path, metavar="PACK")
    options = parser.parse_args()
    if options.add:
        add(options.folder, options.add.resolve())
    else:
        write_include()
