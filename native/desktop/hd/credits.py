"""Set the credits in fonts at 4x, with the disc's glow around the letters.

The disc has the credits as 17 sheets of small words, white with a blue glow. The names are in a heavy
serif and the headings in a sans serif. Traced from the disc they looked enlarged, so the owner asked for
real fonts. Every letter stands where the disc has it (hud_letters.fit), at one size and weight, and the
glow is blurred again from the new letters.
"""

import argparse
import os
from collections import namedtuple
from concurrent.futures import ProcessPoolExecutor, as_completed
from io import BytesIO
from pathlib import Path

os.environ.setdefault("OPENBLAS_NUM_THREADS", "1")  # render runs a process per core instead.

import numpy as np
import outlines
from cards import draw, save, sheet
from copies import original
from fitting import bounds, coverage, moved
from hud_letters import cached, em
from hud_picture import ring
from pack import load_catalog
from PIL import Image
from scipy.ndimage import gaussian_filter

SCALE = 4
WHITE = 255.0
SERIF, SANS = ("Noto Serif CJK JP", "Black"), ("Noto Sans CJK JP", "Medium")
LIGHT = ("Noto Serif CJK JP", "SemiBold")  # Latin letters, but for the bold English title

# The height of a letter's square and the line it stands on in a cell, for the names and the headings
SIZES = (21.8, 31.15), (21.2, 29.75)
RAISED = {"=スペシャルサンクス": 1.35}  # how much higher the disc has one heading

# How far the disc's letters reach beyond the fonts' on every side, in PS2 pixels
NAMES, HEADINGS, LATINS, SLASHES = 0.2, 0.09, 0.2, 0.6

# The words of each sheet, in the order of its cells after the first, which is the whole sheet.
# "=" starts a heading, which is in the sans serif.
WORDS = {
    1: "新世紀 エヴァンゲリオン2|ガイナックス|庵野秀明|／ 清川元夢|碇シンジ|／ 緒方恵美|綾波レイ|／ 林原めぐみ|惣流・アスカ・ラングレー",
    2: "／ 宮村優子|碇ユイ|葛城ミサト|／ 三石琴乃|碇ゲンドウ|／ 立木文彦|冬月コウゾウ|加持リョウジ|／ 関智一|相田ケンスケ",
    3: "ケンスケパパ|／ 麦人|鈴原トウジ|／ 山寺宏一|洞木ヒカリ|／ 岩男潤子|伊吹マヤ|／ 長沢美樹|トウジの妹|／ 岩永哲哉|赤木リツコ|／ 石田彰",
    4: "青葉シゲル|／ 子安武人|日向マコト|／ 結城比呂|渚カヲル|／ 山口由里子|キール・ロレンツ|時田シロウ|／ 大塚芳忠|赤木ナオコ|／ 土井美加",
    5: "諜報部員|／ 長嶝高士|店員|／ 永野広一|オペレーター男|／ 川島得愛|オペレーター女|／ 高木礼子",
    6: "鵜之澤伸|塚越洋|佐々木哲哉|東海林隆|今西智明|渡辺浩孝|稲垣浩文|須江剛|岡本吉弘|芝村裕吏|アルファ・システム",
    7: "月野真琴|櫻井剛|吉良勝弥|岩田裕司|櫻井真実|長亨|長谷川浩|田川修|林原裕之|深澤正俊|宮﨑和久|加納章義",
    8: "永田竜也|古賀健一|P-fix|可徳和隆|高崎知良|大原知也|猿渡文子|上野恵|川元利華|東有紀|赤星衣美|山内幸典",
    9: "小山亜希子|嶋丈晴|さいとうりゅういち|末次誉亮|吉田猛|島村陽一|安田拓也|キャラテックス|ジーズデイズ",
    10: "田中英行|神保直史|佐川勝昭|遠山恵|スタジオD・O・A|AUDIO・タナカ|久保勝範|黒沢豪|八東洋子|澤田悦己",
    11: "西澤冬樹|中田理生|田中穣|星合真樹|株式会社バンダイ|=原作|=キャスト|=スタッフ|=制作進行|=チーフプロデューサー",
    12: "=企画|=プログラマー|=開発|=グラフィック|=仕様|=サウンド|=デバッグ|=シナリオ監修|=製作|=タイトルデザイン",
    13: "=録音スタッフ|=録音|=音響監督|=総監修|=キャスティング協力|=録音スタジオ|=営業|=音響制作|=広報|松本健",
    14: "エンターテインメント・ソフトウェア・パブリッシング|© GAINAX/ Project Eva . ・ テレビ東京|=エグゼクティブプロデューサー|"
    "=制作プロデューサー・総指揮|© BANDAI 2003|Neon Genesis EVANGELIONS",
    16: "=スペシャルサンクス|後藤能孝|大野聡",
    17: "© 1997 GAINAX/ EVA製作委員会",
}

