"""Draw the lettering and panels of the battles, credits and episode titles at 4x from the disc.

A panel is one or more flat inks (letters, frames, digits) over a soft ground: a gradient, a glow, or
nothing. The share of each pixel that an ink covers is traced like the letters of the text cards
(outlines.py). Words too small for that keep the disc's shapes, enlarged along their edges. The ground
under the inks is filled in from around them and enlarged along its own edges.

The translation drew its words with fonts, so those are drawn again by its own renderer, only larger.
"""

import argparse
import csv
import json
import sys
from collections import namedtuple
from concurrent.futures import ProcessPoolExecutor, as_completed
from io import BytesIO
from pathlib import Path

import numpy as np
import outlines
from cards import RIM, draw, fingerprint, save, sheet, trace_letter
from copies import original
from pack import load_catalog
from pair_contours import paths
from pair_study import coverage
from PIL import Image
from scipy.ndimage import (
    binary_dilation,
    binary_erosion,
    binary_fill_holes,
    distance_transform_edt,
    find_objects,
    gaussian_filter,
    label,
    maximum_filter,
    minimum_filter,
    percentile_filter,
    zoom,
)

REPO = Path(__file__).resolve().parents[3]
sys.path.append(str(REPO / "tools/translation"))
import eva2_ui  # noqa: E402

SCALE = 4
OVER = 2  # The vector picture is drawn this much larger and averaged, for smoother edges.
FAINT = 0.06  # Smaller shares of an ink are noise of the 256 colors.
STEP = 10  # Between the tones that the edges of a ground are traced at
SMALL = 26  # The height of the words that may be too small to trace
# The largest difference in a pixel that a small traced word may have, and one with a letter of many corners.
ROUGH, DENSE, CORNERS = 0.3, 0.15, 40
STEEP = 2.4  # How much harder than the disc's the edges of the words are that are not traced

GOLD = (249, 210, 47)
CREAM = (253, 241, 141)
PALE = (251, 243, 159)
WHITE = (255, 255, 255)
BLUE = (131, 209, 240)
ORANGE = (248, 191, 42)
SIGN = (252, 218, 21)

