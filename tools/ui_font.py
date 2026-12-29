#!/usr/bin/env python3
"""Write native/desktop/ui_font.inc: the outlines of the letters that the bar and the settings use.

ui.c draws them at any size. Needs fontTools and the Noto fonts (see native/desktop/hd/README.md for a virtual
environment). Run it again after using a new Japanese letter in overlay.c, settings.c or options.c."""
import argparse
from pathlib import Path
import re

from fontTools.misc.transform import Transform
from fontTools.pens.cu2quPen import Cu2QuPen
from fontTools.pens.recordingPen import DecomposingRecordingPen
from fontTools.pens.transformPen import TransformPen
from fontTools.ttLib import TTFont

ROOT = Path(__file__).resolve().parents[1]
SIGN = "倍速"       # in fast.c, as heavy and narrow as the words on the game's clock
SOURCES = ["overlay.c", "settings.c", "options.c"]
LATIN = [*range(0x20, 0x7F), *range(0xA1, 0x100)]
END = 32767         # before each contour


def outline(font, glyphs, name, narrow):
    """Contours of x, y points in 1/1000 of the font's size, y down. x * 2 + 1 marks the control point of a curve."""
    scale = 1000 / font["head"].unitsPerEm
    pen = DecomposingRecordingPen(glyphs)
    glyphs[name].draw(Cu2QuPen(TransformPen(pen, Transform(scale * narrow, 0, 0, -scale, 0, 0)), 1, all_quadratic=True))
    out, last = [], None

    def point(p, curve=0):
        out.extend((round(p[0]) * 2 + curve, round(p[1])))
    for op, points in pen.value:
        if op == "moveTo":
            out.append(END)
            point(points[0])
        elif op == "lineTo":
            point(points[0])
        elif op == "qCurveTo":
            points = list(points)
            if points[-1] is None:      # a contour of control points only
                points.pop()
                start = tuple((a + b) / 2 for a, b in zip(points[-1], points[0]))
                out.append(END)
                point(start)
                points.append(start)
            for i, p in enumerate(points[:-1]):
                point(p, 1)
                point(points[-1] if i == len(points) - 2 else tuple((a + b) / 2 for a, b in zip(p, points[i + 1])))
        elif op not in ("closePath", "endPath"):
            raise SystemExit(f"{name}: {op}")
    return out


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--noto", type=Path, required=True, help="folder with NotoSerif-Bold.ttf and NotoSerif-BoldItalic.ttf")
    parser.add_argument("--cjk", type=Path, required=True, help="folder with NotoSerifCJK-Bold.ttc and so on")
    args = parser.parse_args()
    texts = "".join("".join(re.findall(r'"((?:[^"\\\n]|\\.)*)"', (ROOT / "native/desktop" / s).read_text(encoding="utf-8"))) for s in SOURCES)
    wide = sorted({ord(c) for c in texts if ord(c) > 0xFF})
    mono = ROOT / "tools/translation/fonts/IBMPlexMono-Bold.ttf"
    fonts = {
        "SERIF": [(args.noto / "NotoSerif-Bold.ttf", LATIN), (args.cjk / "NotoSerifCJK-Bold.ttc", wide)],
        "ITALIC": [(args.noto / "NotoSerif-BoldItalic.ttf", LATIN)],
        "MONO": [(mono, LATIN), (args.cjk / "NotoSansCJK-Bold.ttc", wide)],
        "SIGN": [(args.cjk / "NotoSerifCJK-Black.ttc", sorted(map(ord, SIGN)))],
    }
    points, tables = [], []
    for name, parts in fonts.items():
        rows, narrow = [], 0.86 if name == "SIGN" else 1
        for path, codes in parts:
            font = TTFont(path, fontNumber=0)       # the first of a collection is the Japanese one
            cmap, glyphs = font.getBestCmap(), font.getGlyphSet()
            for code in codes:
                if code not in cmap:
                    raise SystemExit(f"{path.name} has no U+{code:04X}")
                shape = outline(font, glyphs, cmap[code], narrow)
                advance = round(font["hmtx"][cmap[code]][0] * narrow * 1000 / font["head"].unitsPerEm)
                rows.append(f"{{{code},{advance},{len(points)},{len(shape)}}},")
                points += shape
        tables.append((name, rows))
    lines = ["/* Made by tools/ui_font.py from Noto Serif, Noto Sans CJK, Noto Serif CJK and IBM Plex Mono (SIL Open Font License,",
             " * tools/translation/fonts). */"]

    def rows_of(items, width=150):
        row = ""
        for item in items:
            if len(row) + len(item) > width:
                lines.append(row)
                row = ""
            row += item
        lines.append(row)
    for name, rows in tables:
        lines.append(f"static const Outline {name.lower()}_letters[] = {{")
        rows_of(rows)
        lines.append("};")
    lines.append("static const short outline_points[] = {")
    rows_of([f"{p}," for p in points])
    lines.append("};")
    out = ROOT / "native/desktop/ui_font.inc"
    out.write_text("\n".join(lines) + "\n", encoding="utf-8")
    print(f"{out.relative_to(ROOT)}: {len(wide)} Japanese letters, {out.stat().st_size // 1024} KB")


if __name__ == "__main__":
    main()
