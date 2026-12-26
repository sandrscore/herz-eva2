"""Enlarge the status portraits and the faces on the scenario plates to 4x with upscalers trained on anime line art.

Real-ESRGAN's anime model draws the cleanest lines but guesses at tiny details and shifts
colors. The colors are put back from the disc, and FIXES names the places where a more
faithful model, or a corrected source pixel, is used instead.
"""

import argparse
import subprocess
import tempfile
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

import numpy as np
from pack import load_catalog
from PIL import Image, ImageDraw, ImageFilter
from retouch import retouch

ARCHIVE = "FREE/STATUS.HAR"
PLATES = "GAME/TITLE.HAR"
# The part of a scenario plate that holds the face, inside the plate's lit rim.
FACE = 285, 2, 413, 48
# The disc mixes the first row of these faces with the rim. The row below takes its place.
MIXED = {"plate03"}
SCALE = 4
# Native pixels added on every side, so that the models see past the edge of the sheet.
MARGIN = 16
# The outlines are close to black. On this ground they simply run on, and alpha cuts them.
GROUND = (16, 12, 10)

WAIFU2X = "w2x/waifu2x-ncnn-vulkan-20250915-linux"
MODELS = {
    "sharp": ("esr/realesrgan-ncnn-vulkan", "-n", "realesrgan-x4plus-anime", "-m", "esr/models"),
    "soft": ("esr/realesrgan-ncnn-vulkan", "-n", "realesr-animevideov3", "-m", "esr/models"),
    "close": (f"{WAIFU2X}/waifu2x-ncnn-vulkan", "-n", "0", "-m", f"{WAIFU2X}/models-cunet"),
}

# Places where the sharp model lost or invented something, as (model, box in native pixels).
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
WHOLE = 0, 0, 128, 46
# The faces of the status portraits, from the brows to the chin
INNER = 60, 50, 121, 100


def moved(fixes, x):
    """The boxes for a second plate that has the same face a few pixels to the side."""
    return [(m, box if box == WHOLE else (box[0] + x, box[1], box[2] + x, box[3])) for m, box in fixes]


