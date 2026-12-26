"""Menu, map, shop and status sheets.

These sheets share a sloping sash, plates with a lit upper edge, a heavy Mincho and
a heavy Latin serif. Words come from the tables here or from the translation. The disc
image gives each word's place, and the colors.
"""

import base64
import json
from pathlib import Path
from xml.etree import ElementTree as ET

import numpy as np
from lettering import lettering

MINCHO = "Noto Serif CJK JP", "Black"
LATIN = "Noto Serif", "Black"
GOTHIC = "Noto Sans CJK JP", "Medium"
SANS = "Noto Sans", "Black"
DIGITS = "Noto Sans", "Regular"
INITIALS = "Noto Sans CJK JP", "Bold"
PITCH = 560
SLANT = 0.2
STEEP = 0.4

SCENARIOS = [
    "使徒、襲来", "アスカ、来日", "レイ、心のむこうに", "最後のシ者", "女の戦い", "アナザー・ワールド",
    "エンジェルバスター", "トウジふたたび", "ＶＳ．ゼーレ", "シバムラティックバランス", "人類補完計画", "補完される心",
]
# Title and player of each scenario plate
PLATES = {
    "plate01": ("使徒、襲来", "PLAYER − SHINJI IKARI"),
    "plate02": ("アスカ、来日", "PLAYER − SORYU.ASUKA.LANGLEY"),
    "plate03": ("レイ、心のむこうに", "PLAYER − REI AYANAMI"),
    "plate04": ("女の戦い", "PLAYER − MISATO KATSURAGI"),
    "plate05": ("最後のシ者", "PLAYER − SHINJI IKARI"),
    "plate06": ("アナザー・ワールド", "PLAYER − SHINJI IKARI"),
    "plate07": ("トウジふたたび", "PLAYER − TOJI SUZUHARA"),
    "plate08": ("VS.ゼーレ", "PLAYER − RYOJI KAJI"),
    "plate09": ("エンジェルバスター", "PLAYER − KAWORU NAGISA"),
    "plate10": ("シバムラティックバランス", "PLAYER − SHINJI IKARI"),
    "plate11": ("人類補完計画", "PLAYER − GENDO IKARI"),
    "plate12": ("補完される心", "PLAYER − SHINJI IKARI"),
    "plate13": ("補完される心", "PLAYER − SORYU.ASUKA.LANGLEY"),
    "plate14": ("補完される心", "PLAYER − REI AYANAMI"),
    "plate15": ("補完される心", "PLAYER − MISATO KATSURAGI"),
    "plate16": ("補完される心", "PLAYER − GENDO IKARI"),
    "plate17": ("補完される心", "PLAYER − KOZO FUYUTSUKI"),
    "plate18": ("補完される心", "PLAYER − RITSUKO AKAGI"),
    "plate19": ("補完される心", "PLAYER − MAYA IBUKI"),
    "plate20": ("補完される心", "PLAYER − MAKOTO HYUGA"),
    "plate21": ("補完される心", "PLAYER − SHIGERU AOBA"),
    "plate22": ("補完される心", "PLAYER − RYOJI KAJI"),
    "plate23": ("補完される心", "PLAYER − HIKARI HORAKI"),
    "plate24": ("補完される心", "PLAYER − TOJI SUZUHARA"),
    "plate25": ("補完される心", "PLAYER − KENSUKE AIDA"),
    "plate26": ("補完される心", "PLAYER − KAWORU NAGISA"),
    "plate27": ("補完される心", "PLAYER − PEN²"),
}
TITLE = [
    ("シナリオ選択", "SCENARIO SELECTION"),
    ("データロード", "DATA LOAD"),
    ("オプション", "OPTION"),
    ("ゲームスタート", "GAME START"),
]
VALUES = ["ステレオ", "モノラル", "速い", "普通", "遅い", "ON", "OFF", "AUTO", "ボイス有", "ボイス無"]
SETTINGS = ["サウンド", "ゲーム進行速度", "振動機能", "キャラボイス", "戦闘デモ頻度", "オプション終了"]
NEEDS = ["空腹", "水分", "眠気", "ＷＣ", "風呂"]
SKILLS = ["情報", "事務", "白兵"]
TOKYO = ["第壱中学校", "ミサトのマンション", "地上の廃虚", "ネルフ施設", "レイのマンション", "データセーブ", "コンビニ", "自宅に戻る"]
NERV = [
    "第１発令所", "リツコの研究室", "ネルフ大浴場", "総司令公務室", "加持の個室", "セントラルドグマ", "ミサトの執務室",
    "自販機コーナー", "第３新東京市", "食堂", "カヲルの宿舎", "自室に戻る", "第７ケイジ",
]
# Heading, English line and the top of the lower band
SASHES = {
    "sash17": ("機密情報", "CONFIDENTIAL INFORMATION", 60),
    "sash18": ("アイテム", "ITEM", 60),
    "sash20": ("ロード", "DATA LOAD", 60),
    "sash21": ("オプション", "OPTION", 60),
    "sash22": ("セーブ", "DATA SAVE", 60),
    "sash23": ("コンビニ", "CONVENIENCE STORE", 60),
    "scena01": ("シナリオ選択", "SCENARIO SELECTION", 70),
    "state01": ("状況確認", "CONFIRMATION", 60),
}
MAPS = {"wmap_et0": ("第３新東京市", "TOKYO-3"), "nmap_et0": ("ネルフ施設", "NERV")}
# As printed on the disc, LOVERY included
PEOPLE = {
    "sash01": ("碇シンジ", "SHINJI IKARI", "3rd CHILDREN"),
    "sash02": ("惣流・アスカ・ラングレー", "SORYU ASUKA LANGLEY", "2nd CHILDREN"),
    "sash03": ("綾波レイ", "REI AYANAMI", "1st CHILDREN"),
    "sash04": ("葛城ミサト", "MISATO KATSURAGI", "TACTICIAN"),
    "sash05": ("碇ゲンドウ", "GENDO IKARI", "COMMANDER"),
    "sash06": ("冬月コウゾウ", "KOZO FUYUTSUKI", "SUB COMMANDER"),
    "sash07": ("赤木リツコ", "RITSUKO AKAGI", "TECHNICAL EXPERT"),
    "sash08": ("伊吹マヤ", "MAYA IBUKI", "OPERATOR"),
    "sash09": ("日向マコト", "MAKOTO HYUGA", "OPERATOR"),
    "sash10": ("青葉シゲル", "SHIGERU AOBA", "OPERATOR"),
    "sash11": ("加持リョウジ", "RYOJI KAJI", "SPY"),
    "sash12": ("洞木ヒカリ", "HIKARI HORAKI", "CHAIR WOMAN"),
    "sash13": ("鈴原トウジ", "TOJI SUZUHARA", "4th CHILDREN"),
    "sash14": ("相田ケンスケ", "KENSUKE AIDA", "MILITARY FAN"),
    "sash15": ("渚カヲル", "KAWORU NAGISA", "5th CHILDREN"),
    "sash16": ("ペンペン", "PEN²", "LOVERY PENGUIN"),
}
# What to draw from each archive. The other archives hold copies of the same sheets.
SHEETS = {
    "GAME/TITLE.HAR": {"title01", "sash20", "sash21", "scena01", "option", "save01", "save02", "tile01"},
    "GAME/SAVE.HAR": {"sash22"},
    "GAME/SCREEN.HAR": {"jusokudo"},
    "GAME/SHOP.HAR": {"sash23", "con00", "con01", "status01"},
    "GAME/STATE.HAR": {"state01", "state02"},
    "GAME/WORLDMAP.HAR": {"wmap_et0", "wmap_et1", "keepout"},
    "GAME/NERVMAP.HAR": {"nmap_et0", "nmap_et1", "keepout"},
    "FREE/STATUS.HAR": {"sash17", "sash18", "status01", "stinfo01", "stitem01", *PEOPLE},
}


