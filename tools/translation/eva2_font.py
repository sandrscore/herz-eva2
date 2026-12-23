#!/usr/bin/env python3
"""New English letters for EVA2's text fonts (SYS/MINCHO.HFT, dialogue; SYS/GOTHIC.HFT, some windows).

HGFT font file ("HFT"):
    "HGFT", u8 0, u8 1, u8 cell width, u8 cell height, u16 n, n x {u16 Shift-JIS code, u16 glyph index}
    (extra kanji placed after the regular set), then the glyphs: 1 bit per pixel, rows packed with no padding
    (a 22x22 cell is 484 bits, stored in 61 bytes), most significant bit first. Glyph 0 is the space (0x20);
    single-byte codes 0x20-0xDF map to glyphs 0-191, then the double-byte set follows.

The game draws a single-byte character in half a cell: the cell is squeezed 2:1. The original Latin letters
are drawn narrow inside the full cell, so after the squeeze they are about 8 px wide with half-pixel strokes,
which shows as thin, grey, widely spaced letters. Here each letter is drawn at half width (11x22 or 8x16)
with a monospace font and every column is doubled, so the squeeze gives back solid, full-width letters.

The mod ships only these letters (fonts/*.json); the build patches them into the game's own font file.

  eva2_font.py build     draw the letters and write mods/translation-en/fonts/*.json
  eva2_font.py preview OUT.png "text"   a mock line, original vs new, as the game would draw it
"""

import argparse
import html
import json
import os
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parent.parent
from eva2_assets import read_png, write_png  # noqa: E402

DISC_ROOT = REPO / "disc"
MOD = REPO / "mods" / "translation-en"
FONT_ENV = {**os.environ, "FONTCONFIG_FILE": str(HERE / "fonts" / "fonts.conf")}
# The letters drawn: printable ASCII except 0x5C, which the game's fonts draw as ¥ and Japanese text may use.
CODES = [c for c in range(0x21, 0x7F) if c != 0x5C]
# Per font file: typeface, size and baseline for the half-width cell (baseline = the original letters').
TARGETS = {
    "SYS/MINCHO.HFT": {"out": "fonts/mincho-ascii.json", "font": "IBM Plex Mono", "weight": "bold",
                       "size": 18, "baseline": 17, "threshold": 110},
    "SYS/GOTHIC.HFT": {"out": "fonts/gothic-ascii.json", "font": "IBM Plex Mono", "weight": "bold",
                       "size": 13, "baseline": 13, "threshold": 110},
}


