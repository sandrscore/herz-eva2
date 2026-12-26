"""Shared vector contours and separate painted lighting for e001_05a and f048_02a."""

import io
import subprocess
from pathlib import Path

import cel_study
import numpy as np
import painting
import stills
import tracing
from copies import original
from PIL import Image
from scipy.ndimage import gaussian_filter, gaussian_filter1d, zoom
from trace_study import rgb

SOFT = ((0.4, 0.5), (1.6, 0.5))
DRAW = ((0.28, 0.5), (1.6, 0.5))
NAMES = ("e001_05a", "f048_02a")


# Sparse stroke starts for details where tone alone joins the iris to the lid,
# or splits a long faint seam into separate marks. Coordinates are disc pixels.
DETAILS = [
    (
        (174, 100, 216, 128),
        """area lip 188,105! 199,105! 193,107!
line stubble 189.5,120,0.7 189.7,121.5,1
line stubble 193.5,121.5,1.1 193.6,123,0.9
line stubble 199.8,119.5,0.9 200.4,121,1
line stubble 204.2,115.6,0.9 204.3,116.5,1""",
    ),
    (
        (176, 65, 207, 97),
        """line bridge 186,67,0.5 190,74,1 190,89,1.7
line rim 185.5,88,1 193,93,1
line rim 195,93,1 200,89,1.5 198,86,1""",
    ),
    (
        (350, 132, 416, 154),
        """line eyebrow 357,141,1 364,140.5,1.6 370,146,0.6
line eyebrow 385,144,1 393,144.5,1.5 399,146,1.8 408,151,0.6""",
    ),
    (
        (357, 157, 388, 183),
        """line nose 373,163,0.5 372,167,2 369,172,2.5 375,177,0.6""",
    ),
    (
        (353, 78, 435, 126),
        """line part 374,86,0.5 387,84,1 401,85,1 407,94,1 425,116,0.6
area gleam 363,110! 367,100 372,98! 369,104
area gleam 380,98! 383,104! 383,110! 380,105
area gleam 387,100! 391,105 393,111! 389,107
area gleam 397,100! 406,108! 404,102! 411,109 415,117! 408,111! 408,115! 403,111!""",
    ),
    (
        (151, 0, 229, 19),
        """area gleam 159,9! 162,0 169,-2! 168,3
area gleam 172,10! 175,3 179,-1!
area gleam 184,11! 188,3! 188,6! 195,3! 189,9
area gleam 198,13! 201,5! 202,8
area gleam 219,12! 216,5! 218,6""",
    ),
    (
        (151, 50, 231, 80),
        """area brow 154,68! 161,61! 170,61 184,63! 185,59! 186,65! 176,64 164,64!
area iris 173.5,66! 176,65! 177,70! 174,71!
line lid 178,65,1 181,68,1
line lid 163,69,1 169,71,1 175,71,1
area brow 193,53! 197,60! 216,56! 228,59! 218,59! 205,63 200,65! 195,62!
area iris 214,61! 217,60! 218,65! 215,66!
line lid 219,59,1 222,62,1
line lid 205,66,1 210,67,1 216,67,1
line crease 203,67,0.7 207,69,0.7
line crease 177,73,0.5 181,70,0.9
line crease 185,61,0.8 187,67,0.9
line crease 166,57,0.5 179,58,0.5
line crease 202,57,0.6 215,53,0.5""",
    ),
    (
        (352, 142, 413, 168),
        """line lash 359,151,1.6 363,150,2 369,154,2
line lash 389,155,1.4 393,154,2 399,156,2 403,159,2
line tip 403,158,1 406,157,0.8
line tip 403,159,1 407,160,0.7""",
    ),
    (
        (363, 177, 393, 194),
        """line smile 374,182,1 377,187,1.3 383,186,1
line smile 374,182,1 383,185,1.3""",
    ),
    ((176, 91, 216, 105), """line smile 181,99,1.3 187,100,1.2 205,98,1 210,96,1.3"""),
    (
        (63, 137, 155, 231),
        """line edge 68,211,1 88,193,1 113,174,1 142,153,1 149,144,1
line seam 74,219,1 100,198,1 123,181,1 143,166,1
line edge 71,208,1 80,232,1
line edge 149,144,1 142,195,1 138,242,1""",
    ),
    (
        (240, 137, 339, 226),
        """line edge 245,144,1 263,157,1 296,180,1 327,202,1
line seam 248,159,1 278,183,1 303,201,1 324,216,1
line edge 326,202,1 320,230,1
line edge 245,144,1 250,193,1 257,242,1""",
    ),
]


