"""Title menu, options, save files and the free-roam need labels.

These sheets share a sloping sash, plates with a lit upper edge, a heavy Mincho and
a heavy Latin serif. Words come from the tables here or from the translation. The disc
image gives each word's place, and the colors.
"""

import json
from pathlib import Path
from xml.etree import ElementTree as ET

import numpy as np
from lettering import lettering

CREAM = "#fce37d"
MINCHO = "Noto Serif CJK JP", "Black"
LATIN = "Noto Serif", "Black"
TRANSLATED = "Noto Serif", "Bold"
GOTHIC = "Noto Sans CJK JP", "Medium"
PITCH = 560
SLANT = 0.2

SCENARIOS = [
    "使徒、襲来", "アスカ、来日", "レイ、心のむこうに", "最後のシ者", "女の戦い", "アナザー・ワールド",
    "エンジェルバスター", "トウジふたたび", "ＶＳ．ゼーレ", "シバムラティックバランス", "人類補完計画", "補完される心",
]
TITLE = [
    ("シナリオ選択", "SCENARIO SELECTION"),
    ("データロード", "DATA LOAD"),
    ("オプション", "OPTION"),
    ("ゲームスタート", "GAME START"),
]
VALUES = ["ステレオ", "モノラル", "速い", "普通", "遅い", "ON", "OFF", "AUTO", "ボイス有", "ボイス無"]
SETTINGS = ["サウンド", "ゲーム進行速度", "振動機能", "キャラボイス", "戦闘デモ頻度", "オプション終了"]
NEEDS = ["空腹", "水分", "眠気", "ＷＣ", "風呂"]
SASHES = {
    "sash20": ("ロード", "DATA LOAD", 60, True),
    "sash21": ("オプション", "OPTION", 60, False),
    "sash22": ("セーブ", "DATA SAVE", 60, True),
    "scena01": ("シナリオ選択", "SCENARIO SELECTION", 70, False),
}
# What to draw from each archive. The other archives hold copies of the same sheets.
SHEETS = {
    "GAME/TITLE.HAR": {"title01", "sash20", "sash21", "scena01", "option", "save01", "save02", "tile01"},
    "GAME/SAVE.HAR": {"sash22"},
    "GAME/SCREEN.HAR": {"jusokudo"},
}


def translations(member):
    """The translation's words on a sheet, by the corner of the area each one covers."""
    path = Path(__file__).resolve().parents[3] / "mods/translation-en/textures/ui.json"
    for sheet in json.loads(path.read_text())["textures"]:
        if any(m.endswith(":" + member) for m in sheet["members"]):
            return {tuple(p["rect"][:2]): p["text"] for p in sheet["patches"]}
    raise ValueError(f"translation missing for {member}")


def ink(coverage, box):
    """Bounds of the ink inside a box, using the coverage of the outermost pixels as fractions."""
    x, y, w, h = box
    part = coverage[y : y + h, x : x + w]
    ends = []
    for line in (part.max(0), part.max(1)):
        on = np.flatnonzero(line >= 0.35)
        if not on.size:
            raise ValueError(f"no lettering in {box}")
        ends.append((on[0] + 1 - min(line[on[0]], 1), on[-1] + min(line[on[-1]], 1)))
    (left, right), (top, bottom) = ends
    return x + left, y + top, right - left, bottom - top


def color(rgba):
    return "#" + bytes(int(v + 0.5) for v in rgba[:3]).hex()


def gradient(svg, name, row, first=0, last=None):
    """Even stops through a row of disc pixels. The averages remove its 256-color bands."""
    last = len(row) if last is None else last
    fill = ET.SubElement(
        svg, "linearGradient", id=name, gradientUnits="userSpaceOnUse", x1=str(first), x2=str(last), y1="0", y2="0"
    )
    for i in range(17):
        x = first + (last - first) * i / 16
        near = row[max(first, round(x) - 8) : min(last, round(x) + 8)]
        # A window cut short by an end leans inwards. Carry the slope out to the end itself.
        at = np.arange(max(first, round(x) - 8), min(last, round(x) + 8)) + 0.5
        fit = np.polyfit(at - x, near[:, :3].astype(float), 1)[1]
        ET.SubElement(fill, "stop", offset=str(i / 16), **{"stop-color": color(np.clip(fit, 0, 255))})
    return f"url(#{name})"


def canvas(w, h):
    return ET.Element(
        "svg",
        xmlns="http://www.w3.org/2000/svg",
        width=str(4 * w),
        height=str(4 * h),
        viewBox=f"0 0 {w} {h}",
    )