# The inks of a picture by archive and name. ONE is a single color of varying strength. RIMMED is white
# with a thin black rim, like the clear text cards. Pictures that are not here keep the disc's art.
ONE, RIMMED = "one", "rimmed"
INKS = {
    "BTL/BRIEF.HAR": {"yosou": [GOLD]},
    "BTL/BTL2D.HAR": {
        **dict.fromkeys("b_e00 b_e01 b_e02 b_e03 b_e04 b_e10l b_e11l b_e11r b_e12l b_e12r b_e13l b_e13r".split(), ONE),
        **dict.fromkeys("b_a01 b_a02 b_a03 b_a05 b_a06 b_a07 b_a08 b_a09 b_f00 num_pow".split(), ONE),
        **dict.fromkeys("yosou demo ic_na001 ic_ne001 ic_ne02 ic_ne03 ic_ne014 power0 power1 power2".split(), [GOLD]),
        **dict.fromkeys(("b_a10", "b_a11"), [BLUE]),
        **dict.fromkeys(("b_e", "b_a00", "bugyo1", "bugyo2", "bugyo3", "guide"), []),
        "b_f01": [(122, 172, 210)],
        "build": [CREAM],
        "vunit1": [(253, 250, 189), (253, 216, 67), (190, 255, 255), (60, 255, 240)],
        "vunit2": [(217, 226, 224), (150, 170, 170), (252, 218, 188), (253, 125, 60)],
        "ic": [(188, 255, 100), (252, 156, 173), (130, 230, 239)],
        "unit2": [(252, 246, 132)],
        "units": [],
        "status": [],
        "btl02": [GOLD],
    },
    "BTL/EYECAT.HAR": dict.fromkeys(("eye1", "eye2", "eye3"), ONE),
    "BTL/MISSIO.HAR": {
        "pilot4": [(153, 255, 222), (253, 147, 151), PALE, (235, 198, 37)],
        "pilot5": [(202, 247, 251)],
        "pilot6": [WHITE, PALE, (236, 199, 38)],
        **dict.fromkeys(("pilot7", "pilot8", "info2"), ONE),
    },
    "BTL/OPERAT.HAR": {
        "command": [PALE],
        "info": ONE,
        "pilot": [(200, 250, 250), (252, 200, 188), (70, 240, 230), (240, 205, 70)],
        "pilot2": [(215, 250, 254)],
        "pilot3": ONE,
        "pilot4": [(153, 255, 222), (253, 147, 151), PALE, (235, 198, 37)],
    },
    "BTL/RESULT.HAR": dict.fromkeys((f"rslt_f0{i}" for i in range(7)), ONE),
    "BTL/STUDY.HAR": {
        "study04": [(253, 221, 25)],
        "study09": [(252, 172, 59), (132, 228, 245)],
        **dict.fromkeys(("study03", "study11", "study12", "study14"), [WHITE, SIGN]),
        **dict.fromkeys(("study01", "study02", "study05", "study06", "study07", "study08", "study10", "study13"), []),
        "study15": [(253, 226, 40)],
    },
    "GAME/JA.HAR": {
        **dict.fromkeys(("b_f00", "b_f02", "b_ja", "ja01"), ONE),
        **dict.fromkeys(("ic_ne00", "ic_ne01", "ic_ne05", "ja02", "power0"), [GOLD]),
        **dict.fromkeys(("b_stat0", "b_stat1", "b_status"), []),
        "b_f01": [(122, 172, 210)],
        "unit": [],
    },
    "GAME/SCREEN.HAR": {"tutorial": ONE, **dict.fromkeys((f"icon_y0{i}" for i in range(5)), [ORANGE])},
    "GAME/STAFF.HAR": dict.fromkeys((f"staff{i:02}" for i in range(1, 18)), [WHITE]),
    "GAME/SUBTITLE.HAR": {
        **dict.fromkeys((f"st_{way}{i:02}" for way in "xy" for i in range(1, 21)), RIMMED),
        **dict.fromkeys((f"day{i:02}" for i in range(13)), ONE),
    },
    "GAME/TITLE.HAR": {"bandai": [WHITE], "ss_frame": []},
    "GAME/NERVMAP.HAR": {"frame": []},
    "GAME/OPTION.HAR": {"opframe": []},
    "GAME/SHOP.HAR": {"conframe": []},
    "FREE/STATUS.HAR": {"stframe": []},
}

# Where the inks are, for pictures with other things in almost their colors. The number is how many of the
# inks this is for. The English panels of the lessons have no white but the translation's words.
WITHIN = {
    "ic": (3, [(16, 3, 50, 17), (4, 33, 54, 17), (9, 61, 41, 17)]),
    "b_a10": (1, [(67, 6, 74, 26)]),
    "b_a11": (1, [(75, 6, 66, 26)]),
    "unit2": (1, [(0, 27, 120, 16)]),
    "pilot": (4, [(0, 0, 512, 147), (12, 154, 50, 22), (82, 154, 50, 22), (0, 180, 512, 200)]),
    "pilot2": (1, [(298, 18, 214, 32)]),
    "pilot5": (1, [(317, 22, 195, 30)]),
    "study09": (2, [(0, 0, 270, 60)]),
    "study14": (1, [(0, 0, 212, 99), (4, 109, 162, 55), (9, 189, 158, 54)]),
    **dict.fromkeys(("study03-en", "study11-en", "study12-en", "study14-en"), (1, [])),
}
# Large letters whose curves come out better along the disc's tones than as outlines.
CURVED = {"eye1", "eye2", "eye3"}
# Fine patterns that have no edges to follow.
PATTERNS = {"study09": (0, 60, 270, 140)}

# cells are the rectangles that the game cuts out. before is the picture that the English was put on, and
# patches are the English words.
Panel = namedtuple("Panel", "key name inks cells before patches", defaults=((), None, ()))