TOJI = [
    ("soft", WHOLE),
    ("close", (45, 10, 56, 13)),  # Lines above the eyes
    ("close", (76, 10, 88, 13)),
    ("close", (58, 22, 72, 41)),  # Nose
]
KAJI = [
    ("soft", WHOLE),
    ("close", (37, 3, 64, 17)),  # Brows and eyes
    ("close", (73, 3, 92, 17)),
    ("close", (58, 16, 73, 37)),  # Nose
]
KAWORU = [
    ("soft", WHOLE),
    ("close", (38, 12, 55, 22)),  # Eyes
    ("close", (72, 12, 91, 22)),
    ("close", (56, 25, 72, 45)),  # Nose, mouth
]
FIXES = {
    "stface01": [  # Shinji: face, eyes, nose, buckle, nick in the wrist, trouser seams
        ("soft", INNER),
        ("close", (84, 74, 97, 89)),
        ("soft", (84, 232, 101, 243)),
        ("soft", (149, 302, 165, 318)),
        ("close", (85, 268, 97, 304)),
    ],
    "stface02": [  # Asuka: face, nose, eyes
        ("soft", INNER),
        ("close", (84, 74, 97, 89)),
        ("close", (67, 62, 83, 75)),
        ("close", (100, 62, 117, 75)),
        ("soft", (77, 62, 83, 67)),
    ],
    "stface03": [  # Rei: face, eyes
        ("soft", INNER),
        ("close", (68, 64, 83, 76)),
        ("close", (98, 64, 115, 76)),
    ],
    "stface04": [  # Misato: face, nose, eyes, zipper, seam
        ("soft", INNER),
        ("close", (84, 74, 97, 89)),
        ("close", (68, 62, 83, 73)),
        ("close", (99, 62, 115, 73)),
        ("soft", (88, 132, 95, 153)),
        ("soft", (89, 178, 94, 187)),
        ("close", (89, 196, 94, 231)),
    ],
    "stface05": [  # Gendo: face, glasses, silver zipper, belt
        ("soft", INNER),
        ("soft", (54, 128, 88, 273)),
        ("soft", (52, 270, 73, 340)),
        ("close", (73, 274, 108, 340)),
    ],
    "stface06": [  # Fuyutsuki: face, eyes, zipper
        ("soft", INNER),
        ("close", (71, 60, 87, 69)),
        ("close", (102, 60, 115, 69)),
        ("close", (88, 161, 94, 340)),
    ],
    "stface07": [  # Ritsuko: face, nose, eyes, mole, zipper, buckle
        ("soft", INNER),
        ("close", (84, 74, 97, 89)),
        ("close", (69, 61, 85, 73)),
        ("close", (101, 61, 116, 76)),
        ("soft", (86, 126, 96, 233)),
        ("soft", (82, 232, 102, 248)),
    ],
    "stface08": [  # Maya: face, nose, eyes, crease, pendant, zipper
        ("soft", INNER),
        ("close", (84, 74, 97, 89)),
        ("close", (68, 61, 83, 73)),
        ("close", (100, 61, 115, 73)),
        ("close", (79, 56, 90, 68)),
        ("soft", (82, 128, 99, 150)),
        ("soft", (87, 149, 94, 229)),
        ("soft", (87, 244, 94, 336)),
    ],
    "stface09": [  # Hyuga: face, nose, eyes, pendant, zipper
        ("soft", INNER),
        ("close", (82, 71, 94, 86)),
        ("close", (67, 58, 82, 70)),
        ("close", (95, 58, 110, 70)),
        ("soft", (80, 128, 98, 152)),
        ("close", (85, 151, 93, 256)),
    ],
    "stface10": [  # Aoba: face, nose, eyes, pendant, zipper
        ("soft", INNER),
        ("close", (82, 64, 95, 83)),
        ("soft", (81, 124, 99, 151)),
        ("close", (86, 150, 94, 256)),
    ],
    "stface11": [  # Kaji: face, nose, eyes, stubble
        ("soft", INNER),
        ("close", (82, 64, 95, 84)),
        ("close", (64, 53, 88, 66)),
        ("close", (95, 53, 112, 66)),
        ("close", (74, 90, 108, 106)),
    ],
    "stface12": [  # Hikari: face, nose, eyes
        ("soft", INNER),
        ("close", (84, 75, 97, 89)),
        ("close", (68, 62, 83, 75)),
        ("close", (100, 62, 115, 75)),
    ],
    "stface13": [  # Toji: face, nose, eyes, creases, zipper, trouser seams, pockets, chest seam
        ("soft", INNER),
        ("close", (88, 71, 99, 87)),
        ("close", (75, 60, 85, 62)),
        ("close", (103, 60, 113, 62)),
        ("soft", (90, 134, 102, 149)),
        ("soft", (86, 234, 102, 256)),
        ("soft", (82, 312, 104, 340)),
        ("soft", (58, 199, 82, 216)),
        ("soft", (112, 199, 136, 216)),
        ("soft", (118, 233, 136, 247)),
        ("soft", (70, 183, 92, 194)),
        ("soft", (96, 183, 121, 194)),
    ],
    "stface14": [  # Kensuke: face, glasses, eyes and nose
        ("soft", INNER),
        ("close", (62, 57, 122, 88)),
    ],
    "stface15": [  # Kaworu: face, nose, eyes, buckle, trouser seams
        ("soft", INNER),
        ("close", (84, 75, 96, 88)),
        ("close", (66, 62, 81, 73)),
        ("close", (98, 62, 114, 73)),
        ("soft", (82, 234, 98, 247)),
        ("close", (83, 252, 97, 302)),
    ],
    # Scenario plates, measured inside FACE
    "plate01": [  # Shinji: eyes, mouth
        ("soft", (41, 10, 57, 23)),
        ("soft", (75, 10, 91, 23)),
        ("soft", (56, 39, 77, 46)),
    ],
    "plate02": [("close", WHOLE), ("soft", (59, 37, 80, 43))],  # Asuka: all, mouth
    "plate03": [("close", WHOLE)],  # Rei
    "plate04": [  # Misato: all but the hair's edge, the gap beside a loose strand, mouth
        ("close", (27, 0, 104, 46)),
        ("close", (17, 2, 28, 15)),
        ("soft", (57, 39, 75, 46)),
    ],
    "plate07": TOJI,
    "plate08": KAJI,
    "plate09": KAWORU,
    "plate11": [("soft", WHOLE)],  # Gendo
    "plate16": [("soft", WHOLE)],
    "plate17": [("soft", WHOLE)],  # Fuyutsuki
    "plate18": [("soft", WHOLE), ("close", (57, 22, 73, 38))],  # Ritsuko: nose
    "plate19": [("soft", WHOLE), ("close", (57, 23, 73, 39))],  # Maya: nose
    "plate20": [("soft", WHOLE), ("close", (57, 18, 73, 38))],  # Hyuga: nose
    "plate21": [("soft", WHOLE), ("close", (57, 18, 73, 38))],  # Aoba: nose
    "plate22": moved(KAJI, -2),
    "plate23": [  # Hikari: freckles, nose and mouth
        ("soft", WHOLE),
        ("close", (42, 25, 57, 35)),
        ("close", (76, 24, 89, 35)),
        ("close", (57, 25, 75, 45)),
    ],
    "plate24": moved(TOJI, -1),
    "plate25": [("soft", WHOLE), ("close", (27, 0, 98, 40))],  # Kensuke: glasses, eyes, nose
    "plate26": moved(KAWORU, 1),
    "plate27": [("soft", WHOLE)],  # Pen Pen
    "stface16": [  # Pen Pen: name plate, claws
        ("close", (70, 92, 116, 122)),
        ("soft", (4, 248, 26, 284)),
        ("soft", (159, 250, 180, 284)),
    ],
}


