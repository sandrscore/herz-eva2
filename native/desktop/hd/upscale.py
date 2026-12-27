"""Enlarge pictures to 4x with upscalers trained on anime line art.

The models shift colors, so the disc's are put back.
"""

import subprocess
import tempfile
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

import numpy as np
from PIL import Image
from scipy.ndimage import gaussian_filter, zoom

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
    """The models' color and alpha pictures as one picture, with the disc's colors."""
    color, alpha, source = (np.asarray(Image.open(f).convert("RGB")).astype(float) for f in files)
    alpha = alpha[..., 0]
    # The models leave values just off clear and solid.
    alpha = ((alpha - 6) * 255 / 243).clip(0, 255)
    art = np.dstack([match_colors(color, source), alpha]).round().astype("uint8")
    edge = MARGIN * SCALE
    return Image.fromarray(art[edge:-edge, edge:-edge], "RGBA")


def upscale(images, tools, models=MODELS):
    """Run each model once over a folder that holds every picture."""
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


def pixels(image):
    return np.asarray(image.convert("RGBA")).astype(float)


def picture(a):
    return Image.fromarray(a.clip(0, 255).round().astype("uint8"), "RGBA")


def enlarge(a, order=3):
    return zoom(a, (SCALE, SCALE) + (1,) * (a.ndim - 2), order=order, grid_mode=True, mode="nearest")


def contrast(a):
    """How much the colors vary around each pixel. Dither is blurred away first."""
    a = gaussian_filter(a, (0.6, 0.6, 0))
    near = (0.9, 0.9, 0)
    return np.sqrt((gaussian_filter(a * a, near) - gaussian_filter(a, near) ** 2).clip(0).sum(2))


def lost(source, soft):
    """0 to 1 for each pixel of the disc's picture: has `soft` wiped it out?"""
    before, after = contrast(source[..., :3]), contrast(shrink(soft)[..., :3])
    share = 1 - after / (before + 0.3)
    weight = ((share - 0.3) / 0.3).clip(0, 1) * ((before - 0.7) / 0.7).clip(0, 1)
    return gaussian_filter(weight * weight * (3 - 2 * weight), 0.7)


def mix(source, soft, close):
    """`soft`, with `close` where the disc's faint detail is gone. All three are pictures."""
    soft = pixels(soft)
    weight = enlarge(lost(pixels(source), soft), 1).clip(0, 1)[..., None]
    soft[..., :3] += (pixels(close) - soft)[..., :3] * weight
    return picture(soft)


def steady(images, tools, models=MODELS):
    """Like `upscale`, but the average of the eight ways to turn and mirror each picture. It keeps
    straight lines straight and rows of dots even, which one pass bends."""
    flip = Image.Transpose
    ways = {None: None, flip.ROTATE_90: flip.ROTATE_270, flip.ROTATE_270: flip.ROTATE_90}
    ways |= {w: w for w in flip if w not in ways}
    turned = {
        f"{name}-{i}": image if way is None else image.transpose(way)
        for name, image in images.items()
        for i, way in enumerate(ways)
    }
    drawn = upscale(turned, tools, models)
    art = {}
    for name in images:
        art[name] = {}
        for model in models:
            views = [drawn[f"{name}-{i}"][model] for i in range(len(ways))]
            back = [v if way is None else v.transpose(way) for v, way in zip(views, ways.values(), strict=True)]
            art[name][model] = picture(sum(pixels(v) for v in back) / len(back))
    return art