def catalog(folder):
    """Every picture that INKS names: {reference: Panel}. Archives share some of them."""
    found, japanese = {}, {}
    rows = [row for row in load_catalog(folder) if row.get("rgba")]
    for row in rows:
        if row["lang"] != "en":
            japanese[f"{row['archive']}:{row['member']}"] = row["rgba"]
    spec = json.loads((REPO / "mods/translation-en/textures/ui.json").read_text())
    patches = {member: sheet["patches"] for sheet in spec["textures"] for member in sheet["members"]}
    for row in rows:
        name = Path(row["member"]).stem
        inks = INKS.get(row["archive"], {}).get(name)
        if inks is None:
            continue
        cells = tuple(tuple(cell[3:7]) for cell in row.get("cells") or ())
        panel = Panel(row["rgba"], name, inks, cells)
        place = f"{row['archive']}:{row['member']}"
        if row["lang"] == "en" and place in patches:
            panel = Panel(row["rgba"], name + "-en", inks, cells, japanese[place], patches[place])
        found.setdefault(row["rgba"], panel)
    return found


def english(image, patches, scale=None):
    """The disc's picture with the Japanese painted out, and the English in it at a scale if given."""
    width, height = image.size
    before = image.convert("RGBA").tobytes()
    base = bytearray(before)
    for patch in patches:
        x, y, w, h = patch["rect"]
        edit = {"at": (x, y), "size": (w, h), "fill": patch.get("fill", "auto"), "poly": patch.get("poly")}
        eva2_ui.apply_patch(base, before, width, height, edit, words(patch, 1)[0] if scale else None)
    return Image.frombytes("RGBA", image.size, bytes(base))


def words(patch, scale):
    """The English of a patch on its rectangle as RGBA bytes, and the size of that."""
    x, y, w, h = patch["rect"]
    whole = Image.new("RGBA", (w * scale, h * scale))
    if patch.get("text"):
        tx, ty, tw, th = patch.get("text_rect") or patch["rect"]
        data = eva2_ui.render_text(patch, tw, th, scale)
        whole.paste(Image.frombytes("RGBA", (tw * scale, th * scale), data), ((tx - x) * scale, (ty - y) * scale))
    return whole.tobytes(), whole.size


def parted(folder, panel):
    """The layers of a panel without the translation's words."""
    limit = WITHIN.get(panel.name) or WITHIN.get(panel.name.removesuffix("-en"), (0, ()))
    if not panel.before:
        return layers(original(folder, panel.key), panel.inks, limit)
    before = original(folder, panel.before)
    if not {patch.get("fill") for patch in panel.patches} & {"cols", "rows"}:
        return layers(english(before, panel.patches), panel.inks, limit)
    # Those fills smear the ends of the Japanese over the panel, so take its letters off the ground here.
    ground, inks = layers(before, panel.inks, limit)
    inside = np.zeros(ground.shape[:2], bool)
    for x, y, w, h in (patch["rect"] for patch in panel.patches):
        inside[y : y + h, x : x + w] = True
    kept = []
    for ink, part, rim in inks:
        marks, count = label(part > 0, np.ones((3, 3)))
        numbers = np.arange(count + 1)
        within = np.bincount(marks.ravel(), (part * inside).ravel(), count + 1)
        total = np.bincount(marks.ravel(), part.ravel(), count + 1)
        kept.append((ink, np.where(np.isin(marks, numbers[within > 0.8 * total]), 0, part), rim))
    return ground, kept


def targets(folder):
    return {key: folder / "panels" / f"{p.name}-{key[:8]}.png" for key, p in catalog(folder).items()}


def finished(folder):
    return [(key, path) for key, path in targets(folder).items() if path.is_file()]


def premultiplied(image):
    data = np.asarray(image.convert("RGBA")).astype(float)
    data[..., :3] *= data[..., 3:] / 255
    return data


