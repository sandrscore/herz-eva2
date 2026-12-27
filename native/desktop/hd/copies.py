"""Draw the smaller pictures of the characters at 4x.

Status portraits, the faces on scenario plates, menu cards and save files are reductions of the
conversation portraits on the same disc. SOURCES places each one on its large drawing, and the art
comes from faces.py's enlargement with the small picture's colors. The battle portraits, and the
cards of people without a large drawing, are enlarged directly.
"""

import argparse
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

import faces
import status_art
import numpy as np
from menus import FACE
from pack import load_catalog
from PIL import Image, ImageChops, ImageDraw, ImageFilter
from scipy.ndimage import distance_transform_edt
from upscale import SCALE, match_colors, shrink, upscale

# Small picture: large drawing, scale across, scale down, and the place of its corner, in the small
# picture's pixels. The values were fitted until the pixels agreed (correlation 0.97 to 0.999).
SOURCES = {
    "stface01": ("f01_01", 0.5226, 0.5193, -9.0802, -0.6532),
    "stface02": ("f02_01", 0.52, 0.5193, -8.3375, -0.7601),
    "stface03": ("f03_01", 0.5207, 0.5187, -8.4604, -0.2084),
    "stface04": ("f04_01", 0.5207, 0.5193, -8.2727, -0.5845),
    "stface05": ("f05_01", 0.522, 0.5206, -8.706, -0.76),
    "stface06": ("f06_01", 0.5226, 0.5187, -8.967, -0.1549),
    "stface07": ("f07_01", 0.5226, 0.5193, -8.8545, -0.6522),
    "stface08": ("f08_01", 0.5207, 0.5193, -8.6732, -0.6587),
    "stface09": ("f09_01", 0.5068, 0.5062, -8.3063, -0.0684),
    "stface10": ("f10_01", 0.5075, 0.5062, -7.699, -0.1111),
    "stface11": ("f11_01", 0.5055, 0.5062, -7.0672, -0.0806),
    "stface12": ("f12_01", 0.5246, 0.5186, -9.1976, -0.1547),
    "stface13": ("f13_01", 0.518, 0.5193, -4.9801, -0.0737),
    "stface14": ("f14_01", 0.52, 0.5187, -8.5875, -0.1595),
    "stface15": ("f15_01", 0.5081, 0.5062, -7.785, -0.0538),
    "stface16": ("f16_01", 0.52, 0.5187, -8.15, -16.9352),
    "plate01": ("f01_01", 0.5793, 0.5793, -45.0136, -59.7833),
    "plate02": ("f02_01", 0.6243, 0.5354, -50.6437, -54.5831),
    "plate03": ("f03_01", 0.6243, 0.537, -50.6746, -55.603),
    "plate04": ("f04_01", 0.5607, 0.5615, -41.6822, -57.3642),
    "plate07": ("f13_01", 0.58, 0.58, -44.55, -56.8121),
    "plate08": ("f11_01", 0.5844, 0.5844, -45.0374, -59.0219),
    "plate09": ("f15_01", 0.5793, 0.5793, -47.3357, -60.3442),
    "plate11": ("f05_01", 0.5785, 0.5785, -44.0865, -55.23),
    "plate16": ("f05_01", 0.5785, 0.5785, -46.1046, -55.1925),
    "plate17": ("f06_01", 0.5785, 0.5785, -46.0865, -61.5254),
    "plate18": ("f07_01", 0.5786, 0.5778, -45.0914, -61.1787),
    "plate19": ("f08_01", 0.5785, 0.5785, -44.1121, -60.2682),
    "plate20": ("f09_01", 0.5785, 0.5785, -44.1121, -61.2825),
    "plate21": ("f10_01", 0.5778, 0.5785, -44.5162, -56.6372),
    "plate22": ("f11_01", 0.5843, 0.5843, -47.0121, -59.0249),
    "plate23": ("f12_01", 0.5785, 0.5785, -45.089, -59.5245),
    "plate24": ("f13_01", 0.5793, 0.5814, -45.4131, -56.9728),
    "plate25": ("f14_01", 0.5785, 0.5785, -44.0829, -58.2495),
    "plate26": ("f15_01", 0.5793, 0.5793, -46.3369, -60.3442),
    "plate27": ("f16_01", 0.5339, 0.5339, -39.7065, -39.1791),
    "fs_01_01": ("f01_01", 0.5333, 0.5313, -61.6312, -24.7174),
    "fs_02_01": ("f02_01", 0.5534, 0.5514, -65.6938, -27.3889),
    "fs_03_01": ("f03_01", 0.5493, 0.5411, -64.7564, -25.4719),
    "fs_04_01": ("f04_01", 0.5265, 0.5199, -59.9397, -23.5128),
    "fs_05_01": ("f05_01", 0.5333, 0.5306, -62.6375, -18.5538),
    "fs_06_01": ("f06_01", 0.5252, 0.5206, -62.01, -18.1957),
    "fs_07_01": ("f07_01", 0.536, 0.5339, -61.4199, -24.7055),
    "fs_08_01": ("f08_01", 0.52, 0.5161, -58.075, -22.6129),
    "fs_09_01": ("f09_01", 0.5128, 0.5109, -57.4863, -14.4963),
    "fs_10_01": ("f10_01", 0.5274, 0.5247, -60.0113, -16.2224),
    "fs_11_01": ("f11_01", 0.53, 0.526, -62, -17.0963),
    "fs_12_01": ("f12_01", 0.5454, 0.5406, -64.18, -25.2522),
    "fs_13_01": ("f13_01", 0.5293, 0.5267, -61.6103, -22.6299),
    "fs_14_01": ("f14_01", 0.5346, 0.53, -60.3821, -25.0879),
    "fs_15_01": ("f15_01", 0.5514, 0.5521, -66.0759, -29.198),
    "fs_16_01": ("f16_01", 0.5293, 0.5406, -61.4348, -32.433),
    "fs_17_01": ("f17_01", 0.5161, 0.5161, -58.3323, -16.6102),
    "fs_18_01": ("f18_01", 0.526, 0.5267, -59.9417, -21.6393),
    "fs_19_01": ("f19_01", 0.53, 0.5293, -61.9625, -22.7804),
    "fs_51_01": ("f01_01", 0.5333, 0.5313, -61.6312, -24.6997),
    "fs_52_01": ("f04_10", 0.5265, 0.5199, -59.9397, -23.5126),
    "fs_53_01": ("f05_01", 0.5333, 0.5306, -62.6375, -18.5538),
    "fs_54_01": ("f06_01", 0.5252, 0.5199, -62.01, -18.175),
    "fs_55_01": ("f07_19", 0.5353, 0.5339, -61.2921, -24.6873),
    "fs_56_01": ("f08_10", 0.52, 0.5161, -58.075, -22.6131),
    "fs_57_01": ("f09_01", 0.5128, 0.5116, -57.4863, -14.5772),
    "fs_58_01": ("f10_01", 0.5274, 0.5247, -60.0113, -16.2224),
    "fs_61_01": ("f14_01", 0.5353, 0.5299, -60.5065, -25.0713),
    "fs_62_01": ("f01_10", 0.534, 0.5326, -61.72, -24.8478),
    "fs_63_01": ("f01_10", 0.534, 0.5313, -61.7202, -24.6959),
    "fs_64_01": ("f01_01", 0.5327, 0.536, -61.505, -25.3098),
    "fs_65_01": ("f02_10", 0.5534, 0.5507, -65.6939, -27.3084),
    "fs_66_01": ("f02_12", 0.5534, 0.5514, -65.7313, -27.3891),
    "fs_67_01": ("f03_10", 0.5486, 0.5438, -64.6252, -25.8806),
    "fs_68_01": ("f03_12", 0.5486, 0.5404, -64.5504, -25.6368),
    "fs_69_01": ("f13_10", 0.5293, 0.5307, -61.5729, -25.3383),
    "fs_70_01": ("f15_10", 0.5528, 0.55, -66.9065, -28.9031),
    "face_01": ("f01_01", 0.3595, 0.3564, -41.7639, -17.0983),
    "face_02": ("f02_01", 0.3737, 0.3695, -44.5975, -18.8695),
    "face_03": ("f03_01", 0.3709, 0.3626, -43.9894, -17.6049),
    "face_04": ("f04_01", 0.3553, 0.3486, -40.6864, -16.2677),
    "face_05": ("f05_01", 0.3595, 0.3555, -42.4006, -12.9252),
    "face_06": ("f06_01", 0.3539, 0.3486, -41.9545, -12.6766),
    "face_07": ("f07_01", 0.3614, 0.3577, -41.5936, -17.0287),
    "face_08": ("f08_01", 0.3513, 0.3456, -39.4733, -15.6341),
    "face_09": ("f09_01", 0.3461, 0.3426, -39.0226, -10.2438),
    "face_10": ("f10_01", 0.3561, 0.3517, -40.7655, -11.3711),
    "face_11": ("f11_01", 0.3573, 0.3528, -41.978, -11.9982),
    "face_12": ("f12_01", 0.3681, 0.3621, -43.515, -17.4207),
    "face_13": ("f13_01", 0.3574, 0.3525, -41.8368, -15.617),
    "face_14": ("f14_01", 0.3614, 0.355, -41.0699, -17.3088),
    "face_15": ("f15_01", 0.3723, 0.37, -44.8576, -20.0729),
    "face_16": ("f16_01", 0.3573, 0.3667, -41.445, -21.9387),
    "face_01p": ("f01_10", 0.3604, 0.3568, -41.8987, -17.1613),
    "face_02p": ("f02_10", 0.3737, 0.369, -44.5975, -18.8151),
    "face_03p": ("f03_10", 0.3705, 0.3644, -43.901, -17.8573),
    "face_13p": ("f13_10", 0.3573, 0.3555, -41.7802, -17.4847),
    "face_15p": ("f15_10", 0.3728, 0.3686, -45.3122, -19.8744),
    "facesv01": ("f01_01", 1, 1, -86, -100),
    "facesv02": ("f02_01", 1, 1, -86, -100),
    "facesv03": ("f03_01", 1, 1, -86, -103),
    "facesv04": ("f04_01", 1, 1, -86, -100),
    "facesv05": ("f05_01", 1, 1, -86, -93),
    "facesv06": ("f06_01", 1, 1, -86, -97),
    "facesv07": ("f07_01", 1, 1, -86, -100),
    "facesv08": ("f08_01", 1, 1, -86, -100),
    "facesv09": ("f09_01", 1, 1, -86, -100),
    "facesv10": ("f10_01", 1, 1, -87, -92),
    "facesv11": ("f11_01", 1, 1, -86, -97),
    "facesv12": ("f12_01", 1, 1, -86, -97),
    "facesv13": ("f13_01", 1, 1, -87, -98),
    "facesv14": ("f14_01", 1, 1, -86, -100),
    "facesv15": ("f15_01", 1, 1, -91, -101),
    "facesv16": ("f16_01", 1, 1, -91, -84),
}
# Plates that repeat a face exactly
SAME = {
    "plate05": "plate01",
    "plate06": "plate01",
    "plate10": "plate01",
    "plate12": "plate01",
    "plate13": "plate02",
    "plate14": "plate03",
    "plate15": "plate04",
}
# Cards with other clothes than the large drawing: it ends at this row, in the small picture's pixels.
CLOTHES = {"fs_63_01": 85, "fs_64_01": 85}
# Cards that show the large drawing's mouth. The others were given a straight one, so theirs is enlarged.
SAME_MOUTH = {"fs_05_01", "fs_16_01", "fs_17_01", "fs_18_01", "fs_19_01", "fs_53_01", "face_05", "face_16"}
# Silhouettes over the NERV emblem, for people without a picture
EMBLEM = {f"fs_{n:02}_01" for n in (0, *range(23, 30), *range(31, 36), 46, 47, 48, 49)}
# The lettering behind the people without a large drawing, in the card's pixels
LETTERING = (2, 66, 26, 97), (54, 66, 78, 97)
# The gold frame of the dialogue's cards and of the menu's: color, and the radius of its outside and its
# inside. It is 2 pixels wide.
FRAMES = {(80, 100): ("#f0b926", 6, 5), (54, 66): ("#f2b727", 2, 2)}
DIRECT = ("BTFACE/", "FACEPLT/")