def translations(member):
    """The translation's patches on a sheet."""
    path = Path(__file__).resolve().parents[3] / "mods/translation-en/textures/ui.json"
    for sheet in json.loads(path.read_text())["textures"]:
        if any(m.endswith(":" + member) for m in sheet["members"]):
            return sheet["patches"]
    raise ValueError(f"translation missing for {member}")


def ink(coverage, box, least=0.35):
    """Bounds of the ink inside a box, using the coverage of the outermost pixels as fractions."""
    x, y, w, h = box
    part = coverage[y : y + h, x : x + w]
    ends = []
    for line in (part.max(0), part.max(1)):
        on = np.flatnonzero(line >= least)
        if not on.size:
            raise ValueError(f"no lettering in {box}")
        ends.append((on[0] + 1 - min(line[on[0]], 1), on[-1] + min(line[on[-1]], 1)))
    (left, right), (top, bottom) = ends
    return x + left, y + top, right - left, bottom - top


def color(rgba):
    return "#" + bytes(int(v + 0.5) for v in rgba[:3]).hex()


def main_color(pixels, box):
    """The most common solid color, which is the lettering's in a box without a plate."""
    x, y, w, h = box
    part = pixels[y : y + h, x : x + w].reshape(-1, 4)
    colors, counts = np.unique(part[part[:, 3] == 255], axis=0, return_counts=True)
    return colors[counts.argmax()]