# The glow of the disc: how far it is blurred in PS2 pixels, its alpha for the blurred letters, and its red,
# green and blue where it ends and where it is strongest.
BLUR = 4.2
GLOW = [(0, 0), (0.0048, 1), (0.0087, 4), (0.0152, 10), (0.0259, 21), (0.0421, 36), (0.0648, 54), (0.0947, 77)]
GLOW += [(0.1327, 104), (0.1805, 136), (0.2557, 175), (0.454, 223), (1, 255)]
RULE = 9, 11, 238, 2  # the line under a heading
RULE_GLOW = 1.2
BLUE = (21, 0), (65, 46), (253, 254)

# Columns between the parts of the lines that have wider gaps elsewhere, or parts of another pitch
SPACES = {"新世紀 エヴァンゲリオン2": (71,), "© GAINAX/ Project Eva . ・ テレビ東京": (33, 148, 236, 290, 300, 317)}

Sheet = namedtuple("Sheet", "key number cells")


def catalog(folder):
    """The 17 sheets by their pictures."""
    found = {}
    for row in load_catalog(folder):
        if row["archive"] == "GAME/STAFF.HAR" and row.get("rgba"):
            cells = tuple(tuple(cell[3:7]) for cell in row["cells"])
            found[row["rgba"]] = Sheet(row["rgba"], int(Path(row["member"]).stem[5:]), cells)
    return found


def targets(folder):
    return {s.key: folder / "credits" / f"staff{s.number:02}-{s.key[:8]}.png" for s in catalog(folder).values()}


def finished(folder):
    return [(key, path) for key, path in targets(folder).items() if path.exists()]


def ink_of(disc):
    """How much of each pixel the white letters cover. Red is almost 0 in the glow."""
    data = np.asarray(disc).astype(float)
    return (((data[..., 0] - 21) / (WHITE - 21)).clip(0, 1) * data[..., 3] / 255).round(3)


def latin(char):
    return char.isascii() or char == "©"


def style(char, text):
    """The font of a letter in a line, and what it is made heavier by."""
    if text[0] == "=":
        return SANS, HEADINGS
    if char == "／":
        return SERIF, SLASHES
    light = latin(char) and not text.startswith("Neon") or char == "・" and text[0] == "©"
    return (LIGHT, LATINS) if light else (SERIF, NAMES)


def split(ink, text):
    """The first and last columns of the parts of a line between its spaces, which are its widest gaps."""
    count = len(text.split()) - 1
    full = np.flatnonzero(ink.max(0) > 0.3)
    if text in SPACES:
        parts = np.split(full, np.searchsorted(full, SPACES[text]))
        return [(part[0], part[-1]) for part in parts]
    gaps = np.diff(full)
    wide = np.sort(np.argsort(-gaps, kind="stable")[:count])
    return list(zip([full[0], *full[wide + 1]], [*full[wide], full[-1]], strict=True))


def laid(folder, disc, cell, text):
    """The letters of a word at the disc's places: (outline, extra weight) pairs."""
    x, y, w, h = cell
    ink = ink_of(disc)[y : y + h, x : x + w]
    words = text.removeprefix("=").split()
    letters = []
    for word, (left, right) in zip(words, split(ink, text), strict=True):
        only = np.zeros_like(ink)
        part = slice(max(left - 2, 0), right + 3)  # with its soft edges
        only[:, part] = ink[:, part]
        fonts = [style(char, text) for char in word]
        shapes = [em(char, *font) for char, (font, _) in zip(word, fonts, strict=True)]
        high, base = SIZES[text[0] == "="]
        size = high, base - RAISED.get(text, 0)
        if any(map(latin, word)):
            found = pitched(shapes, only, *size)
        else:
            found = evened(shapes, cached(folder, [moved(s, x=i) for i, s in enumerate(shapes)], only)[0], *size)
        letters += [(shape, heavy) for shape, (_, heavy) in zip(found, fonts, strict=True)]
    return letters


def evened(shapes, fitted, high, base):
    """The letters of a fitted Japanese word at one size and an even pitch, as the disc's typesetter had them.
    The fit finds both but for the noise of the disc's pixels."""
    boxes, found = (np.array([bounds(shape) for shape in some]) for some in (shapes, fitted))
    size = float(np.median((found[:, 2] - found[:, 0]) / (boxes[:, 2] - boxes[:, 0])))
    size = high if abs(size - high) < 1.6 or len(shapes) == 1 else size
    places = np.arange(len(shapes))
    starts = (found[:, 0] + found[:, 2] - size * (boxes[:, 0] + boxes[:, 2])) / 2
    if len(shapes) > 2:
        starts = np.polyval(np.polyfit(places, starts, 1), places)
    return [moved(shape, size, high, x, base) for shape, x in zip(shapes, starts, strict=True)]