def catalog(folder):
    """{reference: (name, group)} for every picture that this tool draws."""
    found = {}
    for row in load_catalog(folder):
        name = Path(row["member"]).stem
        if row["archive"].startswith(DIRECT):
            found[row["rgba"]] = name, "battle"
        elif name in SOURCES:
            kind = "plate" if name.startswith("plate") else "cut" if name.startswith(("st", "facesv")) else "card"
            if kind != "plate" or row["lang"] == "base":
                found[row["rgba"]] = name, kind
        elif name.startswith("fs_"):
            found[row["rgba"]] = name, "card"
    return found


def original(folder, key):
    (file,) = (folder / "original").glob(f"{key}-*.png")
    with Image.open(file) as image:
        return image.convert("RGBA")


def placed(image, enlarged, place, size):
    """The large drawing where the small picture has it. `enlarged` is the scale of `image`."""
    across, down, x, y = place
    fine = 2
    step = enlarged / (across * fine), enlarged / (down * fine)
    matrix = step[0], 0, -x * enlarged / across, 0, step[1], -y * enlarged / down
    art = image.transform([v * fine for v in size], Image.Transform.AFFINE, matrix, Image.Resampling.BICUBIC)
    return art.resize(size, Image.Resampling.BOX)


def file_of(folder, key, name, kind):
    """Some names have two pictures with slightly different colors. The plates go by name to hud.py."""
    return folder / "copies" / (f"{name}.png" if kind == "plate" else f"{name}-{key[:8]}.png")