def gradient(svg, name, row, first=0, last=None, at=0):
    """Even stops through a row of disc pixels. The averages remove its 256-color bands."""
    last = len(row) if last is None else last
    fill = ET.SubElement(
        svg,
        "linearGradient",
        id=name,
        gradientUnits="userSpaceOnUse",
        x1=str(at + first),
        x2=str(at + last),
        y1="0",
        y2="0",
    )
    for i in range(17):
        x = first + (last - first) * i / 16
        low, high = max(first, round(x) - 8), min(last, round(x) + 8)
        # A window cut short by an end leans inwards. Carry the slope out to the end itself.
        fit = np.polyfit(np.arange(low, high) + 0.5 - x, row[low:high].astype(float), 1)[1].clip(0, 255)
        stop = ET.SubElement(fill, "stop", offset=str(i / 16), **{"stop-color": color(fit)})
        if fit[3] < 254.5:
            stop.set("stop-opacity", f"{fit[3] / 255:.4f}")
    return f"url(#{name})"


def canvas(w, h):
    return ET.Element(
        "svg",
        xmlns="http://www.w3.org/2000/svg",
        width=str(4 * w),
        height=str(4 * h),
        viewBox=f"0 0 {w} {h}",
    )


def patched(english, box):
    """The patch that replaces a word, if there is one. Patches can start just outside a cell."""
    x, y, w, h = box
    for patch in english:
        px, py, pw, ph = patch["rect"]
        if x <= px + pw / 2 < x + w and y <= py + ph / 2 < y + h:
            patch["used"] = True
            return patch
    return None


def patch_face(patch):
    style = "Bold Italic" if patch.get("style") == "italic" else "Bold"
    return patch.get("font", "Noto Serif"), style


def label(svg, pixels, coverage, box, text, face, english=(), slant=0):
    """One word on a clear background."""
    patch = patched(english, box)
    if patch:
        # Outside this area are leftover specks of the Japanese.
        box, text, face, slant = patch["rect"], patch["text"], patch_face(patch), 0
    pitch = PITCH if face == GOTHIC else 0
    return lettering(svg, text, ink(coverage, box), color(main_color(pixels, box)), *face, slant=slant, pitch=pitch)


# Each edge is given by its points, and by the side its band is on.
UPPER = [(-2, 35), (333.5, 35), (349.5, 19), (514, 19)]


def band(svg, pixels, name, points, end):
    """A gradient band with a rule along its sloping edge. Either can be translucent, so keep
    them apart then. Otherwise run the band under the rule, which leaves no seam."""
    left, right = (int(points[i][1]) - 1 for i in (0, 3))
    row = pixels[left].copy()
    turn = [int(points[1][0]), int(points[2][0])]
    row[turn[1] + 3 :] = pixels[right, turn[1] + 3 :]
    at = np.arange(turn[0] - 3, turn[1] + 3)
    for k in range(4):
        row[at, k] = np.interp(at, [at[0] - 1, at[-1] + 1], [row[at[0] - 1, k], row[at[-1] + 1, k]])
    # The band's own rows always start clear of the rule on both sides.
    inner = pixels[8] if end == 0 else pixels[end - 6]
    inside = -1 if end == 0 else 1
    edge = points
    if inner[:, 3].min() < 255:
        # The slope is 45 degrees, so its corners move sideways as well.
        lean = 0.414 if (points[1][1] > points[2][1]) == (inside > 0) else -0.414
        edge = [(x + (lean if 0 < i < 3 else 0), y + inside) for i, (x, y) in enumerate(points)]
    line = " ".join(f"L{x:g} {y:g}" for x, y in edge)[1:]
    fill = gradient(svg, name, inner)
    ET.SubElement(svg, "path", d=f"M{line} V{end} H-2 Z", fill=fill)
    line = " ".join(f"L{x:g} {y:g}" for x, y in points)[1:]
    ET.SubElement(svg, "path", d="M" + line, fill="none", stroke=gradient(svg, name + "-rule", row), **{"stroke-width": "2"})


def rising(y):
    return [(-2, y + 17), (182.5, y + 17), (198.5, y + 1), (514, y + 1)]


def sash_ink(pixels, box):
    """Lettering beside a sash, without the sash or the dark rim that some of it has."""
    bright = pixels[..., :3].sum(2) / main_color(pixels, box)[:3].sum()
    coverage = np.minimum(bright, 1) * pixels[..., 3] / 255
    y, x = np.indices(coverage.shape)
    coverage[(x + y < 371) & (y < 60)] = 0
    return coverage