def prepare(image):
    """The colors on the dark ground, and the alpha, as two opaque pictures."""
    pixels = np.asarray(image.convert("RGBA")).astype(float)
    alpha = pixels[..., 3:] / 255
    color = pixels[..., :3] * alpha + np.array(GROUND) * (1 - alpha)
    pad = [(MARGIN, MARGIN), (MARGIN, MARGIN), (0, 0)]
    both = color, pixels[..., 3:].repeat(3, 2)
    return [Image.fromarray(np.pad(p, pad, mode="edge").round().astype("uint8")) for p in both]


def shrink(a):
    h, w = a.shape[0] // SCALE, a.shape[1] // SCALE
    return a.reshape(h, SCALE, w, SCALE, -1).mean((1, 3))


def match_colors(art, source):
    """Take out the model's color shift.

    The difference from the disc is averaged only among neighbors of a similar color, so
    ink does not bleed into flat areas and the disc's pixel steps do not come back.
    """
    small = shrink(art)
    error = source - small
    total, weight = np.zeros_like(error), np.zeros(error.shape[:2])
    for dy in range(-4, 5):
        for dx in range(-4, 5):
            near = np.roll(small, (dy, dx), (0, 1))
            alike = np.exp(-((near - small) ** 2).sum(2) / (2 * 18**2) - (dy * dy + dx * dx) / 12.5)
            total += np.roll(error, (dy, dx), (0, 1)) * alike[..., None]
            weight += alike
    shift = (total / weight[..., None]).astype("float32")
    size = art.shape[1], art.shape[0]
    planes = [Image.fromarray(p).resize(size, Image.Resampling.BILINEAR) for p in shift.transpose(2, 0, 1)]
    return (art + np.stack([np.asarray(p) for p in planes], 2)).clip(0, 255)


def join(files):
    """The models' color and alpha pictures as one portrait, with the disc's colors."""
    color, alpha, source = (np.asarray(Image.open(f).convert("RGB")).astype(float) for f in files)
    alpha = alpha[..., 0]
    # The models leave values just off clear and solid.
    alpha = ((alpha - 6) * 255 / 243).clip(0, 255)
    art = np.dstack([match_colors(color, source), alpha]).round().astype("uint8")
    edge = MARGIN * SCALE
    return Image.fromarray(art[edge:-edge, edge:-edge], "RGBA")


def fixed(art, fixes):
    """The sharp picture with the boxes in fixes taken from other models."""
    result = art["sharp"].copy()
    for model, box in fixes:
        mask = Image.new("L", result.size)
        x0, y0, x1, y1 = (v * SCALE for v in box)
        ImageDraw.Draw(mask).rectangle((x0, y0, x1 - 1, y1 - 1), fill=255)
        result = Image.composite(art[model], result, mask.filter(ImageFilter.GaussianBlur(3)))
    return result