def retouch(discs, images, scale):
    for (x, y, r, b), text in DETAILS:
        _, layers = painting.read(text)
        for layer in layers:
            layer.points[:, :2] -= [x, y]
            if layer.paint in ("stubble", "crease", "part", "gleam", "tip"):
                layer.held[:] = True
        for i, (disc, image) in enumerate(zip(discs, images, strict=True)):
            layers, colors = painting.solve(
                layers,
                disc[y:b, x:r],
                "@base",
                rounds=0 if i else 6,
                soft=SOFT,
                stiff=0.13,
                log=lambda _: None,
            )
            size = (r - x, b - y)
            patch = painting.render(layers, colors, size, scale, "@base", DRAW)
            opacity = painting.stack(layers, size, scale, "@base")[1][0]
            mix = np.clip(gaussian_filter(1 - opacity, 0.8 * scale) * 3, 0, 1)[
                ..., None
            ]
            dest = image[y * scale : b * scale, x * scale : r * scale]
            # Fade to the free trace where a stroke crosses the crop boundary.
            yy, xx = np.ogrid[: dest.shape[0], : dest.shape[1]]
            border = np.minimum(
                np.minimum(yy, dest.shape[0] - 1 - yy),
                np.minimum(xx, dest.shape[1] - 1 - xx),
            )
            mix *= np.clip(border / (3 * scale), 0, 1)[..., None]
            if any(k.paint == "brow" for k in layers):
                # Keep the faint shading that separates the brows from the upper eyelids.
                mix *= 0.75
            # Avoid replacing the neighboring shadows with a uniform color.
            if any(k.paint in ("gleam", "stubble", "nose", "bridge") for k in layers):
                mix *= 0.5
            dest += mix * (patch - dest)


def guide(estimates):
    day, memory = estimates
    # Weight the red channel of the sepia still, where the darker lines are best preserved.
    return day.mean(2) * 0.84 + memory[:, :, 0] * 0.16


def contour(field, level):
    rings = tracing.contours(
        np.pad(np.clip(0.5 + (level - field) / 160, 0, 1), 2, mode="edge")
    )
    paths = []
    for ring in rings:
        if tracing.area(ring) < 1.5:
            continue
        p = ring - 2
        center = gaussian_filter1d(p, 1.35, axis=0, mode="wrap")
        bend = np.linalg.norm(center - p, axis=1)
        p += np.clip((0.55 - bend) / 0.35, 0, 1)[:, None] * (center - p)
        paths.append(tracing.curves(p, tolerance=0.36, long=12, sharp=65))
    return '<path fill-rule="evenodd" d="' + " ".join(paths) + '"/>'


def coverage(path, size, scale):
    w, h = size
    svg = f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {w} {h}">{path}</svg>'
    png = subprocess.check_output(
        ["rsvg-convert", "-z", str(scale)], input=svg.encode()
    )
    return (
        np.asarray(Image.open(io.BytesIO(png)).convert("RGBA"))[:, :, 3].astype(float)
        / 255
    )


def pigment(estimate, weights):
    # Use the nearest well-sampled paint in the same tone band.
    planes = np.dstack([estimate * weights[:, :, None], weights])
    result = np.zeros_like(estimate)
    done = np.zeros_like(weights)
    for width in (0.75, 1.8, 4, 9):
        colors = gaussian_filter(planes, (width, width, 0), mode="nearest")
        n = colors[:, :, 3]
        share = (1 - done) * np.clip(n / 0.12, 0, 1)
        result += colors[:, :, :3] * (share / np.maximum(n, 1e-8))[:, :, None]
        done += share
    return result + (1 - done[:, :, None]) * estimate


