"""Full-frame color separation and vector study for the IM033111 still."""

import argparse
import io
import subprocess
from base64 import b64encode
from pathlib import Path

import numpy as np
import painting
import stills
import tracing
from copies import original
from PIL import Image
from scipy.ndimage import distance_transform_edt, gaussian_filter, gaussian_filter1d
from trace_study import rgb


def separate_glow(disc, soft):
    """Estimate color evidence for segmentation. Only SVG paint reaches the output."""
    pad = 16
    rim = np.pad(disc, ((pad, pad), (pad, pad), (0, 0)), mode="edge")
    y, x = np.fft.fftfreq(len(rim))[:, None], np.fft.rfftfreq(rim.shape[1])
    t = (x * x + y * y) * (2 * np.pi**2)
    response = sum(weight * np.exp(-(sigma**2) * t) for sigma, weight in soft)
    inverse = response / (response**2 + 0.01 * t)
    frequency = np.fft.rfft2(rim, axes=(0, 1))
    estimate = np.fft.irfft2(
        frequency * inverse[..., None], s=rim.shape[:2], axes=(0, 1)
    )
    return estimate[pad:-pad, pad:-pad]


def face():
    # Paints in stacking order. Boxes limit similar blues to where they occur.
    return [
        ("skin", (119, 162, 198), None),
        ("lip", (140, 184, 220), (245, 334, 291, 347)),
        ("shade", (98, 109, 145), None),
        ("deep", (78, 84, 118), (0, 0, 512, 229)),
        ("left", ((28, 36, 54), (34, 82, 128)), (0, 180, 93, 352)),
        ("right", ((28, 36, 54), (34, 82, 128)), (449, 220, 512, 352)),
        ("cloth", (53, 96, 149), (80, 275, 166, 352)),
        ("fold", (40, 76, 127), (383, 280, 447, 352)),
        ("collar", (64, 161, 212), (0, 265, 512, 352)),
        ("hair", (19, 46, 83), (0, 0, 512, 209)),
        ("teal", (38, 65, 96), (0, 0, 512, 165)),
        ("mid", (43, 79, 129), (0, 0, 512, 90)),
        ("blue", (53, 96, 149), (0, 0, 512, 88)),
        ("ink", (41, 28, 42), None),
    ]


def segment(estimate, palette):
    h, w = estimate.shape[:2]
    y, x = np.ogrid[:h, :w]
    colors = []
    costs = []
    for name, color, box in palette:
        if np.ndim(color) == 2:
            start, end = np.asarray(color)
            color = start + (end - start) * np.clip((y[..., None] - 220) / 132, 0, 1)
        colors.append(np.broadcast_to(color, estimate.shape))
        cost = np.sum((estimate - color) ** 2, axis=2)
        if box:
            l, t, r, b = box
            cost[(x < l) | (x >= r) | (y < t) | (y >= b)] = 1e6
        costs.append(cost)
    costs = np.array(costs)
    labels = costs.argmin(0)
    # An antialiased ink edge is frequently nearer to a third paint than either neighbor.
    # Look for the underlying fill over a wider area and project onto its line to ink.
    support = np.array(
        [gaussian_filter((labels == i).astype(float), 2.5) for i in range(len(costs))]
    )
    solid = (costs - 1800 * support).argmin(0)
    clean = np.array(
        [gaussian_filter((solid == i).astype(float), 1.2) for i in range(len(costs))]
    )
    labels = (costs - 1600 * clean).argmin(0)
    near = support[:-1].argmax(0)
    backing = np.array(colors)[near, y, x]
    delta = colors[-1] - backing
    alpha = ((estimate - backing) * delta).sum(2) / (delta**2).sum(2)
    alpha = np.clip(alpha, 0, 1)
    possible = gaussian_filter(support[-1], 3) > 0.019
    alpha[~possible] = 0
    alpha[labels == len(costs) - 1] = np.maximum(alpha[labels == len(costs) - 1], 0.85)
    labels[alpha >= 0.5] = len(costs) - 1
    return labels, alpha


def smooth(ring):
    """Smooth along straight runs. Retain tips and tight bends."""
    center = gaussian_filter1d(ring, 2.7, axis=0, mode="wrap")
    bend = np.linalg.norm(center - ring, axis=1)
    weight = np.clip((1.1 - bend) / 0.55, 0, 1)
    return ring + weight[:, None] * (center - ring)