def sash(svg, pixels, name):
    heading, latin, lower = SASHES[name]
    band(svg, pixels, "upper", UPPER, 0)
    box = 342, 21, 170, 39
    label(svg, pixels, sash_ink(pixels, box), box, heading, MINCHO, slant=SLANT)
    lines = [(lower, latin, LATIN)]
    if len(pixels) == 180:
        lines += [(100, "MEMORY CARD slot 1", GOTHIC), (140, "MEMORY CARD slot 2", GOTHIC)]
    for y, text, face in lines:
        band(svg, pixels, f"lower{y}", rising(y), y + 36)
        box = 0, y, 180, 16
        label(svg, pixels, sash_ink(pixels, box), box, text, face, slant=SLANT)


def person(svg, pixels, name):
    japanese, latin, role = PEOPLE[name]
    band(svg, pixels, "upper", UPPER, 0)
    band(svg, pixels, "lower", rising(80), 116)
    for box, text, face, slant in [
        ((330, 21, 182, 37), japanese, MINCHO, SLANT),
        ((338, 58, 174, 15), latin, GOTHIC, 0),
        ((0, 80, 72, 15), "STATUS", LATIN, 0.5),
        ((72, 80, 111, 15), role, GOTHIC, 0),
    ]:
        label(svg, pixels, sash_ink(pixels, box), box, text, face, slant=slant)


def map_sash(svg, pixels, name):
    japanese, latin = MAPS[name]
    band(svg, pixels, "upper", UPPER, 0)
    band(svg, pixels, "lower", [(-2, 102), (333.5, 102), (349.5, 118), (514, 118)], len(pixels))
    for box, text, face, slant in [
        ((328, 21, 184, 45), japanese, MINCHO, STEEP),
        ((400, 66, 112, 18), latin, SANS, 0),
    ]:
        label(svg, pixels, sash_ink(pixels, box), box, text, face, slant=slant)


def title(svg, pixels, alpha):
    label(svg, pixels, alpha, (0, 0, 174, 20), "PUSH ANY BUTTON", LATIN)
    for i, (text, latin) in enumerate(TITLE):
        y = 20 + 40 * i
        label(svg, pixels, alpha, (0, y, 150, 28), text, MINCHO)
        label(svg, pixels, alpha, (0, y + 28, 150, 12), latin, LATIN)


