"""The menus before a battle: the choice of pilots, their states, the weapons and the orders.

battle_hud.py draws these like the display itself. The words of the translation are left out here.
"""

from hud_picture import NARROW, REGULAR, ROMAN, SCALE, box, inset
from scipy.ndimage import gaussian_filter

GOLD, PALE, YELLOW, WHITE = "#ecc726", "#fbf39f", "#fce892", "#ffffff"
ITALIC = "Roman-BoldItalic"
LEAN = 0.17  # The slant of the headings
CHILDREN = ["1st Children", "2nd Children", "3rd Children", "4th Children", "5th Children"]
# Signs: the color, that of the glow, and the channel that the glow does not have.
READY = "#99ffde", (0, 190, 197), 0
ALARM = "#fd9397", (252, 1, 74), 1
GLOW = ((0.9, 0.4), (2.2, 0.9))  # How far the light reaches, and how much of it


def neon(p, tube, signs):
    """Signs in the light of their own tubes. Each has a place and the words in it."""
    p.flush()
    color, glow, channel = tube
    for (x, y, w, h), words in signs:
        for off, width, r in ((0, 2, 3), (3, 1, 1.2)):
            p.line(inset(box(x, y, w, h), off + width / 2), color, width, loop=True, r=r)
        for text, face, place, *more in words:
            p.word(text, face, place, color, channel, heavy=0.3, **(more[0] if more else {}))
    light = p.taken()
    halo = sum(share * gaussian_filter(light, reach * SCALE) for reach, share in GLOW)
    p.paint(halo.clip(0, 1), glow)
    p.paint(light, tuple(int(color[i : i + 2], 16) for i in (1, 3, 5)))


def soryu(p, y, color, *spans):
    """Asuka's name with dots between its parts: where the parts start and how wide they are, and the dots."""
    for text, (x, w) in zip(("惣流", "アスカ", "ラングレー"), spans, strict=False):
        p.word(text, "mincho", (x, y, w, 19), color)
    for x in spans[-1]:
        p.add(f'<circle cx="{x}" cy="{y + 9}" r="1.5" fill="{color}"/>')


def pilot4(p):
    """The states of the pilots and the units."""
    p.line([(0, 19), (113.1, 19), (121.7, 1), (309, 1)], GOLD, 2)
    for x, w in ((0, 33), (40, 76), (120, 78), (200, 78)):
        p.frame(box(x, 30, w, 26), 2, GOLD, (0, 0, 0, 0), 2.6)
    p.word("A.T.", ROMAN, (5, 35, 25, 17), GOLD, upright=2)
    p.word("Pilot DATA", REGULAR, (2, 60, 82, 16), PALE)
    p.word("EVA DATA", REGULAR, (91, 60, 82, 16), PALE)
    old = p.archive.endswith("OPERAT.HAR")
    if not p.english:
        p.word("稼動状況" if old else "稼働状況", "mincho", (43, 34, 69, 19), GOLD)
        p.word("シンクロ率", "mincho", (123, 34, 73, 19), GOLD)
        p.word("A.T.", ROMAN, (203, 35, 19, 17), GOLD, upright=2)
        p.word("フィールド", "mincho", (222, 34, 54, 19), GOLD)
        p.word("碇シンジ", "mincho", (2, 80, 74, 19), PALE)
        if old:
            soryu(p, 80, PALE, (82, 34), (120, 48), (172, 82), (117.7, 170))
        else:
            p.word("惣流アスカラングレー", "mincho", (81, 80, 174, 19), PALE)
        p.word("綾波レイ", "mincho", (2, 99, 74, 18), PALE)
        p.word("鈴原トウジ", "mincho", (81, 99, 91, 18), PALE)
        p.word("渚カヲル", "mincho", (181, 99, 74, 18), PALE)
    ready = [] if p.english else [("出撃可能", "mincho", (9, 127, 100, 25))]
    neon(p, READY, [((3, 122, 112, 36), ready)])
    words = {
        (124, 121, 142, 36): [("EVA", ROMAN, (130, 129, 53, 20)), ("凍結中", "mincho", (185, 127, 76, 25))],
        (3, 162, 85, 36): [("入院中", "mincho", (8, 167, 76, 25))],
        (103, 162, 139, 36): [("EVA", ROMAN, (109, 169, 46, 20)), ("起動不可", "mincho", (155, 167, 81, 25))],
        (3, 202, 72, 36): [("死亡", "mincho", (14, 207, 53, 26))],
    }
    lost = (83, 202, 142, 36), [("EVA", ROMAN, (89, 209, 53, 21)), ("LOST", ROMAN, (145, 209, 77, 21))]
    neon(p, ALARM, [*((place, [] if p.english else signs) for place, signs in words.items()), lost])


