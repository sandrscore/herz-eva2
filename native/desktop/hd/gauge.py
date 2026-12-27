"""A.T. display. Keep the individual bars, inactive segments and empty cells distinct."""

import json
from pathlib import Path
from xml.etree import ElementTree as ET

from lettering import lettering

NAMES = [
    "碇 シンジ",
    "惣流アスカ ラングレー",
    "綾波 レイ",
    "葛城 ミサト",
    "碇 ゲンドウ",
    "冬月 コウゾウ",
    "赤木 リツコ",
    "伊吹 マヤ",
    "日向 マコト",
    "青葉 シゲル",
    "加持 リョウジ",
    "洞木 ヒカリ",
    "鈴原 トウジ",
    "相田 ケンスケ",
    "渚 カヲル",
    "ペンペン",
]
ORDINALS = ["参", "四", "伍", "六", "七", "八", "九", "拾", "拾壱", "拾弐", "拾参", "拾四", "拾伍", "拾六", "拾七"]


def labels(member, lang):
    if lang == "en":
        path = Path(__file__).resolve().parents[3] / "mods/translation-en/textures/ui.json"
        for sheet in json.loads(path.read_text())["textures"]:
            if "GAME/SCREEN.HAR:" + member in sheet["members"]:
                return [p["text"].splitlines() for p in sheet["patches"]]
        raise ValueError(f"translation missing for {member}")
    if member == "atbar_ft.zpt":
        return [n.split() for n in NAMES]
    return [["第" + n, "使徒"] for n in ORDINALS]


def nameplate(group, tile, lines, lang, ink, gold):
    ET.SubElement(group, "rect", width="41", height="33", rx="3.1", fill=gold)
    # Find the text block on each line independently. Only use ink coordinates
    # for placement, never for glyph outlines.
    region = tile.getchannel("R").point(lambda v: 255 if v < 155 else 0)
    region.paste(0, mask=tile.getchannel("A").point(lambda a: 255 if a < 255 else 0))
    # English translation patches stop before x=40. The original Japanese
    # lettering can still leave a few specks in that column. J descenders
    # extend into row 16 of the English tile.
    split = 17 if lang == "en" else 16
    spans = [(0, 33)] if len(lines) == 1 else [(0, split), (split, 33)]
    for line, (top, end) in zip(lines, spans, strict=True):
        box = region.crop((0, top, 40, end)).getbbox()
        if not box:
            raise ValueError(f"empty source line for {line}")
        left, upper, right, lower = box
        if line == "使徒":
            # The tail of 弐 above reaches into this line.
            left, _, right, _ = region.crop((0, top + 4, 40, end)).getbbox()
        if lang == "base" and len(lines) > 1:
            # Some kana overhang the split between lines by a single pixel.
            upper = max(upper, 1)
            lower = min(lower, 16)
        rect = (left, top + upper, right - left, lower - upper)
        lettering(group, line, rect, ink, "Noto Serif CJK JP" if lang == "base" else "DejaVu Sans Condensed")


# Segment ends are bevels, separated even where three segments meet.
SEGMENTS = {
    "a": "M2.1 1 H9.6 L7.7 3.6 H4 Z",
    "b": "M10.5 1.5 V11.9 L8.6 10.15 V4 Z",
    "c": "M10.5 13.1 V23.5 L8.6 21 V14.85 Z",
    "d": "M2.1 24 H9.6 L7.7 21.4 H4 Z",
    "e": "M1.2 13.1 L3.1 14.85 V21 L1.2 23.5 Z",
    "f": "M1.2 1.5 L3.1 4 V10.15 L1.2 11.9 Z",
    "g": "M1.85 12.5 L3.45 11.15 H8.25 L9.85 12.5 L8.25 13.85 H3.45 Z",
}
DIGITS = ["abcdef", "bc", "abged", "abgcd", "fgbc", "afgcd", "afgecd", "abc", "abcdefg", "abfgcd"]
SIGNS = [
    "M4 8.25 H5.9 V13 H4 Z M4 16 H5.9 V20.8 H4 Z M1.3 13.2 H4.5 V15.8 H.4 Z M5.4 13.2 H9.5 L8.6 15.8 H5.4 Z",
    "M2.6 13.1 H8 L6.6 15.9 H1.2 Z",
    "M4.5 19 H6.6 V24 H4.5 Z",
]


def readout(group, index):
    if index < 10:
        # Native ink centres vary slightly within the digit cells.
        offset = [0, -3.4, -0.45, 0, -0.8, -0.4, 0.1, -1.25, 0.55, -1.1][index]
        group.set("transform", group.get("transform") + f" translate({offset} 0)")
        data = " ".join(SEGMENTS[k] for k in DIGITS[index])
    else:
        data = SIGNS[index - 10]
    ET.SubElement(group, "path", d=data, fill="#ffffff")


def terror(group, ink, gold, alpha):
    ET.SubElement(group, "rect", width="41", height="33", rx="3.1", fill=gold)
    ET.SubElement(
        group,
        "rect",
        x="42",
        y="1",
        width="176",
        height="31",
        rx="3.4",
        fill="#000000",
        **{"fill-opacity": str(alpha / 255), "stroke-width": "2", "stroke": gold},
    )
    # The initials occupy almost half the label. Set the remaining capitals
    # separately so the shared baseline and the two different widths survive.
    for text, box in [
        ("A", (2, 2, 13.55, 13)),
        ("BSOLUTE", (16, 7, 24.5, 8)),
        ("T", (2.6, 18, 12, 13)),
        ("ERROR", (13.4, 23, 25.6, 8)),
    ]:
        lettering(group, text, box, ink, "DejaVu Sans Condensed", tracking=-32)


def sheet(image, row):
    front = row["member"] == "atbar_ft.zpt"
    size = (256, 256) if front else (250, 120)
    names = labels(row["member"], row["lang"])
    first = 18 if front else 1
    if (
        image.size != size
        or len(row["cells"]) != (35 if front else 16)
        or len(names) != (16 if front else 15)
    ):
        raise ValueError("unexpected A.T. sheet")
    svg = ET.Element(
        "svg",
        xmlns="http://www.w3.org/2000/svg",
        viewBox=f"0 0 {size[0]} {size[1]}",
        width=str(size[0] * 4),
        height=str(size[1] * 4),
    )
    gold = "#" + bytes(image.getpixel((20, 100 if front else 0))[:3]).hex()
    # In the labels the only solid fills are the gold background and brown ink.
    labels_region = image.crop((0, 100, 242, 214)) if front else image
    ink = (
        "#"
        + bytes(
            max((n, c) for n, c in labels_region.getcolors(65536) if c[3] == 255 and c[0] < 100)[1][:3]
        ).hex()
    )
    for _, _, i, x, y, w, h in row["cells"][1:]:
        group = ET.SubElement(svg, "g", id=f"cell{i}", transform=f"translate({x} {y})")
        if first <= i < first + len(names):
            nameplate(group, image.crop((x, y, x + w, y + h)), names[i - first], row["lang"], ink, gold)
        elif i in (14, 15, 34):
            for offset in range(1, 128, 4):
                color = "#" + bytes(image.getpixel((x + offset, y))[:3]).hex()
                ET.SubElement(group, "rect", x=str(offset), width="2", height="25", fill=color)
        elif i == 16:
            terror(group, ink, gold, image.getpixel((x + 90, y + 10))[3])
        elif i == 17:
            if image.crop((x, y, x + w, y + h)).getbbox():
                raise ValueError("unexpected contents in blank cell")
        else:
            readout(group, i - 1)
    return svg