def plate(svg, pixels, box, text, english=(), words=None, mark=None, clean=None):
    """A named button, lit along its top and left edges. Clean is the start of a row
    of the face without lettering, shadows or specks, on this plate or an equal one."""
    x, y, w, h = box
    key = f"{x}-{y}"
    cx, cy = clean or (x, y + h - 1)
    empty = pixels[cy, cx : cx + w]
    lit = gradient(svg, "lit" + key, pixels[y, x : x + w], 4, w - 4, x)
    face = gradient(svg, "face" + key, empty, 6, w - 4, x)
    clip = ET.SubElement(svg, "clipPath", id="plate" + key)
    ET.SubElement(clip, "rect", x=str(x), y=str(y), width=str(w), height=str(h), rx="3")
    group = ET.SubElement(svg, "g", **{"clip-path": f"url(#plate{key})"})
    edge = f"M{x} {y} h{w} v{h} h{-w} Z"
    if empty[w // 2, 3] < 255:
        # A translucent face would show the lit color through it.
        edge = f"M{x} {y} h{w} v2 H{x + 4.4} a2.4 2.4 0 0 0 -2.4 2.4 V{y + h} H{x} Z"
    ET.SubElement(group, "path", d=edge, fill=lit)
    ET.SubElement(group, "rect", x=str(x + 2), y=str(y + 2), width=str(w + 2), height=str(h + 4), rx="2.4", fill=face)
    # Find the lettering by how far it is from its plate's color towards the brightest one.
    part = pixels[y : y + h, x : x + w, :3].sum(2).astype(float)
    ground = empty[:, :3].sum(1).astype(float)
    ground[:4], ground[-4:] = ground[4], ground[-5]
    words = words or (x + 3, y + 3, w - 8, h - 3)
    inside = pixels[words[1] : words[1] + words[3], words[0] : words[0] + words[2]].reshape(-1, 4)
    fill = inside[inside[:, :3].sum(1).argmax()]
    coverage = np.zeros(pixels.shape[:2])
    coverage[y : y + h, x : x + w] = ((part - ground) / (fill[:3].sum() - ground)).clip(0, 1)
    patch = patched(english, box)
    shade = color(inside[inside[:, :3].sum(1).argmin()])
    shadow = ET.SubElement(svg, "g", filter="url(#soft)", opacity="0.85")
    if patch:
        stroke = patch["stroke"], patch["stroke_width"]
        place = ink(coverage, patch["rect"], 0.5)
        lettering(svg, patch["text"], place, patch["color"], *patch_face(patch), outlined=stroke)
    else:
        place = ink(coverage, words, 0.4)
        lettering(shadow, text, (place[0] + 1.1, place[1] + 1, *place[2:]), shade, *MINCHO)
        lettering(svg, text, place, color(fill), *MINCHO)
    if mark:
        columns = [i for i in range(x + 4, x + w - 4) if not words[0] <= i < words[0] + words[2]]
        whole = pixels[y + 4 : y + h - 3, columns].reshape(-1, 4)
        shade = color(whole[whole[:, :3].sum(1).argmin()])
        ET.SubElement(shadow, "path", d=mark, fill=shade, transform="translate(1.4 1.4)")
        ET.SubElement(svg, "path", d=mark, fill=color(whole[whole[:, :3].sum(1).argmax()]))


# The part of a scenario plate that holds the face, inside the plate's lit rim.
FACE = 285, 2, 413, 48


def ground(pixels):
    """The color of a scenario plate along its length, from the clear row under the face.
    Some hair reaches that row, so the part behind the face is filled in."""
    row = pixels[48, :, :3].astype(float)
    x = np.arange(len(row))
    clear = (x < FACE[0]) | (x >= FACE[2])
    return np.stack([np.interp(x, x[clear], row[clear, k]) for k in range(3)], 1)


def scenario_plate(svg, pixels, name, english, face):
    """A gold strip with a lit rim and clear corners. The face is a finished picture from copies.py."""
    h, w = pixels.shape[:2]
    row = np.concatenate([ground(pixels), np.full((w, 1), 255.0)], 1)
    clip = ET.SubElement(svg, "clipPath", id="strip")
    ET.SubElement(clip, "rect", width=str(w), height=str(h), rx="6")
    group = ET.SubElement(svg, "g", **{"clip-path": "url(#strip)"})
    ET.SubElement(group, "rect", width=str(w), height=str(h), fill=gradient(svg, "rim", pixels[0], 6, w - 6))
    ET.SubElement(group, "rect", x="2", y="2", width=str(w), height=str(h), rx="4", fill=gradient(svg, "strip-fill", row, 6, w - 6))
    data = base64.b64encode(Path(face).read_bytes()).decode()
    x0, y0, x1, y1 = FACE
    ET.SubElement(
        group,
        "image",
        x=str(x0),
        y=str(y0),
        width=str(x1 - x0),
        height=str(y1 - y0),
        href="data:image/png;base64," + data,
    )
    heading, player = PLATES[name]
    fill = pixels[33:47, 15:FACE[0]].reshape(-1, 4)
    fill = fill[fill.sum(1).argmax()]
    behind = row[:, :3].sum(1)
    coverage = ((pixels[..., :3].sum(2) - behind) / (fill[:3].sum() - behind)).clip(0, 1)
    coverage[:3] = 0
    patch = patched(english, (0, 0, w, 33))
    if patch:
        stroke = patch["stroke"], patch["stroke_width"]
        lettering(svg, patch["text"], ink(coverage, patch["rect"], 0.5), patch["color"], *patch_face(patch), outlined=stroke)
    else:
        lettering(svg, heading, ink(coverage, (10, 3, 270, 30)), color(fill), *MINCHO)
    # The font's raised 2 stands above the capitals, the disc's does not. It is fitted by itself.
    name, raised, _ = player.partition("²")
    end = 97 if raised else 280
    lettering(svg, name, ink(coverage, (10, 33, end - 10, 14)), color(fill), *INITIALS, pitch=PITCH)
    if raised:
        lettering(svg, raised, ink(coverage, (end, 33, 10, 14)), color(fill), *INITIALS)


def soften(svg):
    soft = ET.SubElement(svg, "filter", id="soft", x="-10%", y="-30%", width="120%", height="160%")
    ET.SubElement(soft, "feGaussianBlur", stdDeviation="0.55")


def option(svg, pixels, alpha, english):
    soften(svg)
    label(svg, pixels, alpha, (0, 0, 180, 40), "オプション", MINCHO, slant=SLANT)
    label(svg, pixels, alpha, (0, 40, 70, 16), "OPTION", LATIN, slant=SLANT)
    cells = [(0, 60, 68), (70, 60, 68), (0, 80, 36), (40, 80, 36), (80, 80, 36)]
    cells += [(0, 100, 30), (30, 100, 38), (70, 100, 52), (0, 120, 68), (70, 120, 68)]
    for (x, y, w), text in zip(cells, VALUES, strict=True):
        label(svg, pixels, alpha, (x, y, w, 20), text, LATIN if text.isascii() else MINCHO, english)
    for i, name in enumerate(SETTINGS):
        plate(svg, pixels, (0, 140 + 30 * i, 150, 25), name, english, clean=(0, 163))


def files(svg, pixels, alpha):
    label(svg, pixels, alpha, (30, 0, 150, 40), "セーブ", MINCHO, slant=SLANT)
    label(svg, pixels, alpha, (0, 40, 120, 16), "DATA SAVE", LATIN, slant=SLANT)
    places = [(x, y) for y in (60, 80, 100) for x in (0, 70, 140)] + [(70, 120), (140, 120), (140, 140)]
    for i, (x, y) in enumerate(places):
        label(svg, pixels, alpha, (x, y, 60, 18), f"FILE {i + 1:02}", GOTHIC, slant=SLANT)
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


def scenarios(svg, pixels, alpha, english):
    for i, text in enumerate(SCENARIOS):
        label(svg, pixels, alpha, (0, 40 * i, 330, 40), text, MINCHO, english)


def frame(svg, x, y, w, h, stroke, fill="none", opacity=1):
    ET.SubElement(
        svg,
        "rect",
        x=str(x + 1),
        y=str(y + 1),
        width=str(w - 2),
        height=str(h - 2),
        rx="2.4",
        fill=fill,
        stroke=stroke,
        **{"fill-opacity": str(opacity), "stroke-width": "2"},
    )


def needs(svg, pixels, english):
    gold, glass = pixels[0, 20], pixels[3, 20]
    lit = (pixels[..., 0] / float(gold[0])) * (pixels[..., 3] / 255)
    for i, text in enumerate(NEEDS):
        y = 32 * i
        frame(svg, 0, y, 42, 32, color(gold), color(glass), glass[3] / 255)
        patch = patched(english, (0, y, 42, 32))
        face = patch_face(patch) if patch else MINCHO
        box = ink(lit, (3, y + 3, 36, 26))
        lettering(svg, patch["text"] if patch else text, box, color(gold), *face)


def rule(svg, pixels, name, points, top, bottom):
    """A bent line that changes color along its length."""
    ends = [int(x) for x, _ in points]
    row = np.zeros((ends[3], 4))
    left, right = (top, bottom) if points[0][1] < points[2][1] else (bottom, top)
    row[:] = pixels[right, : ends[3]]
    row[: ends[1]] = pixels[left, : ends[1]]
    for k in range(4):
        at = np.arange(ends[1] - 1, ends[2] + 2)
        row[at, k] = np.interp(at, [at[0] - 1, at[-1] + 1], [row[at[0] - 1, k], row[at[-1] + 1, k]])
    line = " ".join(f"L{x:g} {y:g}" for x, y in points)[1:]
    ET.SubElement(svg, "path", d="M" + line, fill="none", stroke=gradient(svg, name, row), **{"stroke-width": "2"})


def store(svg, pixels, alpha, english):
    soften(svg)
    label(svg, pixels, alpha, (0, 0, 140, 30), "コンビニ", MINCHO, slant=SLANT)
    label(svg, pixels, alpha, (0, 30, 168, 20), "CONVENIENCE STORE", LATIN, slant=SLANT)
    for x, w, text in [(0, 74, "買い物カゴ"), (80, 46, "商品棚"), (130, 46, "所持金"), (180, 60, "購入金額")]:
        label(svg, pixels, alpha, (x, 50, w, 18), text, MINCHO, english, slant=0.3)
    plate(svg, pixels, (0, 70, 100, 25), "買い物カゴ", english, (4, 74, 77, 19), "M84 77 L95.4 83 L84 89 Z")
    plate(svg, pixels, (110, 70, 80, 25), "商品棚", english, (134, 74, 50, 19), "M128 77 V89 L116.9 83 Z")
    rule(svg, pixels, "first", [(0, 101), (78.3, 101), (87.5, 119), (270, 119)], 100, 118)
    rule(svg, pixels, "second", [(0, 131), (90.3, 131), (99.5, 149), (189, 149)], 130, 148)


def store_buttons(svg, pixels, english):
    soften(svg)
    for box, text in [
        ((0, 0, 80, 35), "買い物カゴ"),
        ((0, 40, 80, 35), "商品棚"),
        ((110, 0, 55, 25), "商品棚"),
        ((110, 40, 55, 25), "買い物カゴ"),
    ]:
        plate(svg, pixels, box, text, english)
    for y, mark in [(0, "M94 2.8 L102.2 7.5 L94 12.2 Z"), (20, "M100 22.8 V32.2 L91.8 27.5 Z")]:
        ET.SubElement(svg, "rect", x="90", y=str(y), width="14", height="15", rx="1.2", fill=color(pixels[y + 1, 97]))
        ET.SubElement(svg, "path", d=mark, fill=color(pixels[y + 7, 97]))


def status(svg, pixels, alpha, english):
    for i, text in enumerate(NEEDS + SKILLS):
        frame(svg, 40 * i, 0, 38, 26, color(pixels[0, 40 * i + 19]))
        label(svg, pixels, alpha, (40 * i + 3, 3, 32, 20), text, MINCHO, english)
    for text, box in [
        ("A", (3, 35.2, 9.9, 12.8)),
        ("BSOLUTE", (13.1, 39.1, 45.6, 8.9)),
        ("T", (60, 35.2, 10, 12.8)),
        ("ERROR", (66, 39.1, 33.7, 8.9)),
    ]:
        lettering(svg, text, box, color(main_color(pixels, (0, 30, 100, 19))), *INITIALS, slant=0.3)
    for x, w, text, slant in [(110, 48, "所持金", STEEP), (160, 70, "技能レベル", STEEP), (240, 32, "体調", STEEP), (280, 15, "円", 0)]:
        label(svg, pixels, alpha, (x, 32, w, 16), text, MINCHO, english, slant=slant)
    for i in range(10):
        label(svg, pixels, alpha, (20 * i, 50, 12, 20), str(i), DIGITS)
    rule(svg, pixels, "line", [(0, 89), (13.3, 89), (22.7, 71), (333, 71)], 70, 88)


def secrets(svg, pixels, alpha, english):
    soften(svg)
    label(svg, pixels, alpha, (0, 0, 166, 37), "機密情報", MINCHO, english, slant=SLANT)
    label(svg, pixels, alpha, (0, 40, 72, 18), "情報一覧", MINCHO, english, slant=STEEP)
    label(svg, pixels, alpha, (0, 60, 42, 18), "内容", MINCHO, english, slant=STEEP)
    label(svg, pixels, alpha, (0, 80, 170, 18), "CONFIDENTIAL INFORMATION", LATIN, slant=SLANT)
    for i, text in enumerate(["広報公開情報", "一般情報", "非公開情報", "最深度情報"]):
        plate(svg, pixels, (0, 100 + 30 * i, 140, 25), text, english)


def items(svg, pixels, alpha, english):
    soften(svg)
    label(svg, pixels, alpha, (0, 0, 160, 38), "アイテム", MINCHO, english, slant=SLANT)
    label(svg, pixels, alpha, (0, 40, 156, 18), "所持しているアイテム", MINCHO, english, slant=STEEP)
    label(svg, pixels, alpha, (0, 60, 96, 18), "アイテム説明", MINCHO, english, slant=STEEP)
    label(svg, pixels, alpha, (0, 80, 50, 18), "ITEM", LATIN, slant=SLANT)
    for i, text in enumerate(["使う", "捨てる"]):
        plate(svg, pixels, (0, 100 + 30 * i, 90, 25), text, english)


def places(svg, pixels, names, link, arrow, empty, english):
    """Destinations. One leads to the other map and has an arrow."""
    soften(svg)
    # The translation's patches spoil the last row, and the Japanese shadows the one above.
    empty += 23 if english else 24
    for i, text in enumerate(names):
        x, y = 140 * (i % 3), 30 * (i // 3)
        words = mark = None
        if i == link:
            words = x + 3, y + 3, arrow - 3, 22
            mark = f"M{x + arrow + 13.5} {y + 3} l8.3 9 h-5.8 v10.2 h-16 v-5.1 h11 v-5.1 h-5.5 Z"
        plate(svg, pixels, (x, y, 140, 25), text, english, words, mark, (0, empty))


# Traced, since no font has these proportions. K, E, E, P, O, U and T.
KEEP_OUT = [
    "M11.5 25.9 H21.5 V56.6 L31.8 27 H46.7 L30.5 71.2 L46.5 135.5 H33.9 L23.6 89 L21.5 94 V135.5 H11.5 Z",
    "M50.5 25.9 H78.6 V53.2 H60.3 V64.4 H74.4 V91.3 H60.3 V108.5 H78.6 V135.5 H50.5 Z",
    "M86.9 25.9 H115 V53.2 H96.5 V64.4 H110.6 V91.3 H96.5 V108.5 H115 V135.5 H86.9 Z",
    "M121.6 25.9 H136 C146 25.9 150.3 43 150.3 60.5 C150.3 78 146 94.6 137 94.6 H131.5 V135.5 H121.6 Z "
    "M131.5 50.6 V68.7 H136 C139 68.7 140.2 65 140.2 59.5 C140.2 54 139 50.6 136 50.6 Z",
    "M189.75 23 a18.1 57.75 0 0 1 0 115.5 a18.1 57.75 0 0 1 0 -115.5 Z "
    "M189.75 47.3 a7.7 33.45 0 0 0 0 66.9 a7.7 33.45 0 0 0 0 -66.9 Z",
    "M210.6 25.9 H220.8 V94 a5.65 18.2 0 0 0 11.3 0 V25.9 H242.3 V92 a15.85 46.5 0 0 1 -31.7 0 Z",
    "M245.7 25.9 H278 V53.8 H266.5 V135.5 H256.2 V53.8 H245.7 Z",
]


def keep_out(svg, pixels):
    """A translucent sign, slightly darker around its edge."""
    ground, edge, paint = pixels[24, 144], pixels[7, 144], main_color(pixels, (8, 22, 272, 117))
    clip = ET.SubElement(svg, "clipPath", id="sign")
    board = {"x": "7", "y": "7", "width": "274", "height": "222"}
    ET.SubElement(clip, "rect", rx="1.6", **board)
    soft = ET.SubElement(svg, "filter", id="soft")
    ET.SubElement(soft, "feGaussianBlur", stdDeviation="2.5")
    group = ET.SubElement(svg, "g", **{"clip-path": "url(#sign)"})
    ET.SubElement(group, "rect", fill=color(ground), **board, **{"fill-opacity": f"{ground[3] / 255:.4f}"})
    more = 1 - (255 - edge[3]) / (255 - ground[3])
    style = {"stroke-width": "12", "stroke-opacity": f"{more:.4f}", "filter": "url(#soft)"}
    ET.SubElement(group, "rect", fill="none", stroke=color(edge), **board, **style)
    for y in (11, 217):
        d = " ".join(f"M{x + 0.3} {y + 8.6} l8.6 -8.6 h17.8 l-8.6 8.6 Z" for x in range(-15, 290, 25))
        ET.SubElement(group, "path", d=d, fill=color(pixels[14, 25]))
    for d in KEEP_OUT:
        ET.SubElement(group, "path", d=d, fill=color(paint), **{"fill-rule": "evenodd"})
    coverage = (pixels[..., :3].sum(2) / paint[:3].sum()).clip(0, 1)
    x, y, w, h = ink(coverage, (8, 139, 272, 76))
    box = x + 0.4, y + 0.4, w - 0.8, h - 0.8
    lettering(group, "立ち入り禁止", box, color(paint), *MINCHO, outlined=(color(paint), 0.8))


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


def sheet(name, image, row, face=None):
    w, h = image.size
    pixels = np.asarray(image.convert("RGBA")).astype(int)
    alpha = pixels[..., 3] / 255
    svg = canvas(w, h)
    # Untranslated sheets in a translated archive equal the base ones, which come first.
    english = translations(row["member"]) if row["lang"] == "en" else []
    if name in SASHES:
        sash(svg, pixels, name)
    elif name in PEOPLE:
        person(svg, pixels, name)
    elif name in MAPS:
        map_sash(svg, pixels, name)
    elif name in PLATES:
        scenario_plate(svg, pixels, name, english, face)
    elif name == "title01":
        title(svg, pixels, alpha)
    elif name == "option":
        option(svg, pixels, alpha, english)
    elif name == "save01":
        files(svg, pixels, alpha)
    elif name == "save02":
        scenarios(svg, pixels, alpha, english)
    elif name == "jusokudo":
        needs(svg, pixels, english)
    elif name == "con00":
        store(svg, pixels, alpha, english)
    elif name == "con01":
        store_buttons(svg, pixels, english)
    elif name == "status01":
        status(svg, pixels, alpha, english)
    elif name == "stinfo01":
        secrets(svg, pixels, alpha, english)
    elif name == "stitem01":
        items(svg, pixels, alpha, english)
    elif name == "state02":
        label(svg, pixels, alpha, (0, 0, 38, 16), "EVA", LATIN, slant=SLANT)
        label(svg, pixels, alpha, (0, 18, 80, 16), "TOKYO-3", LATIN, slant=SLANT)
    elif name == "wmap_et1":
        places(svg, pixels, TOKYO, 3, 104, 60, english)
    elif name == "nmap_et1":
        places(svg, pixels, NERV, 8, 113, 90, english)
    elif name == "keepout":
        keep_out(svg, pixels)
    elif name == "tile01":
        honeycomb(svg, pixels)
    else:
        raise ValueError(name)
    unused = [p["text"] for p in english if not p.get("used")]
    if unused:
        raise ValueError(f"{name}: translation not placed: {unused}")
    return svg