def pilot8(p):
    p.line([(0, 43), (217.2, 43), (232.8, 1), (420, 1)], GOLD, 2)


def banner(p, whole, line, foot):
    """The top of a menu: a ground with a line along its lower edge, and another one with a line above."""
    ground = p.across(2, 10, 0, 512, 6)
    tone = p.across(60, 1, 0, 512, 6)
    p.shape(whole, ground)
    p.line(line, tone, 2)
    p.shape(box(0, 60, 512, 20), p.across(foot, 10, 0, 512, 6))
    p.shape(box(0, 60, 512, 2), tone)


def pilot5(p):
    whole = [(0, 0), (512, 0), (512, 19), (317.4, 19), (278.4, 54), (0, 54)]
    banner(p, whole, [(0, 54), (278.4, 54), (317.4, 19), (512, 19)], 66)
    if not p.english:
        p.word("出撃パイロット", "mincho", (318, 28, 188, 27), "#caf7fb", slant=LEAN, heavy=0.2)


def pilot2(p):
    whole = [(0, 0), (512, 0), (512, 54), (294, 54), (255.2, 19), (0, 19)]
    banner(p, whole, [(0, 19), (255.2, 19), (294, 54), (512, 54)], 66)
    p.word("パイロット選択", "mincho", (303, 21, 192, 28), "#d7fafe", "columns", slant=LEAN, heavy=0.2)


def pilot(p):
    """Plates of the pilots, and the two orders for them."""
    for y, h, cut in ((0, 60, 16), (60, 60, 16), (120, 30, 0), (180, 30, 0)):
        if cut:
            p.plate(0, y, 170, h, (100, y), cut=cut)
        else:
            p.shape(box(0, y, 170, h), p.across(y + 4, 12, 2, 170, 6))
            p.shape(box(0, y, 170, 2), (100, y))
            p.shape(box(0, y, 2, h), (100, y))
    for x, text, color in ((0, "出撃", "#b9fafe"), (70, "待機", "#fdc5be")):
        whole = [(x, 150), (x + 60.4, 150), (x + 70, 162.6), (x + 70, 180), (x + 11.4, 180), (x, 167.4)]
        dark, light = (x + 30, 150), (x + 40, 179)
        p.shape(whole, dark)
        p.shape([*whole[2:5], whole[5], (x + 2, 167), (x + 12.4, 178), (x + 68, 178), (x + 68, 163.4)], light)
        p.shape(inset(whole, 2), p.across(152, 2, x + 2, x + 58, 4))
        p.word(text, "mincho", (x + 13, 154, 46, 24), color, "columns", heavy=0.3)


def command(p):
    for y in (0, 30):
        ground = p.across(y + 3, 10, 14, 68, 4)
        p.shape([(11, y), (70, y), (70, y + 16.6), (59.8, y + 30), (0, y + 30), (0, y + 14)], ground)
        p.line([(70, y + 1), (11.4, y + 1), (1, y + 14.6), (1, y + 30)], (40, y), 2)
    for y, text in ((0, "移動"), (30, "装備"), (60, "情報")):
        p.word(text, "mincho", (83, y + 4, 46, 23), PALE, heavy=0.2)


def pilot3(p):
    """The pilots' names in two lines each."""
    words = [("碇", (0, 1, 25, 25)), ("シンジ", (0, 25, 75, 26)), ("惣流", (0, 60, 50, 26)), ("アスカ", (0, 86, 74, 26))]
    words += [("綾波", (0, 121, 50, 26)), ("レイ", (0, 147, 50, 26)), ("鈴原", (90, 1, 50, 27))]
    words += [("トウジ", (92, 28, 73, 27)), ("渚", (90, 60, 25, 27)), ("カヲル", (91, 87, 75, 26))]
    words += [("メンバー", (170, 1, 88, 25)), ("確定", (258, 1, 46, 26))]
    for text, place in words:
        p.word(text, "mincho", place, PALE, heavy=0.4)
    for i, text in enumerate(CHILDREN):
        p.word(text, REGULAR, (169, 30 + 20 * i, 72, 14), PALE, heavy=0.08)