class Hft:
    def __init__(self, data):
        if data[:4] != b"HGFT":
            raise ValueError("not an HGFT font")
        self.data = bytearray(data)
        self.width, self.height = data[6], data[7]
        extra = int.from_bytes(data[8:10], "little")
        self.start = 10 + 4 * extra
        self.size = (self.width * self.height + 7) // 8

    def glyph(self, index):
        o = self.start + index * self.size
        w = self.width
        return [[self.data[o + (y * w + x) // 8] >> (7 - (y * w + x) % 8) & 1 for x in range(w)]
                for y in range(self.height)]

    def set_glyph(self, index, rows):
        if len(rows) != self.height or any(len(r) != self.width for r in rows):
            raise ValueError(f"glyph must be {self.width}x{self.height}")
        o = self.start + index * self.size
        bits = [v for r in rows for v in r]
        for i in range(self.size):
            byte = 0
            for k in range(8):
                n = i * 8 + k
                byte = byte << 1 | (bits[n] if n < len(bits) else 0)
            if (i + 1) * 8 > len(bits):        # keep any bits past the glyph in its last byte
                keep = (1 << ((i + 1) * 8 - len(bits))) - 1
                byte = (byte & ~keep) | (self.data[o + i] & keep)
            self.data[o + i] = byte

    def to_bytes(self):
        return bytes(self.data)


def draw(spec, cell_width, cell_height):
    """{code: rows of 0/1} at half width (cell_width // 2) for CODES."""
    half = cell_width // 2
    chars = [chr(c) for c in CODES]
    texts = "".join(
        f'<text x="{half * i + half / 2}" y="{spec["baseline"]}" text-anchor="middle" '
        f'font-family="{spec["font"]}" font-weight="{spec["weight"]}" font-size="{spec["size"]}" '
        f'fill="#fff">{html.escape(c)}</text>' for i, c in enumerate(chars))
    svg = (f'<svg xmlns="http://www.w3.org/2000/svg" width="{half * len(chars)}" height="{cell_height}">'
           f'<rect width="100%" height="100%" fill="#000"/>{texts}</svg>')
    with tempfile.TemporaryDirectory() as tmp:
        (Path(tmp) / "f.svg").write_text(svg)
        subprocess.run(["rsvg-convert", "-o", f"{tmp}/f.png", f"{tmp}/f.svg"], check=True,
                       stderr=subprocess.DEVNULL, env=FONT_ENV)
        width, _height, rows = read_png(f"{tmp}/f.png")
    px = b"".join(rows)
    return {code: [[1 if px[(y * width + half * i + x) * 4] >= spec["threshold"] else 0 for x in range(half)]
                   for y in range(cell_height)] for i, code in enumerate(CODES)}


def widen(rows):
    """Half-width rows to full-cell rows: every column doubled."""
    return [[v for v in r for _ in (0, 1)] for r in rows]


def build():
    manifest_path = MOD / "mod.json"
    manifest = json.loads(manifest_path.read_text())
    fonts = []
    for path, spec in TARGETS.items():
        hft = Hft((DISC_ROOT / path).read_bytes())
        letters = draw(spec, hft.width, hft.height)
        out = {"file": path, "cell": [hft.width, hft.height], "half": True,
               "source": f'{spec["font"]} {spec["weight"]} {spec["size"]}px, baseline {spec["baseline"]}',
               "glyphs": {f"0x{code:02X}": ["".join(str(v) for v in r) for r in rows]
                          for code, rows in letters.items()}}
        (MOD / spec["out"]).parent.mkdir(parents=True, exist_ok=True)
        (MOD / spec["out"]).write_text(json.dumps(out, indent=1) + "\n")
        fonts.append({"file": path, "glyphs": spec["out"]})
    manifest["fonts"] = fonts
    manifest_path.write_text(json.dumps(manifest, ensure_ascii=False, indent=2) + "\n")
    return fonts


def apply(data, glyph_file):
    """Font file bytes with the letters from a fonts/*.json file patched in."""
    spec = json.loads(Path(glyph_file).read_text()) if not isinstance(glyph_file, dict) else glyph_file
    hft = Hft(data)
    if [hft.width, hft.height] != spec["cell"]:
        raise ValueError(f"{spec['file']}: cell {hft.width}x{hft.height}, letters drawn for {spec['cell']}")
    for code, rows in spec["glyphs"].items():
        code = int(code, 16)
        if not 0x20 <= code < 0x80:
            raise ValueError(f"{spec['file']}: only single-byte ASCII letters can be replaced (got {code:#x})")
        bits = [[int(v) for v in r] for r in rows]
        hft.set_glyph(code - 0x20, widen(bits) if spec.get("half") else bits)
    return hft.to_bytes()


def preview(out, text, path="SYS/MINCHO.HFT", scale=3):
    """Mock line as the game draws it (cells squeezed 2:1): the original letters on top, the new below."""
    original = Hft((DISC_ROOT / path).read_bytes())
    spec = json.loads((MOD / TARGETS[path]["out"]).read_text())
    patched = Hft(apply(original.to_bytes(), spec))
    lines = []
    for font in (original, patched):
        cols = []
        for ch in text:
            g = font.glyph(ord(ch) - 0x20)
            cols += [[(g[y][2 * x] + g[y][2 * x + 1]) * 127 for y in range(font.height)] for x in range(font.width // 2)]
        lines.append(cols)
    W, H = max(len(c) for c in lines), original.height
    img = bytearray()
    for cols in lines:
        for y in range(H + 4):
            for _ in range(scale):
                for x in range(W):
                    v = cols[x][y - 2] if 2 <= y < H + 2 and x < len(cols) else 0
                    img += bytes((v, v, v, 255)) * scale
    write_png(out, W * scale, (H + 4) * 2 * scale, bytes(img))


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest="command", required=True)
    sub.add_parser("build")
    p = sub.add_parser("preview")
    p.add_argument("out")
    p.add_argument("text")
    args = parser.parse_args()
    if args.command == "build":
        for font in build():
            print(f"{font['file']}: {len(CODES)} letters -> {font['glyphs']}")
    else:
        preview(args.out, args.text)


if __name__ == "__main__":
    main()
