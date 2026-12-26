"""Build an optional dictionary of glyphs for dynamic HGFT font sheets.

Each key is the exact packed bitmap hhfont.c copies into a texture cell.
Only use the native bitmap to identify the glyph and position the ink.
"""

import argparse
import json
import struct
import subprocess
import zlib
from pathlib import Path

import catalog
from eva2_font import Hft
from PIL import Image, ImageFont

# D_001D7DB0, used by func_00116068. Half-width kana are remapped before
# lookup, so they use the same glyph as their full-width counterparts.
RANGES = [
    (0x20, 0x80, 0),
    (0x8140, 0x84C0, 5),
    (0x8740, 0x87A0, 27),
    (0x8880, 0x9880, 30),
]
SCALE = 4


def codes(font):
    extras = struct.iter_unpack("<HH", font.data[10 : font.start])
    result = dict(extras)
    for lo, hi, base in RANGES:
        for code in range(lo, hi):
            if code > 255 and not (0x40 <= code % 256 <= 0xFC and code % 256 != 0x7F):
                continue
            d = code - lo
            result.setdefault(code, base * 32 + d - ((d + 0x40) // 256) * 64)
    for code, index in result.items():
        try:
            text = code.to_bytes(1 if code < 256 else 2, "big").decode("cp932")
        except UnicodeDecodeError:
            continue
        if text.isprintable() and not text.isspace() and code != 0x5C:
            yield index, text


def bitmap(font, index):
    start = font.start + index * font.size
    data = font.data[start : start + font.size]
    if len(data) != font.size:
        raise ValueError("invalid HGFT index")
    bits = font.width * font.height % 8
    if bits:
        data[-1] &= 256 - (1 << (8 - bits))
    return bytes(data)


def face(size, translated):
    if translated:
        path = catalog.HERE.parents[2] / "tools/translation/fonts/IBMPlexMono-Bold.ttf"
        # Draw the outline wide enough for the full cell, then reduce the
        # height. The game compresses this horizontally at display time.
        return ImageFont.truetype(path, (18 if size == 22 else 13) * SCALE * 2)
    family = "Noto Serif CJK JP" if size == 22 else "Noto Sans CJK JP"
    path, index = subprocess.check_output(
        ["fc-match", "-f", "%{file}\n%{index}", family + ":style=Bold"], text=True
    ).splitlines()
    font = ImageFont.truetype(path, (size - 1) * SCALE, index=int(index))
    if font.getname()[0] != family:
        raise ValueError(f"missing font {family}")
    return font


def coverage(font, char, size, source, translated):
    glyph = font.getmask(char, mode="L")
    ink = Image.frombytes("L", glyph.size, bytes(glyph))
    if not ink.getbbox():
        raise ValueError(f"missing ink for {char}")
    ink = ink.crop(ink.getbbox())
    # Translated ASCII is drawn at half width. Preserve the translation's
    # baseline and its common monospaced advance.
    limit = (size - 1) * SCALE
    if translated:
        baseline = (17 if size == 22 else 13) * SCALE
        y = baseline + round(font.getbbox(char, anchor="ls")[1] / 2)
        ink = ink.resize(
            (min(limit - 2, ink.width), round(ink.height / 2)), Image.Resampling.LANCZOS
        )
        x = (limit - ink.width) // 2
    else:
        # Rows are bit packed continuously in HGFT, including the 22px font.
        bits = Image.frombytes("1", (len(source) * 8, 1), source)
        native = Image.new("1", (size, size))
        for row in range(size):
            native.paste(bits.crop((row * size, 0, (row + 1) * size, 1)), (0, row))
        left, top, right, bottom = native.getbbox()
        if char.isascii() or "！" <= char <= "～":
            # The disc uses shorter capitals and numerals on the Gothic sheet.
            ink = ink.resize(
                ((right - left) * SCALE, (bottom - top) * SCALE),
                Image.Resampling.LANCZOS,
            )
        x = round((left + right) * SCALE / 2 - ink.width / 2)
        y = round((top + bottom) * SCALE / 2 - ink.height / 2)
    if ink.width > limit or ink.height > limit:
        ink.thumbnail((limit, limit), Image.Resampling.LANCZOS)
    x = max(0, min(x, limit - ink.width))
    y = max(0, min(y, limit - ink.height))
    result = Image.new("L", (size * SCALE, size * SCALE))
    result.paste(ink, (x, y))
    return result.point(lambda a: (a * 128 + 127) // 255).tobytes()


def same_form(a, b):
    # Only compare codes that already have byte-identical cells. The game
    # shares Latin outlines among several code ranges on the same sheet.
    def latin(c):
        return chr(ord(c) - 0xFEE0) if "！" <= c <= "～" else c

    a, b = latin(a), latin(b)
    return a == b or any(
        a in group and b in group
        for group in (
            "BΒВ",
            "CС",
            "EΕЕ",
            "HΗН",
            "IΙ",
            "KΚК",
            "MΜМ",
            "NΝ",
            "OΟО",
            "PΡР",
            "TΤТ",
            "XΧХ",
            "YΥ",
            "cс",
            "oо",
            "pр",
            "xх",
        )
    )


def collect(disc, english):
    records = {}
    ambiguous = set()
    for name in ["MINCHO.HFT", "GOTHIC.HFT"]:
        base = Hft((disc / "SYS" / name).read_bytes())
        if base.width != base.height or base.width not in (16, 22):
            raise ValueError(f"unexpected dimensions in {name}")
        variants = [(base, False)]
        if english:
            variants.append((Hft((english / "SYS" / name).read_bytes()), True))
        for font, translated in variants:
            renderer = face(font.width, translated)
            for index, char in codes(font):
                if translated and not char.isascii():
                    continue
                source = bitmap(font, index)
                if not any(source) or (translated and source == bitmap(base, index)):
                    continue
                key = font.width, source
                if key in records:
                    if not same_form(records[key][0], char):
                        ambiguous.add(key)
                    continue
                records[key] = (
                    char,
                    coverage(renderer, char, font.width, source, translated),
                )
    for key in ambiguous:
        del records[key]
    print(
        f"{len(records)} exact bitmap keys, {len(ambiguous)} ambiguous keys left native"
    )
    return records


def build(disc, english, folder):
    records = collect(disc, english)
    dest = folder / "glyphs.bin"
    data = bytearray()
    summary = {}
    for (size, bits), (char, alpha) in records.items():
        data += bytes([size]) + bits + alpha
        summary.setdefault(size, []).append(char)
    with dest.open("wb") as f:
        f.write(struct.pack("<III", len(records), len(data), zlib.crc32(data)))
        f.write(data)
    (folder / "glyphs.json").write_text(json.dumps(summary, ensure_ascii=False))


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--disc", type=Path, default=Path("disc"))
    p.add_argument("--english", type=Path)
    p.add_argument("--folder", type=Path, default=Path("build/native/hd"))
    build(**vars(p.parse_args()))