def terms(color):
    r, g, b = (color.reshape(-1, 3) / 255).T
    return np.stack([np.ones_like(r), r, g, b, r * r, g * g, b * b, r * g, g * b, r * b], 1)


def recolor(art, small, solid):
    """Give the art the small picture's colors: first as a whole, because some are tinted or dark,
    then place by place. `solid` marks the small picture's pixels that show only the figure."""
    rgb = np.asarray(art.convert("RGB")).astype(float)
    goal = np.asarray(small.convert("RGB")).astype(float)
    # A tinted drawing has few different colors. Without a pull toward no change the fit is all noise.
    known, same = terms(shrink(rgb)[solid]), np.zeros((10, 3))
    same[1:4] = np.eye(3) * 255
    pull = np.eye(10) * np.sqrt(len(known) * 1e-3)
    fit, *_ = np.linalg.lstsq(np.vstack([known, pull]), np.vstack([goal[solid], pull @ same]), rcond=None)
    rgb = (terms(rgb) @ fit).reshape(rgb.shape).clip(0, 255)
    # Outside the figure there is nothing to compare with.
    goal = np.where(solid[..., None], goal, shrink(rgb))
    result = Image.fromarray(match_colors(rgb, goal).round().astype("uint8"))
    result.putalpha(art.getchannel("A"))
    return result