def pilot6(p):
    """The pilots' names in one line, over a line."""
    names = ["綾波レイ", "", "碇シンジ", "鈴原トウジ", "渚カヲル"]
    children = None if p.english else p.fitted("Children", NARROW, (18, 7, 41, 12), PALE)
    for i, (text, name) in enumerate(zip(CHILDREN, names, strict=True)):
        y = 30 * i
        p.shape(box(0, y + 20, 153, 2), GOLD)
        if p.english:
            continue
        p.word(text[:3], NARROW, (0, y + 7, 18, 12), PALE, heavy=children[1] + 0.01)
        p.letters(children[0], PALE, 18, y + 7, children[1])
        if name:
            p.word(name, "mincho", (62, y, 84, 19), WHITE)
    if not p.english:
        soryu(p, 31, WHITE, (60, 27), (90, 21), (115, 40), (88.8, 113.4))


def pilot7(p):
    """The weapons."""
    if p.english:
        return
    p.word("EVA", ROMAN, (0, 0, 49, 22), WHITE, upright=2)
    p.word("量産機の剣", "mincho", (50, 0, 108, 23), WHITE)
    words = ["パレットライフル", "ライフル", "ポジトロンライフル", "ポジトロン", "シールド"]
    words += ["強化シールド", "マステマ", "デュアルソー"]
    for i, text in enumerate(words, 1):
        p.word(text, "mincho", (0, 30 * i, 108 if i == 4 else 200, 27), WHITE)
    p.add(f'<circle cx="115.5" cy="134.5" r="3.1" fill="{WHITE}"/>')
    p.word("S", ROMAN, (123, 123, 18, 21), WHITE, upright=2)


def info2(p):
    """The names of the units."""
    rows = [("00", "零号機", 0, 0, 85), ("01", "初号機", 0, 20, 85), ("02", "弐号機", 0, 40, 85)]
    rows += [("03", "参号機", 149, 0, 233), ("04", "四号機", 149, 20, 233), ("", "両機", 149, 40, 207)]
    for number, name, x, y, at in rows:
        p.word("EVA", ITALIC, (x, y + 1, 40, 17), PALE, upright=1.5)
        if number:
            p.word(number, ITALIC, (x + 46, y + 1, 23, 17), PALE, upright=1.5)
            p.shape([(x + 41.2, y + 10.6), (x + 45.6, y + 10.6), (x + 45.2, y + 12.8), (x + 40.8, y + 12.8)], PALE)
        if not p.english:
            p.word(name, "mincho", (at, y, 60, 19), PALE, slant=LEAN)


def info(p):
    """The columns of the lists of weapons and units."""
    words = [("攻撃リスト", 0, 0, 72), ("装備品情報", 0, 20, 72), ("装備武器", 90, 0, 60), ("装備品", 90, 20, 46)]
    words += [("攻撃性能", 150, 20, 60), ("状態", 90, 40, 32), ("移動速度", 89, 60, 62), ("装備", 90, 80, 32)]
    words += [("ステータス", 89, 100, 72)]
    for text, x, y, w in words:
        p.word(text, "mincho", (x, y, w, 16), YELLOW, slant=LEAN)
    words = [("射程", 0, 40, 30), ("射角", 0, 60, 30), ("攻撃方向", 0, 80, 56), ("攻撃力", 0, 100, 42)]
    words += [("弾数", 0, 120, 30), ("チャージ時間", 0, 140, 82), ("移動速度", 23, 160, 55), ("備考", 0, 180, 29)]
    words += [("耐久度", 90, 120, 36), ("ヘイフリック", 90, 140, 68), ("シンクロ率", 90, 160, 57), ("攻撃", 153, 160, 24)]
    words += [("フィールド", 118, 180, 55), ("防御", 180, 180, 23)]
    for text, x, y, w in words:
        p.word(text, "light gothic", (x, y, w, 16), YELLOW)
    p.word("EVA", NARROW, (0, 160, 23, 16), YELLOW)
    p.word("A.T.", NARROW, (91, 180, 25, 16), YELLOW)
    for text, x, y in (("(", 148, 160), (")", 176, 160), ("(", 174, 180), (")", 202, 180)):
        p.word(text, NARROW, (x, y, 6, 16), YELLOW)
    for y in (186, 192):
        p.shape(box(33, y, 2, 2), YELLOW)


MENUS = {
    "pilot": pilot,
    "pilot2": pilot2,
    "pilot3": pilot3,
    "pilot4": pilot4,
    "pilot5": pilot5,
    "pilot6": pilot6,
    "pilot7": pilot7,
    "pilot8": pilot8,
    "command": command,
    "info": info,
    "info2": info2,
}
