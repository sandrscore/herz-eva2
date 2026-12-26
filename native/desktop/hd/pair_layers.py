"""Paint the two-character study with shared curves and separate disc lighting."""

import io
from pathlib import Path

import cel_study
import numpy as np
import painting
import stills
from copies import original
from pair_study import NAMES, coverage
from scipy.ndimage import distance_transform_edt, gaussian_filter, zoom
from trace_study import rgb

COLORS = {
    "blush": ("ad5377", "4f260d"),
    "lapel": ("6b3842", "2d1406"),
    "ink": ("513631", "2c1103"),
    "fine": ("70483b", "502602"),
    "crease": ("bb8976", "865122"),
    "rim": ("412626", "210d04"),
    "white": ("dbd3da", "cb9c55"),
    "glint": ("694745", "2c1501"),
    "shine": ("916e64", "734909"),
    "shadow": ("b97c5e", "916021"),
    "ear": ("965845", "321303"),
    "fold": ("390504", "150501"),
    "dark": ("42100c", "180703"),
}


def curves(size, scale):
    rows = (
        Path(__file__)
        .with_name("drawings")
        .joinpath("pair.paths")
        .read_text()
        .splitlines()
    )
    # Composite front to back so hidden paint never contributes to the samples.
    for row in reversed(rows):
        if row.startswith("#") or not row:
            continue
        name, width, d = row.split(maxsplit=2)
        style = (
            f'fill="none" stroke="black" stroke-width="{width}" stroke-linejoin="round" stroke-linecap="round"'
            if float(width)
            else ""
        )
        yield name, coverage(f'<path {style} d="{d}"/>', size, scale).astype(np.float32)

    yield "@background", np.ones((size[1] * scale, size[0] * scale), np.float32)


def paint(disc, weight, grain, scale):
    # Only use paint well inside each shape, and continue it beneath the outline.
    dist = distance_transform_edt(weight > 0.96)
    known = dist > min(2, dist.max() * 0.65)
    if not known.any():
        known = weight > 0
    mass = gaussian_filter(known.astype(float), grain)
    pigment = gaussian_filter(known[..., None] * disc, (grain, grain, 0)) / np.maximum(
        mass[..., None], 1e-10
    )
    index = distance_transform_edt(
        mass < min(0.10, mass.max()), return_indices=True, return_distances=False
    )
    return zoom(
        pigment[tuple(index)],
        (scale, scale, 1),
        order=1,
        grid_mode=True,
        mode="nearest",
    )


def render(discs, scale=4):
    h, w = discs[0].shape[:2]
    trans = np.ones((h * scale, w * scale), np.float32)
    images = [np.zeros((h * scale, w * scale, 3), np.float32) for _ in discs]
    for name, mask in curves((w, h), scale):
        weight = mask * trans
        trans *= 1 - mask
        small = weight.reshape(h, scale, w, scale).mean((1, 3))
        y, x = np.nonzero(small)
        if not len(x):
            continue
        top, left = max(0, y.min() - 6), max(0, x.min() - 6)
        bottom, right = min(h, y.max() + 7), min(w, x.max() + 7)
        region = np.s_[top:bottom, left:right]
        large = np.s_[top * scale : bottom * scale, left * scale : right * scale]
        for i, (disc, image) in enumerate(zip(discs, images, strict=True)):
            if name.startswith("@"):
                color = paint(disc[region], small[region], 1.35, scale)
            elif name in ("seam", "thread"):
                color = paint(disc[region], np.ones_like(small[region]), 3, scale) * (
                    0.56 if name == "seam" else 0.71
                )
            else:
                color = np.array(list(bytes.fromhex(COLORS[name][i])))
            image[large] += weight[large][..., None] * color
    return [
        finish(image, disc, scale) for image, disc in zip(images, discs, strict=True)
    ]


def finish(image, disc, scale):
    """Retain the wide glow and only transfer broad shading from the original."""
    h, w = disc.shape[:2]
    art = painting.glow3(image, scale, ((0.28, 0.52), (1.6, 0.48)))
    difference = disc - art.reshape(h, scale, w, scale, 3).mean((1, 3))
    shade = gaussian_filter(difference, (1.65, 1.65, 0))
    art += 0.48 * zoom(
        shade, (scale, scale, 1), order=1, grid_mode=True, mode="nearest"
    )
    return rgb(art)


def build(folder):
    out = folder / "pair-layers"
    out.mkdir(exist_ok=True)
    keys = {n: k for k, n in stills.catalog(folder).items()}
    discs = [np.asarray(original(folder, keys[n]).convert("RGB"), float) for n in NAMES]
    views = []
    for name, title, art, disc in zip(
        NAMES, ("Color", "Sepia"), render(discs), discs, strict=True
    ):
        path = out / (name + ".png")
        art.save(path)
        views.append((title, path.read_bytes()))
        source = io.BytesIO()
        rgb(disc).save(source, "PNG")
        views.append((title + " disc", source.getvalue()))
        prior = folder / "pair-study" / path.name
        if prior.exists():
            views.append((title + " previous", prior.read_bytes()))
    cel_study.gallery(
        out, "e001_05a · f048_02a", views, "Select full size to inspect the linework."
    )


if __name__ == "__main__":
    build(Path("build/native/hd"))
