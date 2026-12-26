"""Enlarge the pictures of the story scenes and mini events to 3x.

`soft` follows drawings, paintings and screen lettering alike. It takes out film grain, so
pictures that have some on the disc get finer grain of the same strength.
"""

import argparse
import re
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

import numpy as np
from copies import original
from faces import SCALE, reduced
from pack import load_catalog
from PIL import Image, ImageFilter
from upscale import upscale

SIZES = (512, 256), (512, 352), (512, 384)
BATCH = 24
# Scenes of bathing and of undressed characters. They stay as they are on the disc.
LEFT_ALONE = {
    "IM059501", "IM059502", "IM059503", "IM090901", "e001_06a", "e001_08a", "e002_02a", "e002_03a",
    "e002_10a", "e002_17a", "e002_19b",
}  # fmt: skip
# The brown pictures of the past, except one that is in color.
OLD = r"n0(?!10_07)|f06[789]_|f07[01]_|s007_"
# Less noise than this comes from the disc's palettes.
PALETTE_NOISE = 2
# Grain that is finer than the screen's pixels shows less than the disc's, and coarser grain more.
STRENGTH = 0.65
BANDS = 0, 32, 64, 96, 128, 160, 192, 224, 256


def catalog(folder):
    """{reference: name} for the scenes that this tool draws."""
    found = {}
    for row in load_catalog(folder):
        name = Path(row["member"] or row["archive"]).stem
        if row["archive"].startswith(("EVENT/", "IM/")) and tuple(row["size"]) in SIZES and name not in LEFT_ALONE:
            found[row["rgba"]] = name
    return found


def file_of(folder, key, name):
    return folder / "stills" / f"{name}-{key[:8]}.png"


def grain(image):
    """How much the brightness varies in even places, for each band of brightness. None without grain."""
    light = image.convert("L")
    smooth = np.asarray(light.filter(ImageFilter.MedianFilter(5))).astype(float)
    rough = np.asarray(light).astype(float) - smooth
    h, w = (v // 8 for v in smooth.shape)
    cells = [a[: h * 8, : w * 8].reshape(h, 8, w, 8).swapaxes(1, 2).reshape(-1, 64) for a in (rough, smooth)]
    even = cells[1].std(1) < 3
    noise, level = cells[0].std(1)[even], cells[1].mean(1)[even]
    places, amounts = [], []
    for low, high in zip(BANDS, BANDS[1:]):
        band = noise[(level >= low) & (level < high)]
        if len(band) >= 5:
            places.append((low + high) / 2)
            amounts.append(np.median(band))
    return (places, amounts) if amounts and max(amounts) > PALETTE_NOISE else None


def with_grain(art, amounts, seed):
    """Noise a little coarser than the artwork's own pixels, the same in all three colors."""
    rough = np.random.default_rng(seed).normal(size=(art.height, art.width))
    for axis in 0, 1:
        rough = np.roll(rough, 1, axis) + 2 * rough + np.roll(rough, -1, axis)
    rough = rough / rough.std()
    pixels = np.asarray(art).astype(float)
    strength = np.interp(np.asarray(art.convert("L")), *amounts)
    pixels[..., :3] += (rough * strength * STRENGTH)[..., None]
    return Image.fromarray(pixels.clip(0, 255).round().astype("uint8"), art.mode)


def save(job):
    file, art, native, seed = job
    art = reduced(art, native.size)
    amounts = grain(native) if re.match(OLD, file.name) else None
    if amounts:
        art = with_grain(art, amounts, seed)
    art.save(file, compress_level=1)


def render(folder, tools, names=()):
    known = catalog(folder)
    (folder / "stills").mkdir(exist_ok=True)
    if set(names) - set(known.values()):
        raise ValueError(f"unknown pictures: {sorted(set(names) - set(known.values()))}")
    keys = [key for key, name in known.items() if not names or name in names]
    for start in range(0, len(keys), BATCH):
        small = {key: original(folder, key) for key in keys[start : start + BATCH]}
        art = upscale(small, tools, ["soft"])
        jobs = [(file_of(folder, key, known[key]), art[key]["soft"], small[key], int(key[:8], 16)) for key in small]
        with ProcessPoolExecutor(6) as pool:
            list(pool.map(save, jobs))
        print(f"{min(start + BATCH, len(keys))}/{len(keys)}", flush=True)


def finished(folder):
    """(reference, file) pairs for a pack, for the pictures that render has written."""
    files = {key: file_of(folder, key, name) for key, name in catalog(folder).items()}
    return [(key, file) for key, file in files.items() if file.exists()]


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--folder", type=Path, default=Path("build/native/hd"))
    parser.add_argument("--tools", type=Path, help="folder with the upscalers (default: FOLDER/upscalers)")
    parser.add_argument("names", nargs="*", help="only these, for example s002_10a")
    a = parser.parse_args()
    render(a.folder, a.tools or a.folder / "upscalers", a.names)
