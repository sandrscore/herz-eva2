"""Enlarge the skins of the 3D people to 4x: faces, hair, clothes and shoes.

These are soft paintings without ink lines, so the model that adds none draws them. rooms.py puts
the people of a place in the pack.
"""

import argparse
import re
from pathlib import Path

import numpy as np
from copies import original
from pack import load_catalog
from PIL import Image, ImageDraw, ImageFilter
from upscale import SCALE, mix, upscale

# People that are not in CHARA: Kaworu in the last battle and someone on a map.
OTHERS = r"BTLDEMO/(ANGEL|TABRIS).*/15_|MAP/.*/18_"
# Short hair that is all fine strands. `soft` melts them.
STRANDS = {"13_kami_"}
# Rows between two parts of a sheet where the models leave specks in plain dark hair.
SEAMS = {"01_hair_": (60, 64)}
# The rows of a face that hold the eyes, out of 128.
EYES = 28, 94


def catalog(folder):
    """{reference: name}. The maps hold copies of the same skins."""
    found = {}
    for row in load_catalog(folder):
        name = Path(row["member"]).stem
        place = f"{row['archive']}/{name}"
        if place.startswith("CHARA/") and "KAGE" not in place or re.match(OTHERS, place):
            found[row["rgba"]] = name
    return found


def file_of(folder, key, name):
    return folder / "models" / f"{name}-{key[:8]}.png"


def plain(source, image, rows):
    """The disc's own paint, enlarged evenly, around these rows."""
    y = (np.arange(image.height) + 0.5) / SCALE
    near = np.max([(1.6 - abs(y - row) / 3).clip(0, 1) for row in rows], 0)
    mask = Image.fromarray((near[:, None] * 255).round().astype("uint8").repeat(image.width, 1))
    return Image.composite(source.convert("RGBA").resize(image.size, Image.Resampling.BILINEAR), image, mask)


def finish(source, art, name):
    """`soft` cuts off the irises, so the eyes are its average with `sharp`. In hair and cloth it
    loses faint strands and folds, which `close` keeps."""
    image = art["soft"]
    if "_kao" not in name:
        if name in STRANDS:
            return art["close"]
        image = mix(source, image, art["close"])
        return plain(source, image, SEAMS[name]) if name in SEAMS else image
    rows = Image.new("L", image.size)
    top, bottom = (v * image.height // 128 for v in EYES)
    ImageDraw.Draw(rows).rectangle((0, top, image.width, bottom), fill=255)
    rows = rows.filter(ImageFilter.GaussianBlur(4 * SCALE))
    return Image.composite(Image.blend(image, art["sharp"], 0.5), image, rows)


def render(folder, tools, names=()):
    known = catalog(folder)
    (folder / "models").mkdir(exist_ok=True)
    if set(names) - set(known.values()):
        raise ValueError(f"unknown skins: {sorted(set(names) - set(known.values()))}")
    small = {key: original(folder, key) for key, name in known.items() if not names or name in names}
    for key, art in upscale(small, tools, ["soft", "sharp", "close"]).items():
        finish(small[key], art, known[key]).save(file_of(folder, key, known[key]), compress_level=1)


def finished(folder):
    """(reference, file) pairs for a pack, for the pictures that render has written."""
    files = {key: file_of(folder, key, name) for key, name in catalog(folder).items()}
    return [(key, file) for key, file in files.items() if file.exists()]


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--folder", type=Path, default=Path("build/native/hd"))
    parser.add_argument("--tools", type=Path, help="folder with the upscalers (default: FOLDER/upscalers)")
    parser.add_argument("names", nargs="*", help="only these, for example 01_kao_a")
    a = parser.parse_args()
    render(a.folder, a.tools or a.folder / "upscalers", a.names)