def pitched(shapes, ink, high, base):
    """The letters of a word with Latin ones, which stand in the middle of equal squares and are squeezed into
    narrow ones. The pitch and the start are those whose columns of ink are most like the disc's."""
    disc = gaussian_filter(ink.sum(0), 0.6)
    full = np.flatnonzero(ink.max(0) > 0.3)
    left, right = full[0], full[-1] + 1
    boxes = np.array([bounds(shape) for shape in shapes])

    def put(pitch, start):
        wide = np.minimum(high, 0.98 * pitch / (boxes[:, 2] - boxes[:, 0]))
        x = start + (np.arange(len(shapes)) + 0.5) * pitch - wide * (boxes[:, 0] + boxes[:, 2]) / 2
        return wide, x

    # The columns of every letter in units of its square, once
    fine = [coverage(moved(shape, 64, 64, 0, 60), (80, 80)).sum(0) for shape in shapes]
    best = None
    for pitch in np.arange(9, 25, 0.05):
        for start in np.arange(left - pitch / 2, left + 1, 0.25):
            if not abs(start + pitch * len(shapes) - right) < pitch / 2:
                continue
            wide, x = put(pitch, start)
            columns = sum(
                np.interp((np.arange(ink.shape[1]) + 0.5 - at) / w * 64 - 0.5, np.arange(80), f, left=0, right=0)
                for at, w, f in zip(x, wide, fine, strict=True)
            )
            like = np.dot(columns, disc) / (np.linalg.norm(columns) * np.linalg.norm(disc))
            if best is None or like > best[0]:
                best = like, pitch, start
    wide, x = put(*best[1:])
    return [moved(shape, w, high, at, base) for shape, w, at in zip(shapes, wide, x, strict=True)]


def glow(ink, strength):
    """The blue around the letters from their coverage at the size of the art."""
    soft = gaussian_filter(ink, BLUR * SCALE, mode="constant") * strength
    alpha = np.interp(soft, *zip(*GLOW, strict=True))
    color = np.dstack([np.interp(alpha, (0, 225), ends) for ends in BLUE])
    return color, alpha / 255


def composed(ink, strength=1.0):
    color, under = glow(ink, strength)
    alpha = ink + under * (1 - ink)
    color = (WHITE * ink[..., None] + color * (under * (1 - ink))[..., None]) / np.maximum(alpha, 1e-6)[..., None]
    color = np.where(alpha[..., None] > 0, color, [BLUE[0][0], BLUE[1][0], BLUE[2][0]])
    return Image.fromarray(np.dstack([color, alpha * 255]).round().clip(0, 255).astype("uint8"), "RGBA")


def jobs(folder):
    for s in catalog(folder).values():
        for cell, text in zip(s.cells[1:], WORDS.get(s.number, "").split("|"), strict=False):
            if text:
                yield s, cell, text


def work(folder, s, cell, text):
    return laid(folder, original(folder, s.key), cell, text)


def render_sheet(folder, s, path):
    disc = original(folder, s.key)
    if s.number in WORDS:
        body = ""
        for cell, text in zip(s.cells[1:], WORDS[s.number].split("|"), strict=True):
            body += f'<g transform="translate({cell[0]} {cell[1]})">'
            for shape, heavy in laid(folder, disc, cell, text):
                data = "".join(outlines.path([ring(c) for c in part.contours]) for part in shape)
                body += f'<path stroke="#fff" stroke-width="{2 * heavy}" stroke-linejoin="round" d="{data}"/>'
            body += "</g>"
    else:
        body = f'<rect x="{RULE[0]}" y="{RULE[1]}" width="{RULE[2]}" height="{RULE[3]}"/>'
    art = draw(sheet(f'<rect width="100%" height="100%" fill="#000"/><g fill="#fff">{body}</g>', 2 * SCALE, disc.size))
    ink = np.asarray(art.convert("L").reduce(2)).astype(float) / 255
    data = BytesIO()
    composed(ink, 1.0 if s.number in WORDS else RULE_GLOW).save(data, "PNG")
    save(path, data.getvalue())


def render(folder, workers):
    (folder / "credits").mkdir(parents=True, exist_ok=True)
    files = targets(folder)
    with ProcessPoolExecutor(workers) as pool:
        words = [pool.submit(work, folder, *job) for job in sorted(jobs(folder), key=lambda job: -len(job[2]))]
        for i, done in enumerate(as_completed(words), 1):
            done.result()
            if i % 40 == 0 or i == len(words):
                print(f"{i}/{len(words)} words", flush=True)
        for done in [pool.submit(render_sheet, folder, s, files[key]) for key, s in catalog(folder).items()]:
            done.result()
    print(f"{len(files)} sheets drawn")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--folder", type=Path, default=Path("build/native/hd"))
    parser.add_argument("--workers", type=int, default=10)
    render(**vars(parser.parse_args()))