def upscale(images, tools, models=MODELS):
    """Run each model once over a folder that holds every portrait."""
    with tempfile.TemporaryDirectory() as temp:
        temp = Path(temp)
        (temp / "in").mkdir()
        for name, image in images.items():
            for kind, picture in zip(("color", "alpha"), prepare(image), strict=True):
                picture.save(temp / "in" / f"{name}-{kind}.png")
        for model in models:
            program, *options = MODELS[model]
            options = [str(tools / o) if "/" in o else o for o in options]
            out = temp / model
            out.mkdir()
            command = [tools / program, "-i", temp / "in", "-o", out, "-s", str(SCALE), "-f", "png", *options]
            subprocess.run(command, check=True, stderr=subprocess.DEVNULL)
        jobs = {
            (name, model): (
                temp / model / f"{name}-color.png",
                temp / model / f"{name}-alpha.png",
                temp / "in" / f"{name}-color.png",
            )
            for name in images
            for model in models
        }
        with ProcessPoolExecutor(6) as pool:
            art = dict(zip(jobs, pool.map(join, jobs.values()), strict=True))
    return {name: {model: art[name, model] for model in models} for name in images}


def references(folder):
    """The reference key of each status portrait. Both languages share them."""
    keys = {}
    for row in load_catalog(folder):
        name = Path(row["member"]).stem
        if row["archive"] == ARCHIVE and name.startswith("stface"):
            if keys.setdefault(name, row["rgba"]) != row["rgba"]:
                raise ValueError(f"{name}: differs between languages")
    return keys


def finished(folder):
    """(reference, file) pairs for a pack, for the portraits that render has written."""
    files = {key: folder / "portraits" / f"{name}.png" for name, key in references(folder).items()}
    return [(key, file) for key, file in files.items() if file.exists()]


def ground(pixels):
    """The color of a scenario plate along its length, from the clear row under the face.
    Some hair reaches that row, so the part behind the face is filled in."""
    row = pixels[48, :, :3].astype(float)
    x = np.arange(len(row))
    clear = (x < FACE[0]) | (x >= FACE[2])
    return np.stack([np.interp(x, x[clear], row[clear, k]) for k in range(3)], 1)


def cut_out(face, row):
    """Clear the plate around an enlarged face. Its edge keeps the plate's color mixed in."""
    art = np.asarray(face.convert("RGB")).astype(float)
    at = (np.arange(art.shape[1]) + 0.5) / SCALE - 0.5 + FACE[0]
    behind = np.stack([np.interp(at, np.arange(len(row)), row[:, k]) for k in range(3)], 1)
    alpha = ((np.abs(art - behind).max(2) - 10) / 14).clip(0, 1) * 255
    return Image.fromarray(np.dstack([art, alpha]).round().astype("uint8"), "RGBA")


def render(folder, tools, names=()):
    keys = references(folder)
    for row in load_catalog(folder):
        name = Path(row["member"]).stem
        if row["archive"] == PLATES and row["lang"] == "base" and name in FIXES:
            keys[name] = row["rgba"]
    if set(names) - set(keys):
        raise ValueError(f"unknown portraits: {sorted(set(names) - set(keys))}")
    images, rows = {}, {}
    for name in names or keys:
        (file,) = (folder / "original").glob(f"{keys[name]}-*.png")
        with Image.open(file) as image:
            images[name] = image.convert("RGBA")
        if name.startswith("plate"):
            rows[name] = ground(np.asarray(images[name]))
            x0, y0, x1, _ = FACE
            if name in MIXED:
                images[name].paste(images[name].crop((x0, y0 + 1, x1, y0 + 2)), (x0, y0))
            images[name] = images[name].crop(FACE)
    out = folder / "portraits"
    out.mkdir(exist_ok=True)
    for name, art in upscale(images, tools).items():
        for model, image in art.items():
            image.save(out / f"{name}-{model}.png")
        result = retouch(fixed(art, FIXES.get(name, ())), name, SCALE)
        if name in rows:
            result = cut_out(result, rows[name])
        result.save(out / f"{name}.png")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--folder", type=Path, default=Path("build/native/hd"))
    parser.add_argument("--tools", type=Path, help="folder with the upscalers (default: FOLDER/upscalers)")
    parser.add_argument("names", nargs="*", help="only these, for example stface01 plate01")
    a = parser.parse_args()
    render(a.folder, a.tools or a.folder / "upscalers", a.names)