def share(data, ground, ink):
    """How much ink covers each pixel, and how far its color is from that mixture."""
    way = ink - ground
    part = (((data - ground) * way).sum(-1) / np.maximum((way**2).sum(-1), 1)).clip(0, 1)
    return part, np.linalg.norm(data - ground - part[..., None] * way, axis=-1)


def filled(data, known):
    """The known pixels carried into the others, evenly from all sides."""
    if known.all() or not known.any():
        return data if known.all() else np.zeros_like(data)
    nearest = distance_transform_edt(~known, return_indices=True)[1]
    result = data[tuple(nearest)]
    for _ in range(60):
        soft = gaussian_filter(result, (1, 1, 0), mode="nearest")
        result = np.where(known[..., None], data, soft)
    return result


def separated(data, inks, limit=(0, ())):
    """The share of every ink, each an array, and the ground without them. The limit is from WITHIN."""
    marked = np.zeros(data.shape[:2], bool)
    within = np.ones((len(inks), *marked.shape), bool)
    within[: limit[0]] = False
    for x, y, w, h in limit[1]:
        within[: limit[0], y : y + h, x : x + w] = True
    full = [np.array((*ink, 255), float) for ink in inks]
    for ink, here in zip(full, within, strict=True):
        marked |= (np.linalg.norm(data - ink, axis=-1) < 40) & here
    # Pixels beside a full one are partly ink, and so are thin strokes that never reach the full color.
    # Those stand out from most of the pixels around them.
    unsure = binary_dilation(marked, np.ones((3, 3)))
    for ink, here in zip(full, within, strict=True):
        far = np.linalg.norm(data - ink, axis=-1)
        unsure |= (far < percentile_filter(far, 65, 11, mode="nearest") - 25) & here
    ground = filled(data, ~unsure)
    for _ in range(3):
        for ink, here in zip(full, within, strict=True):
            part, off = share(data, ground, ink)
            marked |= here & (part > 0.12) & (off < 40) & (np.linalg.norm(ink - ground, axis=-1) > 60)
        ground = filled(data, ~marked)
    parts = np.array([share(data, ground, ink) for ink in full])
    parts[:, 1][~within] = 1000
    best = parts[:, 1].argmin(0)
    result = []
    for i in range(len(full)):
        part = np.where((best == i) & marked & (parts[i, 1] < 70), parts[i, 0], 0)
        result.append(np.where(part < FAINT, 0, part))
    return result, ground


def single(data):
    """The share of ink in every pixel by its alpha, and the ink's color there. That is the color of the
    nearest solid pixel, because some sheets have words in one color and digits in another."""
    alpha = data[..., 3]
    top = max(float(np.median(alpha[alpha >= 0.9 * alpha.max()])), 1)
    solid = alpha >= 0.9 * top
    if not solid.any():
        return np.zeros(4), np.zeros(alpha.shape)
    nearest = distance_transform_edt(~solid, return_indices=True)[1]
    return data[tuple(nearest)], (alpha / top).clip(0, 1)


def even(ground):
    """Take the bands and dither of the 256 colors out of gradients, but no edges."""
    total, weight = np.zeros_like(ground), np.zeros(ground.shape[:2])
    wide = np.pad(ground, ((4, 4), (4, 4), (0, 0)), mode="edge")
    h, w = weight.shape
    for y in range(-4, 5):
        for x in range(-4, 5):
            other = wide[4 + y : 4 + y + h, 4 + x : 4 + x + w]
            close = np.exp(-(((other - ground) ** 2).max(-1)) / (2 * 9**2) - (x * x + y * y) / (2 * 2.5**2))
            total += other * close[..., None]
            weight += close
    return total / weight[..., None]