def words(svg, text, box, face, fill=CREAM, **options):
    return lettering(svg, text, box, fill, *face, **options)


def sash(svg, pixels, name):
    heading, latin, lower, slots = SASHES[name]
    text = pixels[..., 2] / 125 * (pixels[..., 3] / 255) * (pixels[..., 2] > 60)
    rule = color(pixels[18, 360])

    def band(path, fill, edge):
        ET.SubElement(svg, "path", d=path, fill=fill)
        ET.SubElement(svg, "path", d=edge, fill="none", stroke=rule, **{"stroke-width": "2"})

    fill = gradient(svg, "upper", pixels[8])
    edge = "M-2 35 H333.5 L349.5 19 H514"
    band(edge + " V0 H-2 Z", fill, edge)
    words(svg, heading, ink(text, (342, 21, 170, 39)), MINCHO, slant=SLANT)
    tops = [(lower, latin, LATIN)]
    if slots:
        tops += [(100, "MEMORY CARD slot 1", GOTHIC), (140, "MEMORY CARD slot 2", GOTHIC)]
    fill = gradient(svg, "lower", pixels[lower + 30])
    for y, label, face in tops:
        edge = f"M-2 {y + 17} H182.5 L198.5 {y + 1} H514"
        band(edge + f" V{y + 36} H-2 Z", fill, edge)
        words(svg, label, ink(text, (0, y, 178, 16)), face, slant=SLANT, pitch=PITCH if face == GOTHIC else 0)


def title(svg, alpha):
    words(svg, "PUSH ANY BUTTON", ink(alpha, (0, 0, 174, 20)), LATIN, "#ffffff")
    for i, (text, latin) in enumerate(TITLE):
        y = 20 + 40 * i
        words(svg, text, ink(alpha, (0, y, 150, 28)), MINCHO, "#ffffff")
        words(svg, latin, ink(alpha, (0, y + 28, 150, 12)), LATIN, "#ffffff")


def plate(svg, pixels, y):
    """A setting's name plate, lit along its top and left edges."""
    clip = ET.SubElement(svg, "clipPath", id=f"plate{y}")
    ET.SubElement(clip, "rect", y=str(y), width="150", height="25", rx="3")
    group = ET.SubElement(svg, "g", **{"clip-path": f"url(#plate{y})"})
    ET.SubElement(group, "rect", y=str(y), width="150", height="25", fill="url(#lit)")
    ET.SubElement(group, "rect", x="2", y=str(y + 2), width="152", height="27", rx="2.4", fill="url(#plate)")


def option(svg, pixels, alpha, english):
    top, face = pixels[140], pixels[163]
    gradient(svg, "lit", top, 4, 146)
    gradient(svg, "plate", face, 6, 148)
    soft = ET.SubElement(svg, "filter", id="soft", x="-10%", y="-30%", width="120%", height="160%")
    ET.SubElement(soft, "feGaussianBlur", stdDeviation="0.55")
    words(svg, "オプション", ink(alpha, (0, 0, 180, 40)), MINCHO, slant=SLANT)
    words(svg, "OPTION", ink(alpha, (0, 40, 70, 16)), LATIN, slant=SLANT)
    cells = [(0, 60, 68), (70, 60, 68), (0, 80, 36), (40, 80, 36), (80, 80, 36)]
    cells += [(0, 100, 30), (30, 100, 38), (70, 100, 52), (0, 120, 68), (70, 120, 68)]
    for (x, y, w), text in zip(cells, VALUES, strict=True):
        found = [t for (tx, ty), t in english.items() if x <= tx < x + w and y <= ty < y + 20]
        style = TRANSLATED if found else MINCHO if not text.isascii() else LATIN
        # The translation leaves specks of the Japanese at the edges of its areas.
        box = (x + 2, y + 1, w - 7, 15) if found else (x, y, w, 20)
        words(svg, found[0] if found else text, ink(alpha, box), style)
    text = (pixels[..., 2] / 125.0) * (pixels[..., 2] > 40)
    for i, name in enumerate(SETTINGS):
        y = 140 + 30 * i
        plate(svg, pixels, y)
        name = english.get((6, y + 2), name)
        box = ink(text, (3, y + 3, 142, 18 if english else 22))
        if english:
            words(svg, name, box, TRANSLATED, outlined=("#3d3300", 1.6))
        else:
            shadow = ET.SubElement(svg, "g", filter="url(#soft)", opacity="0.85")
            words(shadow, name, (box[0] + 1.1, box[1] + 1, *box[2:]), MINCHO, color(pixels[153, 20]))
            words(svg, name, box, MINCHO)