def opening(size, bottom):
    """The inside of a card's rounded gold frame, down to a row."""
    mask = Image.new("L", [v * SCALE for v in size])
    box = [3 * SCALE, 3 * SCALE, (size[0] - 3) * SCALE - 1, (size[1] - 3) * SCALE - 1]
    ImageDraw.Draw(mask).rounded_rectangle(box, 4 * SCALE, fill=255)
    if bottom:
        mask.paste(0, (0, bottom * SCALE, *mask.size))
    return mask.filter(ImageFilter.GaussianBlur(1.5))


def framed(art, size):
    """The card with its frame drawn anew, since the models keep the disc's stair steps in the corners."""
    gold, outside, inside = FRAMES[size]
    fine = 4 * SCALE

    def rounded(inset, radius):
        mask = Image.new("L", [v * fine for v in size])
        box = [inset * fine, inset * fine, (size[0] - inset) * fine - 1, (size[1] - inset) * fine - 1]
        ImageDraw.Draw(mask).rounded_rectangle(box, radius * fine, fill=255)
        return mask.reduce(4)

    middle = rounded(2, inside)
    # The models blend some gold into the art next to it. There it takes the color from further inside.
    deep = distance_transform_edt(np.asarray(middle) > 0)
    down, across = distance_transform_edt(deep <= 4, return_distances=False, return_indices=True)
    clean = Image.fromarray(np.asarray(art.convert("RGB"))[down, across])
    card = Image.new("RGB", art.size, gold)
    card.paste(clean, mask=middle)
    card.putalpha(rounded(0, outside))
    return card


def enlarged(art, name, kind, size):
    """A card or battle portrait from the models alone. The average draws faces best, but only `close`
    keeps the tiny lettering behind them, and it is rough on the frame."""
    both = Image.blend(art["soft"], art["sharp"], 0.5)
    if kind == "battle":
        return both
    result = art["soft"].copy()
    result.paste(both, mask=opening(size, None))
    if name in EMBLEM or name in SOURCES:
        result.paste(art["close"], mask=opening(size, None))
    elif size == (80, 100):
        mask = Image.new("L", result.size)
        for box in LETTERING:
            ImageDraw.Draw(mask).rectangle([v * SCALE for v in box], fill=255)
        result.paste(art["close"], mask=ImageChops.multiply(mask.filter(ImageFilter.GaussianBlur(4)), opening(size, None)))
    return result