def enlarged(ground):
    """The ground at SCALE. Edges are traced at many tones and kept sharp, the rest is even."""
    if not ground.any():
        return np.zeros((ground.shape[0] * SCALE, ground.shape[1] * SCALE, 4))
    ground = even(ground)
    spread = np.ptp(ground.reshape(-1, 4), axis=0)
    guide = (ground * spread).sum(-1) / max(spread.sum(), 1)
    h, w = guide.shape

    def up(a):
        return zoom(a, SCALE, order=3, grid_mode=True, mode="nearest")

    def avg(a):
        return gaussian_filter(a, 1.15, mode="nearest")

    mean = avg(guide)
    var = np.maximum(0, avg(guide**2) - mean**2)
    tone = np.zeros((h * SCALE, w * SCALE))
    for level in range(STEP // 2, 256, STEP):
        if guide.min() < level < guide.max():
            tone += STEP * (1 - coverage(paths(guide, level), (w, h), SCALE))
        elif guide.min() >= level:
            tone += STEP
    weight = up(np.clip((np.sqrt(var) - 4) / 12, 0, 1)).clip(0, 1)
    tone = weight * tone + (1 - weight) * up(guide)
    art = np.empty((*tone.shape, 4))
    for c in range(4):
        band = ground[..., c]
        rate = (avg(band * guide) - avg(band) * mean + 0.5) / (var + 0.5)
        art[..., c] = up(avg(rate)) * tone + up(avg(avg(band) - rate * mean))
    low, high = (up_box(f(ground, (3, 3, 1), mode="nearest")) for f in (minimum_filter, maximum_filter))
    return art.clip(low, high)


def up_box(a):
    return a.repeat(SCALE, 0).repeat(SCALE, 1)


def layers(image, inks, limit=(0, ())):
    """The ground, and the color, share and rim of every ink from the bottom up."""
    data = premultiplied(image)
    if inks == ONE:
        ink, part = single(data)
        return np.zeros_like(data), [(ink, np.where(part < FAINT / 2, 0, part), 0)]
    if not inks:
        return data, []
    if inks == RIMMED:
        return np.zeros_like(data), [(np.full(4, 255.0), data[..., 0] / 255, RIM)]
    parts, ground = separated(data, inks, limit)
    return ground, [(np.array((*ink, 255.0)), part, 0) for ink, part in zip(inks, parts, strict=True)]


def pieces(part):
    """Every bit of ink, where it lies and whether it is a hole. Letters cut out of a solid tab are
    traced on their own, or the tab's long outline decides how closely they are followed."""
    result = []
    # The largest first, because a word can lie in the hole of its frame.
    for cover, spot in sorted(outlines.pieces(part), key=lambda p: -p[0].size):
        solid = binary_fill_holes(cover > 0.5)
        if max(cover.shape) > 40 and solid.sum() > 1.1 * (cover > 0.5).sum():
            inner = np.where(binary_erosion(solid, np.ones((3, 3))), 1 - cover, 0)
            result.append((np.where(solid, np.maximum(cover, inner > 0), cover), spot, False))
            for hole, (x, y) in outlines.pieces(np.where(inner < FAINT, 0, inner)):
                result.append((hole, (x + spot[0], y + spot[1]), True))
        else:
            result.append((cover, spot, False))
    return result


def traced(folder, cover):
    return json.loads((folder / "panels/letters" / (fingerprint(cover) + ".json")).read_text())


def rough(folder, part):
    """The small words that cannot be traced closely enough, as a mask of their pixels."""
    marks, _ = label(part > 0, np.ones((3, 3)))
    low = np.zeros(part.shape, bool)
    for i, box in enumerate(find_objects(marks), 1):
        if box[0].stop - box[0].start <= SMALL and box[1].stop - box[1].start <= 8 * SMALL:
            low[box] |= marks[box] == i
    # Letters this close to each other are a word, which has to be drawn in one way.
    lines, _ = label(binary_dilation(low, np.ones((1, 9))), np.ones((3, 3)))
    bad = set()
    for cover, (x, y), _ in pieces(np.where(low, part, 0)):
        i = lines[tuple(np.argwhere(cover == cover.max())[0] + (y, x))]
        letter = traced(folder, cover)
        dense = sum(len(outline) for outline in letter["shape"]) > CORNERS
        if letter["off"] > (DENSE if dense else ROUGH):
            bad.add(i)
    return low & np.isin(lines, list(bad))


def contoured(part):
    """The share of every enlarged pixel in ink whose edges follow the disc's at many tones."""
    if not part.any():
        return np.zeros((part.shape[0] * SCALE, part.shape[1] * SCALE, 1))
    h, w = part.shape
    tone = sum(1 - coverage(paths(part * 255, level), (w, h), SCALE) for level in range(8, 256, 16)) / 16
    # Strokes and gaps thinner than a pixel never fill or clear one, so an edge lies halfway between
    # what the pixels around it show, and a gap stays as visible as it is on the disc.
    most, least = (
        zoom(gaussian_filter(f(part, 3), 0.7), SCALE, order=1, grid_mode=True, mode="nearest").clip(0, 1)
        for f in (maximum_filter, minimum_filter)
    )
    edge = ((tone - (most + least) / 2) / np.maximum(most - least, 0.4) * STEEP + 0.5).clip(0, 1)
    top = most**0.5 * ((most - 0.1) / 0.2).clip(0, 1)
    solid = ((tone - 0.85) / 0.1).clip(0, 1)
    return np.maximum(least**2 + (top - least**2) * edge, solid).clip(0, 1)[..., None]


def shapes(folder, part):
    """SVG of a traced ink: white shapes with black holes."""
    result = ""
    for cover, spot, hole in pieces(part):
        result += f'<path {"fill='#000' " if hole else ""}d="{outlines.path(traced(folder, cover)["shape"], *spot)}"/>'
    return result


def mask(body, size):
    """The share of every enlarged pixel inside some shapes."""
    art = draw(sheet(f'<rect width="100%" height="100%" fill="#000"/><g fill="#fff">{body}</g>', SCALE * OVER, size))
    return np.asarray(art.convert("L").reduce(OVER)).astype(float)[..., None] / 255


def separate(art, disc, cells):
    """Keep what lies beside a cell out of it: at its edges, only the colors that the disc has there."""
    data = premultiplied(disc)
    for x, y, w, h in cells:
        part = data[y : y + h, x : x + w]
        if not part.size:
            continue
        low, high = (up_box(f(part, (3, 3, 1), mode="nearest")) for f in (minimum_filter, maximum_filter))
        spot = art[SCALE * y : SCALE * (y + h), SCALE * x : SCALE * (x + w)]
        edge = np.ones(spot.shape[:2], bool)
        edge[SCALE:-SCALE, SCALE:-SCALE] = False
        spot[edge] = spot[edge].clip(low[edge], high[edge])


def render_panel(folder, panel, path):
    """Draw one panel and compare it with the disc at the disc's size."""
    disc = original(folder, panel.key)
    if panel.before:
        again = english(original(folder, panel.before), panel.patches, 1)
        # The game's 256 colors round some of the pixels.
        if (np.abs(premultiplied(again) - premultiplied(disc)).max(-1) > 24).mean() > 0.002:
            raise ValueError(f"{panel.name} is not what the translation's words make of the disc's picture")
    ground, inks = parted(folder, panel)
    art = enlarged(ground)
    if panel.name.removesuffix("-en") in PATTERNS:
        x, y, w, h = PATTERNS[panel.name.removesuffix("-en")]
        even_art = zoom(ground, (SCALE, SCALE, 1), order=1, grid_mode=True, mode="nearest")
        spot = slice(SCALE * y, SCALE * (y + h)), slice(SCALE * x, SCALE * (x + w))
        art[spot] = even_art[spot]
    for ink, part, rim in inks:
        if ink.ndim > 1:
            ink = zoom(ink, (SCALE, SCALE, 1), order=1, grid_mode=True, mode="nearest")
        small = np.full(part.shape, panel.name in CURVED)
        if not rim and not small.any():
            small = rough(folder, part)
        body = shapes(folder, np.where(small, 0, part))
        if rim:
            under = mask(f'<g stroke="#fff" stroke-width="{2 * rim}" stroke-linejoin="round">{body}</g>', disc.size)
            art += under * (np.array((0, 0, 0, 255.0)) - art)
        art += np.maximum(mask(body, disc.size), contoured(np.where(small, part, 0))) * (ink - art)
    for patch in panel.patches:
        x, y, *_ = (SCALE * v for v in patch["rect"])
        text = premultiplied(Image.frombytes("RGBA", *reversed(words(patch, SCALE))))
        spot = slice(y, y + text.shape[0]), slice(x, x + text.shape[1])
        art[spot] += text - art[spot] * text[..., 3:] / 255
    separate(art, disc, panel.cells)
    image = finish(art, disc)
    data = BytesIO()
    image.save(data, "PNG", compress_level=1)
    save(path, data.getvalue())
    off = np.abs(premultiplied(image.convert("RGBa").reduce(SCALE).convert("RGBA")) - premultiplied(disc)).max(-1)
    return {"panel": path.stem, "off": int((off > 64).sum()), "mean": round(float(off.mean()), 2), "key": panel.key}


def finish(art, disc):
    """The premultiplied art as a picture. Clear pixels have the disc's nearest color."""
    alpha = art[..., 3].clip(0, 255)
    color = art[..., :3] / np.maximum(alpha, 1)[..., None] * 255
    seen = np.asarray(disc)
    spots = seen[..., 3] > 0
    if not spots.all():
        nearest = distance_transform_edt(~spots, return_indices=True)[1]
        color = np.where(alpha[..., None] < 1, up_box(seen[..., :3][tuple(nearest)]), color)
    return Image.fromarray(np.dstack([color, alpha]).round().clip(0, 255).astype("uint8"), "RGBA")


def letters_of(folder, panel):
    return [cover for _, part, _ in parted(folder, panel)[1] for cover, *_ in pieces(part)]


def render(folder, workers, rebuild, names):
    (folder / "panels/letters").mkdir(parents=True, exist_ok=True)
    files = targets(folder)
    todo = {k: p for k, p in catalog(folder).items() if not names or p.name.removesuffix("-en") in names}
    with ProcessPoolExecutor(workers) as pool:
        letters = {}
        for found in pool.map(letters_of, [folder] * len(todo), todo.values()):
            letters.update((fingerprint(cover), cover) for cover in found)
        places = {name: folder / "panels/letters" / (name + ".json") for name in letters}
        # The largest first, so that no slow one is left for the end.
        waiting = sorted((n for n in letters if rebuild or not places[n].exists()), key=lambda n: -letters[n].size)
        print(f"{len(todo)} panels, {len(letters)} different shapes, {len(waiting)} to trace", flush=True)
        jobs = [pool.submit(trace_letter, letters[n], places[n]) for n in waiting]
        for i, job in enumerate(as_completed(jobs), 1):
            job.result()
            if i % 100 == 0 or i == len(jobs):
                print(f"{i}/{len(jobs)} shapes", flush=True)
        jobs = [pool.submit(render_panel, folder, panel, files[key]) for key, panel in todo.items()]
        report = sorted((job.result() for job in jobs), key=lambda r: -r["off"])
    if not names:
        with (folder / "panels/report.csv").open("w", newline="") as f:
            table = csv.DictWriter(f, ["panel", "off", "mean", "key"])
            table.writeheader()
            table.writerows(report)
    print(f"{len(report)} panels drawn. Furthest from the disc:")
    for row in report[:12]:
        print(f"  {row['panel']}: {row['off']} pixels off by a quarter, {row['mean']} on average")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--folder", type=Path, default=Path("build/native/hd"))
    parser.add_argument("--workers", type=int, default=10)
    parser.add_argument("--rebuild", action="store_true", help="trace every shape again")
    parser.add_argument("names", nargs="*", help="only these, for example vunit1")
    render(**vars(parser.parse_args()))
