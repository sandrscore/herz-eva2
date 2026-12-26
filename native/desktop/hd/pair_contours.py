"""Trace the two stills directly from disc tones, leaving the facial geometry in place."""

import io
from pathlib import Path

import cel_study
import numpy as np
import painting
import stills
import tracing
from copies import original
from pair_study import NAMES, coverage
from PIL import Image
from scipy.ndimage import gaussian_filter as blur
from scipy.ndimage import gaussian_filter1d, zoom
from trace_study import rgb


def underlying(disc):
    """Estimate the paint under the glow, suppressing diagonal dither near Nyquist."""
    p = 12
    rim = np.pad(disc, ((p, p), (p, p), (0, 0)), mode="edge")
    r2 = np.fft.fftfreq(rim.shape[0])[:, None] ** 2 + np.fft.rfftfreq(rim.shape[1]) ** 2
    transfer = 0.49 * np.exp(-2 * np.pi**2 * r2 * 0.37**2) + 0.51 * np.exp(
        -2 * np.pi**2 * r2 * 1.55**2
    )
    f = transfer / (transfer**2 + 0.06 * r2)
    f *= 1 - 0.95 * np.clip((r2**0.5 - 0.4) / 0.21, 0, 1)
    return np.fft.irfft2(
        np.fft.rfft2(rim, axes=(0, 1)) * f[..., None], s=rim.shape[:2], axes=(0, 1)
    )[p:-p, p:-p].clip(0, 255)


def paths(field, level):
    """Trace a single tone boundary as quadratic splines in disc coordinates."""
    # Pad outside the frame so paths crossing a border turn outside the picture.
    rings = tracing.contours(np.pad(0.5 + (level - field) / 256, 4, mode="edge"))
    curves = []
    for ring in rings:
        if tracing.area(ring) < 1.1:
            continue
        p = ring - 4
        # Move points by at most a fraction of a pixel. Preserve steep turns
        # at the corners of eyes, ends of lashes and tips of hair.
        smooth = gaussian_filter1d(p, 2.35, axis=0, mode="wrap")
        delta = smooth - p
        size = np.linalg.norm(delta, axis=1)
        p += delta * np.clip((0.65 - size) / 0.4, 0, 1)[:, None]
        start = 0.5 * (p[-1] + p[0])
        halves = 0.5 * (p + np.roll(p, -1, axis=0))
        pieces = " ".join(
            f"{x:.2f} {y:.2f} {a:.2f} {b:.2f}"
            for (x, y), (a, b) in zip(p, halves, strict=True)
        )
        curves.append(f"M{start[0]:.2f} {start[1]:.2f}Q{pieces}Z")
    return '<path fill-rule="evenodd" d="' + " ".join(curves) + '"/>'


def draw(disc, scale):
    under = underlying(disc)
    guide = under @ [0.32, 0.54, 0.14]
    h, w = guide.shape

    def up(a):
        return zoom(a, scale, order=3, grid_mode=True, mode="nearest")

    def avg(a):
        return blur(a, 1.15)

    mean = avg(guide)
    var = np.maximum(0, avg(guide**2) - mean**2)
    tone = np.zeros((h * scale, w * scale))
    step = 10
    for level in range(step // 2, 256, step):
        tone += step * (1 - coverage(paths(guide, level), (w, h), scale))
    # On softly painted areas the original continuous gradients carry more
    # information than discrete levels. Reserve the curves for linework.
    mix = np.clip((np.sqrt(var) - 4) / 12, 0, 1)
    weight = up(mix).clip(0, 1)
    tone = weight * tone + (1 - weight) * up(guide)
    art = np.empty((*tone.shape, 3))
    # Local linear regression of each channel on the same brightness contours.
    # In uniform paint regularize toward equal RGB changes to avoid colored rims.
    for c in range(3):
        val = under[:, :, c]
        coeff = (avg(val * guide) - avg(val) * mean + 40) / (var + 40)
        offset = avg(val) - coeff * mean
        art[:, :, c] = up(avg(coeff)) * tone + up(avg(offset))
    return painting.glow3(art, scale, ((0.19, 0.61), (1.55, 0.39)))


def faces(image):
    """Two crops at the same magnification and positions in every view."""
    scale = image.width // 512
    strip = Image.new("RGB", (272 * scale, 140 * scale), "#151821")
    for offset, (x, y) in [(0, (118, 0)), (136, (322, 72))]:
        box = (x, y, x + 136, y + 140)
        strip.paste(image.crop(tuple(v * scale for v in box)), (offset * scale, 0))
    return strip


def encoded(image):
    data = io.BytesIO()
    image.save(data, "PNG")
    return data.getvalue()


def build(folder):
    out = folder / "pair-contours"
    close = out / "faces"
    close.mkdir(parents=True, exist_ok=True)
    keys = {n: k for k, n in stills.catalog(folder).items()}
    full, details = [], []
    for name, title in zip(NAMES, ("Color", "Sepia"), strict=True):
        disc = original(folder, keys[name]).convert("RGB")
        art = rgb(draw(np.asarray(disc, float), 4))
        art.save(out / (name + ".png"))
        views = [(title, art), (title + " disc", disc)]
        prior = folder / "pair-layers" / (name + ".png")
        if prior.exists():
            with Image.open(prior) as old:
                views.append((title + " redraw", old.convert("RGB")))
        for label, image in views:
            full.append((label, encoded(image)))
            details.append((label, encoded(faces(image))))
    note = (
        "Disc shows the original pixels. Redraw is the previous hand-drawn study."
        if len(full) == 6
        else "Disc shows the original pixels."
    )
    cel_study.gallery(out, "e001_05a · f048_02a", full, note)
    cel_study.gallery(close, "Face comparison", details, note)


if __name__ == "__main__":
    build(Path("build/native/hd"))