def mouth(folder, source, place, size):
    """A soft mask over the mouth of a small picture: where the drawing's mouths differ."""
    row = faces.rows(folder)[f"{source}_2"]
    sheet = original(folder, row["rgba"])
    (first, at), (second, _) = faces.parts(row)[:2]
    x0, y0, x1, y1 = ImageChops.difference(*(sheet.crop(b).convert("RGB") for b in (first, second))).getbbox()
    across, down, x, y = place
    edge = 4
    box = [
        (at[0] + x0 - edge) * across + x,
        (at[1] + y0) * down + y,  # The nose is close above.
        (at[0] + x1 + edge) * across + x,
        (at[1] + y1 + edge) * down + y,
    ]
    mask = Image.new("L", size)
    ImageDraw.Draw(mask).rectangle([v * SCALE for v in box], fill=255)
    return mask.filter(ImageFilter.GaussianBlur(5))


def level(patch, art, mask):
    """The patch in the tone that the art has along the patch's edge."""
    edge = np.asarray(mask)
    edge = (edge > 5) & (edge < 250)
    patch, art = (np.asarray(i.convert("RGB")).astype(float) for i in (patch, art))
    shift = np.median((art - patch)[edge], axis=0)
    return Image.fromarray((patch + shift).clip(0, 255).round().astype("uint8")).convert("RGBA")


def draw(job):
    folder, file, name, kind, small, direct = job
    if name in SOURCES:
        source, *place = SOURCES[name]
        with Image.open(folder / "faces" / f"{source}_1.png") as image:
            size = [v * SCALE for v in small.size]
            scaled = [place[0] * SCALE, place[1] * SCALE, place[2] * SCALE, place[3] * SCALE]
            art = placed(image.convert("RGBA"), faces.SCALE, scaled, size)
        figure = shrink(np.asarray(art.getchannel("A")).astype(float)[..., None])[..., 0] > 254
        solid = figure & (np.asarray(small.getchannel("A")) == 255)
        if kind == "plate":
            solid[0] = False  # The disc mixes this row with the rim.
        if kind == "card":
            inside = opening(small.size, CLOTHES.get(name))
            if name not in SAME_MOUTH:
                own = np.asarray(mouth(folder, source, place, art.size)).astype(float)
                solid &= shrink(own[..., None])[..., 0] < 1
            solid &= shrink(np.asarray(inside).astype(float)[..., None])[..., 0] > 254
        art = recolor(art, small, solid)
        whole = art.copy()
        if kind == "card":
            art.putalpha(ImageChops.multiply(art.getchannel("A"), inside))
            if name not in SAME_MOUTH:
                hole = ImageChops.invert(mouth(folder, source, place, art.size))
                art.putalpha(ImageChops.multiply(art.getchannel("A"), hole))
            card = enlarged(direct, name, kind, small.size)
            if name not in SAME_MOUTH:
                both = Image.blend(direct["soft"], direct["sharp"], 0.5)
                own = mouth(folder, source, place, card.size)
                card.paste(level(both, whole, own), mask=own)
            card.alpha_composite(art)
            art = card
    else:
        art = enlarged(direct, name, kind, small.size)
    art = status_art.complete(name, small, art)
    if kind == "card":
        art = framed(art, small.size)
    art.save(file, compress_level=1)


def render(folder, tools, names=()):
    known = catalog(folder)
    (folder / "copies").mkdir(exist_ok=True)
    if set(names) - {name for name, _ in known.values()}:
        raise ValueError(f"unknown pictures: {sorted(set(names) - {name for name, _ in known.values()})}")
    small = {key: original(folder, key) for key, (name, _) in known.items() if not names or name in names}
    cards = {key: image for key, image in small.items() if known[key][1] in ("card", "battle")}
    direct = upscale(cards, tools) if cards else {}
    jobs = []
    for key, image in small.items():
        name, kind = known[key]
        if kind == "plate":
            image = image.crop(FACE)
        jobs.append((folder, file_of(folder, key, name, kind), name, kind, image, direct.get(key)))
    with ProcessPoolExecutor(6) as pool:
        list(pool.map(draw, jobs))


def finished(folder):
    """(reference, file) pairs for a pack, for the pictures that render has written."""
    known = catalog(folder)
    files = {key: file_of(folder, key, *row) for key, row in known.items() if row[1] != "plate"}
    return [(key, file) for key, file in files.items() if file.exists()]


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--folder", type=Path, default=Path("build/native/hd"))
    parser.add_argument("--tools", type=Path, help="folder with the upscalers (default: FOLDER/upscalers)")
    parser.add_argument("names", nargs="*", help="only these, for example stface01 fs_01_01")
    a = parser.parse_args()
    render(a.folder, a.tools or a.folder / "upscalers", a.names)