def vectorize(labels, alpha, palette):
    h, w = labels.shape
    lines = [f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {w} {h}">']
    for i, (name, color, _) in enumerate(palette):
        if np.ndim(color) == 2:
            a, b = ["#" + bytes(c).hex() for c in color]
            lines.append(
                f'<linearGradient id="{name}-sky" gradientUnits="userSpaceOnUse" x1="0" y1="220" x2="0" y2="352">'
                f'<stop stop-color="{a}"/><stop offset="1" stop-color="{b}"/></linearGradient>'
            )
            fill = f"url(#{name}-sky)"
        else:
            fill = "#" + bytes(color).hex()
        if not i:
            lines.append(f'<rect width="{w}" height="{h}" fill="{fill}"/>')
            continue
        # Continue the lower paint under the next stroke so rounded edges cannot leave gaps.
        own = labels == i
        if not own.any():
            continue
        hidden = labels > i
        nearest = distance_transform_edt(
            hidden, return_distances=False, return_indices=True
        )
        mask = own[tuple(nearest)]
        ink = i == len(palette) - 1
        field = gaussian_filter(
            np.pad(alpha if ink else mask.astype(float), 3, mode="edge"),
            0.49 if ink else 1.13,
        )
        rings = [
            p - 3
            for p in tracing.contours(field, 0.46 if ink else 0.5)
            if tracing.area(p) >= 4
        ]
        paths = [
            tracing.curves(smooth(p), tolerance=0.53, long=20, sharp=67) for p in rings
        ]
        lines.append(
            f'<path id="{name}" fill="{fill}" fill-rule="evenodd" d="{" ".join(paths)}"/>'
        )
    return "\n".join(lines + ["</svg>"])


def render(svg, scale, soft):
    png = subprocess.check_output(
        ["rsvg-convert", "-z", str(scale)], input=svg.encode()
    )
    flat = np.array(Image.open(io.BytesIO(png)).convert("RGB"), float)
    return painting.glow3(flat, scale, soft)


def comparison(out, disc, earlier):
    """Keep the same viewport when switching between renders, even while zoomed."""
    views = [("Trace", (out / "face.png").read_bytes())]
    if earlier.exists():
        views.append(("Earlier drawing", earlier.read_bytes()))
    data = io.BytesIO()
    rgb(disc).save(data, "PNG")
    views.extend(
        [("Disc", data.getvalue()), ("Fit error ×6", (out / "error.png").read_bytes())]
    )
    gallery(out, "IM033111", views, "Error shows the difference from the disc at 1×.")


def gallery(out, heading, views, note):
    """Embed registered views and keep the zoomed scroll position when comparing."""
    with Image.open(io.BytesIO(views[0][1])) as first:
        width, height = first.size
    page = [
        f'<!doctype html><meta charset="utf-8"><title>{heading} · Full frame</title>',
        """
<style>
body{margin:0;background:#131720;color:#eef;font:16px system-ui;text-align:center}
header{padding:12px}strong{margin-right:24px}label{display:inline-block;cursor:pointer;padding:8px}
input{accent-color:#8ed5ff}input:checked+label{color:#8ed5ff}
main{overflow:auto;margin:12px auto;height:calc(100vh - 155px);max-width:100vw}
figure{margin:auto;position:relative}
img{position:absolute;inset:0;width:100%;height:100%;opacity:0;image-rendering:pixelated}
p{font-size:14px;color:#bdcadb;margin:6px}
""",
    ]
    page.append(
        f"figure{{width:min(100%,calc((100vh - 170px)*{width}/{height}));aspect-ratio:{width}/{height}}}"
        f"#zoom:checked~main figure{{width:{width}px}}"
    )
    for i in range(len(views)):
        page.append(f"#v{i}:checked~main #img{i}{{opacity:1}}")
    page.append(f"</style><header><strong>{heading}</strong>Full frame</header>")
    for i, (title, _) in enumerate(views):
        page.append(
            f'<input id="v{i}" type="radio" name="view" {"checked" if not i else ""}>'
            f'<label for="v{i}">{title}</label>'
        )
    page.append(
        '<input id="zoom" type="checkbox"><label for="zoom">Full size</label>'
        f"<p>Use the arrow keys after selecting a view. {note}</p>"
        "<main><figure>"
    )
    for i, (title, png) in enumerate(views):
        with Image.open(io.BytesIO(png)) as frame:
            sampling = "auto" if frame.width == width else "pixelated"
        page.append(
            f'<img id="img{i}" alt="{title}" style="image-rendering:{sampling}" '
            f'src="data:image/png;base64,{b64encode(png).decode("ascii")}">'
        )
    page.append("</figure></main>")
    (out / "index.html").write_text("\n".join(page), encoding="utf-8")


def build(folder, edited=None):
    out = folder / "cel-study"
    out.mkdir(exist_ok=True)
    key = next(k for k, n in stills.catalog(folder).items() if n == "IM033111")
    disc = np.asarray(original(folder, key).convert("RGB"), float)
    if edited:
        svg = edited.read_text()
    else:
        palette = face()
        labels, alpha = segment(separate_glow(disc, painting.GLOW), palette)
        svg = vectorize(labels, alpha, palette)
        # A single manual correction at the faint junction of the ear and cheek.
        join = '<path id="cheek" fill="#291c2a" d="M59 197 Q60 199 61 204 L63 205 Q62 199 60 196 Z"/>'
        svg = svg.replace("</svg>", join + "\n</svg>")
        (out / "face.svg").write_text(svg)
    art = render(svg, 4, painting.GLOW)
    if art.shape[:2] != (1408, 2048):
        raise ValueError("Keep the original 512 by 352 SVG canvas")
    rgb(art).save(out / "face.png")
    error = np.abs(render(svg, 1, painting.GLOW) - disc)
    print(f"IM033111 mean absolute RGB error at 1x {error.mean():.2f}/255")
    rgb(error * 6).save(out / "error.png")
    comparison(out, disc, folder / "redraws" / f"IM033111-{key[:8]}.png")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--render", type=Path, help="Render an edited SVG instead of tracing"
    )
    build(Path("build/native/hd"), parser.parse_args().render)
