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
NAMES = ("e001_05a", "f048_02a")


# Sparse stroke starts for details where tone alone joins the iris to the lid,
# or splits a long faint seam into separate marks. Coordinates are disc pixels.
DETAILS = [
    (
        (151, 50, 231, 80),
        """area brow 154,68! 161,61! 170,61 184,63! 185,59! 186,65! 176,64 164,64!
area iris 173.5,66! 176,65! 177,70! 174,71!
line lid 178,65,1 181,68,1
line lid 163,69,1 169,71,1 175,71,1
area brow 193,53! 197,60! 216,56! 228,59! 218,59! 205,63 200,65! 195,62!
area iris 214,61! 217,60! 218,65! 215,66!
line lid 219,59,1 222,62,1
line lid 205,66,1 210,67,1 216,67,1""",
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
            patch = painting.render(layers, colors, size, scale, "@base", SOFT)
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
    images = [painting.glow3(image, scale, SOFT) for image in images]
    retouch(discs, images, scale)
    for name, image in zip(NAMES, images, strict=True):
        result = rgb(image)
        result.save(out / (name + ".png"))
    views = []
    for name, title, disc in zip(NAMES, ("Color", "Sepia"), discs, strict=True):
        data = io.BytesIO()
        rgb(disc).save(data, "PNG")
        views.append((title, (out / (name + ".png")).read_bytes()))
        views.append((title + " disc", data.getvalue()))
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
