#!/usr/bin/env python3
"""Draw the program's icon: herz.svg, herz.png, herz.ico for Windows, icon.inc for the window and side.bmp for the installer.

The bar of the H is a pulse, for the heart and for hertz, and the half disc is the game's. Small sizes have fewer and
thicker parts, and 16 pixels are set one by one. Needs Pillow and rsvg-convert."""
import io
import math
from pathlib import Path
import struct
import subprocess

from PIL import Image

HERE = Path(__file__).parent
RED, BLACK = "#d0142c", "#0b0a0c"
SIZES = (256, 128, 64, 48, 32, 24, 16)
WINDOW = (128, 48, 32, 16)
DETAILED = 48                       # and larger ones
DISC16 = ["##...", "###..", "##.#.", "#.##.", ".####", "..###", "..###", ".####", "####.", "####.", "###..", "##..."]
BAR16 = {4: "#.", 5: "##", 6: "##", 7: ".#"}


def band(inner, outer, start, end):
    def at(r, a):
        return f"{139 + r * math.cos(math.radians(a)):.2f},{128 + r * math.sin(math.radians(a)):.2f}"
    return (f'<path d="M{at(outer, start)} A{outer},{outer} 0 0 1 {at(outer, end)} L{at(inner, end)} '
            f'A{inner},{inner} 0 0 0 {at(inner, start)} Z"/>')


def drawing(detailed):
    if detailed:
        disc = "".join(band(47, 83, a, b) + band(87, 99, a, b) for a, b in ((-90, -60), (-52, -47), (-42, 14), (26, 90))) + band(19, 41, -90, 90)
        stems = "M22,52 H80 V64 H69 V192 H80 V204 H22 V192 H33 V64 H22 Z M90,52 H148 V64 H137 V192 H148 V204 H90 V192 H101 V64 H90 Z"
        pulse, width, gap = "M66,128.5 H76 L81,113 L89,144 L94,128.5 H104", 8.5, 14
    else:
        disc = "".join(band(48, 100, a, b) for a, b in ((-90, -58), (-42, 90))) + band(18, 38, -90, 90)
        stems = "M20,52 H74 V68 H64 V188 H74 V204 H20 V188 H30 V68 H20 Z M96,52 H150 V68 H140 V188 H150 V204 H96 V188 H106 V68 H96 Z"
        pulse, width, gap = "M60,128 H74 L81,100 L90,156 L97,128 H110", 13, 20
    return f'''<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 256 256">
<rect x="6" y="6" width="244" height="244" rx="50" fill="{BLACK}"/>
<g transform="translate(2 0)" fill="{RED}">
<g>{disc}</g>
<path d="{stems}" fill="{BLACK}" stroke="{BLACK}" stroke-width="{gap}" stroke-linejoin="round"/>
<path d="{stems}"/>
<path d="{pulse}" fill="none" stroke="{RED}" stroke-width="{width}" stroke-miterlimit="8"/>
</g>
</svg>
'''


def picture(size):
    svg = drawing(size >= DETAILED)
    if size == 16:
        svg = f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 256 256"><rect x="6" y="6" width="244" height="244" rx="50" fill="{BLACK}"/></svg>'
    png = subprocess.run(["rsvg-convert", "-w", str(size), "-h", str(size)], input=svg.encode(), capture_output=True, check=True).stdout
    image = Image.open(io.BytesIO(png)).convert("RGBA")
    if size == 16:
        for y, disc in enumerate(DISC16):
            for x, c in enumerate("##" + BAR16.get(y, "..") + "##." + disc):
                if c == "#":
                    image.putpixel((x + 2, y + 2), (0xE4, 0x1C, 0x36, 255))
    return image


def png(image):
    out = io.BytesIO()
    image.save(out, "PNG", optimize=True)
    return out.getvalue()


def side():
    """The left of the installer's last page, at twice its size"""
    svg = drawing(True).replace("</svg>", "").split("\n", 2)[2]
    svg = f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 164 314"><rect width="164" height="314" fill="{BLACK}"/><g transform="translate(12 82) scale(.57)">{svg}</g></svg>'
    data = subprocess.run(["rsvg-convert", "-w", "328", "-h", "628"], input=svg.encode(), capture_output=True, check=True).stdout
    return Image.open(io.BytesIO(data)).convert("RGB").quantize(64, dither=Image.Dither.NONE)


def main():
    files = {size: png(picture(size)) for size in SIZES}
    (HERE / "herz.svg").write_text(drawing(True))
    (HERE / "herz.png").write_bytes(files[256])
    side().save(HERE / "side.bmp")
    at, head, body = 6 + 16 * len(SIZES), struct.pack("<HHH", 0, 1, len(SIZES)), b""
    for size, data in files.items():
        head += struct.pack("<BBBBHHII", size % 256, size % 256, 0, 0, 1, 32, len(data), at + len(body))
        body += data
    (HERE / "herz.ico").write_bytes(head + body)
    out = ["/* Made by icon.py: the window's icon as PNG files */"]
    for size in WINDOW:
        rows = [",".join(map(str, files[size][i:i + 40])) for i in range(0, len(files[size]), 40)]
        out += [f"static const unsigned char icon_{size}[] = {{", ",\n".join(rows), "};"]
    out.append("static const struct { const unsigned char *data; int size; } icons[] = {%s};" % ", ".join(f"{{icon_{s}, sizeof(icon_{s})}}" for s in WINDOW))
    (HERE / "icon.inc").write_text("\n".join(out) + "\n")


if __name__ == "__main__":
    main()
