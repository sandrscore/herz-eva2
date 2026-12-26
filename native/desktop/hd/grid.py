"""Take the white grid off the scenes that have one, and put it back on the enlarged picture.

Many scenes lie under the same half-clear white lines. An upscaler thins the lines, breaks them
on light ground and bends the drawing next to them. Seven scenes are on the disc with and
without the grid, which gives its place. All scenes of about the same strength together then
give its exact opacity.
"""

import warnings
from concurrent.futures import ProcessPoolExecutor

import numpy as np
from PIL import Image
from scipy.optimize import least_squares

SIZE = 512, 256
PAIRS = [f"f009_0{n}" for n in (1, 3, 4, 5, 6, 7, 8)]
# The strengths on the disc, compared with the pairs, fall into the spaces between these.
LEVELS = 0.6, 0.85, 0.98, 1.09, 1.27, 1.36, 1.45
# Opacity 1 / BRIGHT is white in the picture of the grid that is enlarged.
BRIGHT = 1.5


def spread(values):
    """A blur that reaches across the lines."""
    for axis in 0, 1:
        total = values.copy()
        for step in range(1, 6):
            total += (np.roll(values, step, axis) + np.roll(values, -step, axis)) * np.float32(np.exp(-(step**2) / 8))
        values = total
    return values


def colors(image):
    return np.asarray(image.convert("RGB")).astype("float32")


def ground(pixels, clear):
    """The picture as it would be behind the lines, from the pixels beside them."""
    weight = spread(clear.astype("float32"))
    return spread(pixels * clear[..., None]) / np.maximum(weight, 1e-6)[..., None]


def from_pairs(pairs):
    """The opacity of the lines from (without, with) pictures."""
    seen = []
    for without, over in pairs:
        a, b = colors(without).mean(2), colors(over).mean(2)
        seen.append(np.where(a < 150, (b - a) / (255 - np.minimum(a, 150)), np.nan))
    opacity = np.nanmedian(seen, 0)
    return np.where(opacity > 0.03, opacity, 0)


def seen_opacity(image, first):
    """The opacity at each pixel of one picture. Unknown (nan) on light or uneven ground."""
    pixels = colors(image)
    clear = first == 0
    behind = ground(pixels, clear)
    rough = spread((np.abs(pixels - behind).mean(2) * clear)) / np.maximum(spread(clear.astype("float32")), 1e-6)
    usable = (behind < 170) & (rough < 12)[..., None]
    result = np.where(usable, (pixels - behind) / (255 - np.minimum(behind, 170)), np.nan)
    known = usable.any(2)
    return np.where(known, np.nansum(result, 2) / np.maximum(usable.sum(2), 1), np.nan)


def strength(image, first):
    lines = first > 0.3
    ratio = seen_opacity(image, first)[lines] / first[lines]
    ratio = ratio[~np.isnan(ratio)]
    return float(np.median(ratio)) if len(ratio) > 300 else 0


def lift(image, opacity):
    pixels = np.asarray(image.convert("RGBA")).astype(float)
    pixels[..., :3] = (pixels[..., :3] - 255 * opacity[..., None]) / (1 - opacity[..., None])
    return Image.fromarray(pixels.clip(0, 255).round().astype("uint8"), "RGBA")


def lay(art, opacity):
    pixels = np.asarray(art).astype(float)
    pixels[..., :3] += (255 - pixels[..., :3]) * opacity[..., None]
    return Image.fromarray(pixels.clip(0, 255).round().astype("uint8"), art.mode)


def left_over(image, opacity, first):
    """How far the places of the lines are from their surroundings once the grid is off."""
    pixels = colors(lift(image, opacity))
    return float(np.median(np.abs(pixels - ground(pixels, first == 0))[first > 0.3]))


def best(image, grids, first):
    """The number of the grid that comes off cleanly, or None.

    Besides the pictures without a grid, that leaves out six whose grid is fainter, tan or otherwise
    different.
    """
    rest = [left_over(image, opacity, first) for opacity in grids]
    none = left_over(image, np.zeros_like(first), first)
    return int(np.argmin(rest)) if min(rest) < min(none * 0.3, 13) else None


def measure(images):
    """The opacities on the disc, and {name: number of the grid}, for {name: picture}."""
    first = from_pairs([(images[n + "a"], images[n + "b"]) for n in PAIRS])
    images = {name: image for name, image in images.items() if image.size == SIZE}
    with ProcessPoolExecutor(8) as pool:
        run = lambda work, *rest: pool.map(work, images.values(), *([r] * len(images) for r in rest), chunksize=4)  # noqa: E731
        power = dict(zip(images, run(strength, first), strict=True))
        grids = []
        for low, high in zip(LEVELS, LEVELS[1:]):
            alike = [seen_opacity(images[n], first) for n, p in power.items() if low <= p < high]
            with warnings.catch_warnings():
                warnings.simplefilter("ignore")  # pixels that are light in every picture
                opacity = np.nan_to_num(np.nanmedian(alike, 0))
            grids.append(np.where(opacity > 0.035, opacity, 0))
        images = {name: image for name, image in images.items() if power[name] > 0.3}
        chosen = dict(zip(images, run(best, grids, first), strict=True))
    return grids, {name: number for name, number in chosen.items() if number is not None}


def picture(opacity):
    """An opacity as a picture that can be enlarged, and back."""
    return Image.fromarray((opacity * BRIGHT * 255).clip(0, 255).round().astype("uint8")).convert("RGBA")


def opacity_of(image):
    return np.asarray(image.convert("L")).astype(float) / 255 / BRIGHT


def drawn(place, scale):
    """The opacity of the grid as sharp lines. place: first x, distance, first y, distance, width, strength."""
    x0, dx, y0, dy, width, strength = place
    y, x = (np.mgrid[0 : SIZE[1] * scale, 0 : SIZE[0] * scale] + 0.5) / scale
    u, v = (x - x0) / dx, (y - y0) / dy
    slant = dx * dy / np.hypot(dx, dy)
    result = np.zeros(x.shape)
    for lines, apart in ((u, dx), (v, dy), (u - v, slant), (u + v, slant)):
        off = np.abs(lines - np.round(lines)) * apart
        result = np.maximum(result, np.minimum(0.5, (width / 2 - off) * scale) + np.minimum(0.5, (width / 2 + off) * scale))
    return result.clip(0) * strength


def place_of(opacity):
    """Where the lines of a measured grid are, for drawn."""
    start = [62.6, 75.45, 55.3, 77.4, 1.3, 0.6]
    off = lambda place: (drawn(place, 1) - opacity).ravel()  # noqa: E731
    return least_squares(off, start, diff_step=1e-3, x_scale=[1, 0.1, 1, 0.1, 1, 1]).x