def restore(disc, image, scale):
    """Match the disc's samples after area averaging, without magnifying color dither.

    The measured glow and interpolation both spread a small feature. Project the
    remaining discrepancy back onto the drawing twice, including clipping between
    passes. Only the missing detail is interpolated. Keep the subpixel contours.
    """
    h, w = disc.shape[:2]

    def reduce(a):
        return a.reshape(h, scale, w, scale, 3).mean((1, 3))

    base = reduce(image)
    residual = disc - base
    light = residual @ [0.299, 0.587, 0.114]
    chroma = residual - light[:, :, None]
    # Suppress periodic color quantization.
    pad = 8
    a = np.pad(light, pad, mode="reflect")
    y, x = np.fft.fftfreq(len(a))[:, None], np.fft.rfftfreq(a.shape[1])
    filt = 1 - np.clip((np.hypot(x, y) - 0.43) / 0.17, 0, 1)
    detail = np.fft.irfft2(np.fft.rfft2(a) * filt, s=a.shape)[pad:-pad, pad:-pad]
    target = base + gaussian_filter(chroma, (0.8, 0.8, 0)) + detail[..., None]
    for _ in range(2):
        delta = target - reduce(image)
        for c in range(3):
            image[:, :, c] += zoom(
                delta[:, :, c], scale, order=3, mode="nearest", grid_mode=True
            )
        np.clip(image, 0, 255, out=image)
    return image


def build(folder, scale=4):
    out = folder / "pair-study"
    out.mkdir(exist_ok=True)
    keys = {n: k for k, n in stills.catalog(folder).items()}
    discs = [np.asarray(original(folder, keys[n]).convert("RGB"), float) for n in NAMES]
    estimates = [cel_study.separate_glow(d, SOFT) for d in discs]
    field = guide(estimates)
    h, w = field.shape
    images = [np.zeros((h * scale, w * scale, 3)) for _ in discs]
    prev = np.zeros(images[0].shape[:2])
    lower = -np.inf
    for upper in [27, 57, 90, 127, 160, 190, 212, 233, np.inf]:
        if np.isfinite(upper):
            path = contour(field, upper)
            mask = np.maximum(prev, coverage(path, (w, h), scale))
        else:
            mask = np.ones_like(prev)
        weights = ((field >= lower) & (field < upper)).astype(float)
        for image, estimate in zip(images, estimates, strict=True):
            paint = pigment(estimate, weights)
            image += (
                zoom(paint, (scale, scale, 1), order=1, mode="nearest", grid_mode=True)
                * (mask - prev)[:, :, None]
            )
        lower, prev = upper, mask
    images = [painting.glow3(image, scale, DRAW) for image in images]
    retouch(discs, images, scale)
    for name, image, disc in zip(NAMES, images, discs, strict=True):
        result = rgb(restore(disc, image, scale))
        result.save(out / (name + ".png"))
    views = []
    for name, title, disc in zip(NAMES, ("Color", "Sepia"), discs, strict=True):
        data = io.BytesIO()
        rgb(disc).save(data, "PNG")
        views.append((title, (out / (name + ".png")).read_bytes()))
        views.append((title + " disc", data.getvalue()))
        previous = out / "previous" / (name + ".png")
        if previous.exists():
            views.append((title + " previous", previous.read_bytes()))
    prior = folder / "pilot" / "pair-new.png"
    if prior.exists():
        views.append(("Earlier color study", prior.read_bytes()))
    cel_study.gallery(
        out,
        "e001_05a · f048_02a",
        views,
        "The two versions share contours and use separate paint.",
    )


if __name__ == "__main__":
    build(Path("build/native/hd"))