def files(svg, pixels, alpha):
    words(svg, "セーブ", ink(alpha, (30, 0, 150, 40)), MINCHO, slant=SLANT)
    words(svg, "DATA SAVE", ink(alpha, (0, 40, 120, 16)), LATIN, slant=SLANT)
    places = [(x, y) for y in (60, 80, 100) for x in (0, 70, 140)] + [(70, 120), (140, 120), (140, 140)]
    for i, (x, y) in enumerate(places):
        # The last three sit beside the warning sign and share its color.
        fill = color(pixels[y : y + 18, x : x + 60][alpha[y : y + 18, x : x + 60] == 1][0])
        words(svg, f"FILE {i + 1:02}", ink(alpha, (x, y, 60, 18)), GOTHIC, fill, slant=SLANT, pitch=PITCH)
    mask = ET.SubElement(svg, "mask", id="mark")
    ET.SubElement(mask, "rect", y="120", width="40", height="40", fill="#ffffff")
    ET.SubElement(mask, "path", d="M17.4 131.4 A2.4 2.4 0 0 1 22.2 131.4 L21 147 H18.8 Z")
    ET.SubElement(mask, "circle", cx="19.9", cy="151.4", r="3")
    sign = color(pixels[154, 10])
    ET.SubElement(
        svg,
        "path",
        d="M19.3 125.2 L35.4 154.4 H3.1 Z",
        fill=sign,
        stroke=sign,
        mask="url(#mark)",
        **{"stroke-width": "6", "stroke-linejoin": "round"},
    )


def scenarios(svg, alpha, english):
    for i, text in enumerate(SCENARIOS):
        y = 40 * i
        words(svg, english.get((0, y), text), ink(alpha, (0, y, 330, 40)), TRANSLATED if english else MINCHO, "#ffffff")


def needs(svg, pixels, english):
    gold, glass = pixels[0, 20], pixels[3, 20]
    lit = (pixels[..., 0] / float(gold[0])) * (pixels[..., 3] / 255)
    for i, text in enumerate(NEEDS):
        y = 32 * i
        ET.SubElement(
            svg,
            "rect",
            x="1",
            y=str(y + 1),
            width="40",
            height="30",
            rx="2.4",
            fill=color(glass),
            stroke=color(gold),
            **{"fill-opacity": str(glass[3] / 255), "stroke-width": "2"},
        )
        style = ("DejaVu Sans Condensed", "Bold") if english else MINCHO
        words(svg, english.get((3, y + 3), text), ink(lit, (3, y + 3, 36, 26)), style, color(gold))


def honeycomb(svg, pixels):
    """One 64px repeat of the backdrop. Draw the neighbors as well so the edges meet."""
    ET.SubElement(svg, "rect", width="64", height="64", fill=color(pixels[32, 20]), mask="url(#gaps)")
    mask = ET.SubElement(svg, "mask", id="gaps")
    ET.SubElement(mask, "rect", width="64", height="64", fill="#ffffff")
    lines = ET.SubElement(mask, "g", stroke="#000000", fill="none", **{"stroke-width": "1.15"})
    for x in (-64, 0, 64):
        for y in (-64, 0, 64):
            ET.SubElement(
                lines,
                "path",
                transform=f"translate({x} {y})",
                d="M1.2 32.4 L11.7 16.4 H33.2 L43.7 32.4 L33.2 48.4 H11.7 Z M43.7 32.4 H65.2 M33.2 16.4 L43.7 .4 H65.2 L75.7 16.4 M33.2 48.4 L43.7 64.4 M11.7 48.4 L1.2 64.4",
            )


def sheet(name, image, row):
    w, h = image.size
    pixels = np.asarray(image.convert("RGBA")).astype(int)
    alpha = pixels[..., 3] / 255
    svg = canvas(w, h)
    english = {}
    if row["lang"] == "en":
        english = translations(row["member"])
    if name in SASHES:
        sash(svg, pixels, name)
    elif name == "title01":
        title(svg, alpha)
    elif name == "option":
        option(svg, pixels, alpha, english)
    elif name == "save01":
        files(svg, pixels, alpha)
    elif name == "save02":
        scenarios(svg, alpha, english)
    elif name == "jusokudo":
        needs(svg, pixels, english)
    elif name == "tile01":
        honeycomb(svg, pixels)
    else:
        raise ValueError(name)
    return svg
