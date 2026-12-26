"""Comparison only. Enlarge the pictures of the story scenes and mini events to 3x.

`soft` follows drawings, paintings and screen lettering alike. It takes out film grain, so
pictures that have some on the disc get finer grain of the same strength. grid.py takes the
white grid off first and puts it back afterwards.
"""

import argparse
import re
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

import grid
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
    "e002_04a", "e002_05a", "e002_05b", "e002_05c", "e002_05d", "e002_10a", "e002_17a", "e002_19b",
    "f042_19a",
}  # fmt: skip
# How much of `close` to mix in: all where `soft` irons out worn metal and cloth, and half where
# it joins up small writing and lattice that the disc only hints at.
CLOSE = {"f048_01a": 1, "f087_02a": 1, "IM036116": 0.5, "f042_01a": 0.5, "f050_01a": 0.5, "f089_01a": 0.5}
# The brown pictures of the past, except one that is in color.
OLD = r"n0(?!10_07)|f06[789]_|f07[01]_|s007_"
# Less noise than this comes from the disc's palettes.
PALETTE_NOISE = 2
# Grain that is finer than the screen's pixels shows less than the disc's, and coarser grain more.
STRENGTH = 0.65
LEVELS = np.arange(0, 256, 32)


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


def grain(image, lines=None):
    """How much the brightness varies in even places, by brightness (LEVELS) and place (8 by 8 cells).

    The game's grain fades out toward the middle of the picture and the faces there. None without
    grain. Pixels under `lines`, the opacity of a grid, do not count.
    """
    light = image.convert("L")
    smooth = np.asarray(light.filter(ImageFilter.MedianFilter(5))).astype(float)
    rough = np.asarray(light).astype(float) - smooth
    h, w = (v // 8 for v in smooth.shape)
    counts = np.ones_like(smooth) if lines is None else (lines < 0.02).astype(float)
    cells = [a[: h * 8, : w * 8].reshape(h, 8, w, 8).swapaxes(1, 2).reshape(-1, 64) for a in (rough, smooth, counts)]
    y, x = (v.ravel() for v in np.mgrid[:h, :w])
    even = (cells[1].std(1) < 3) & (cells[2].sum(1) >= 24)
    if even.sum() < 5:
        return None
    rough, smooth, counts = (c[even] for c in cells)
    mean = (rough * counts).sum(1, keepdims=True) / counts.sum(1, keepdims=True)
    noise = np.sqrt(((rough - mean) ** 2 * counts).sum(1) / counts.sum(1))
    level = smooth.mean(1)
    distance = (y[:, None] - y[even]) ** 2 + (x[:, None] - x[even]) ** 2
    # Each cell takes the noise of near cells, and of the nearest alike ones where there are none.
    near = np.exp(-distance / (2 * 2.5**2)) + 1e-3 * np.exp(-distance / (2 * 12**2)) + 1e-9
    amounts = []
    for at in LEVELS:
        weight = near * (np.exp(-((level - at) ** 2) / (2 * 16**2)) + 1e-6)
        amounts.append(((weight @ noise) / weight.sum(1)).reshape(h, w))
    return np.array(amounts) if np.percentile(noise, 80) > PALETTE_NOISE else None


def with_grain(art, amounts, seed):
    """Noise a little coarser than the artwork's own pixels, the same in all three colors."""
    rough = np.random.default_rng(seed).normal(size=(art.height, art.width))
    for axis in 0, 1:
        rough = np.roll(rough, 1, axis) + 2 * rough + np.roll(rough, -1, axis)
    rough = rough / rough.std()
    pixels = np.asarray(art).astype(float)
    planes = [Image.fromarray(a.astype("float32")).resize(art.size, Image.Resampling.BILINEAR) for a in amounts]
    planes = np.stack([np.asarray(p) for p in planes])
    place = (np.asarray(art.convert("L")) / 32).clip(0, len(LEVELS) - 1)
    low = place.astype(int)
    high = np.minimum(low + 1, len(LEVELS) - 1)
    pick = [np.take_along_axis(planes, n[None], 0)[0] for n in (low, high)]
    strength = pick[0] + (pick[1] - pick[0]) * (place - low)
    pixels[..., :3] += (rough * strength * STRENGTH)[..., None]
    return Image.fromarray(pixels.clip(0, 255).round().astype("uint8"), art.mode)


def without_specks(art):
    """Fade the color of nearly clear pixels, where the models leave bright dots."""
    pixels = np.asarray(art).astype(float)
    pixels[..., :3] *= (pixels[..., 3:] / 64).clip(0, 1)
    return Image.fromarray(pixels.round().astype("uint8"), "RGBA")


def save(job):
    file, art, native, lines, hidden, seed = job
    art = without_specks(reduced(art, native.size))
    amounts = grain(native, hidden) if re.match(OLD, file.name) else None
    if amounts is not None:
        art = with_grain(art, amounts, seed)
    if lines is not None:
        art = grid.lay(art, lines)
    art.save(file, compress_level=1)


def render(folder, tools, names=()):
    known = catalog(folder)
    (folder / "stills").mkdir(exist_ok=True)
    if set(names) - set(known.values()):
        raise ValueError(f"unknown pictures: {sorted(set(names) - set(known.values()))}")
    keys = [key for key, name in known.items() if not names or name in names]
    # The English versions share a name, and none of them has a grid.
    by_name = {name: key for key, name in reversed(known.items())}
    grids, chosen = grid.measure({name: original(folder, key) for name, key in by_name.items()})
    large = upscale({str(n): grid.picture(g) for n, g in enumerate(grids)}, tools, ["soft"])
    large = [grid.opacity_of(reduced(art["soft"], grid.SIZE)) for art in large.values()]
    for start in range(0, len(keys), BATCH):
        small = {key: original(folder, key) for key in keys[start : start + BATCH]}
        numbers = {key: chosen.get(known[key]) for key in small}
        small = {key: image if numbers[key] is None else grid.lift(image, grids[numbers[key]]) for key, image in small.items()}
        art = {key: models["soft"] for key, models in upscale(small, tools, ["soft"]).items()}
        rough = {key: small[key] for key in small if known[key] in CLOSE}
        for key, models in upscale(rough, tools, ["close"]).items() if rough else ():
            art[key] = Image.blend(art[key], models["close"], CLOSE[known[key]])
        jobs = [
            (
                file_of(folder, key, known[key]),
                art[key],
                small[key],
                None if n is None else large[n],
                grids[-1] if small[key].size == grid.SIZE else None,
                int(key[:8], 16),
            )
            for key, n in numbers.items()
        ]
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
