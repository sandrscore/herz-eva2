"""Projected emergency display. All coordinates are in the flat sign plane."""

import io
import subprocess
from xml.etree import ElementTree as ET

import numpy as np
from PIL import Image
from scipy.ndimage import gaussian_filter, map_coordinates

# Calibrated from the line centres on b006_03a. One repeat is 168 by 98.
PLANE = [
    [1.075586, -0.0121014, 117.3853],
    [0.145239, 0.997772, 66.0849],
    [0.000497143, 0.000146035, 1],
]
LETTERS = {
    "E": "M0 0 H7.15 V2.65 H2.6 V6.45 H6.8 V9 H2.6 V13.35 H7.2 V16 H0 Z",
    "M": "M0 16 V0 H3.3 L4.76 10.55 L6.25 0 H9.55 V16 H7.42 V4.78 L5.75 16 H3.77 L2.12 4.78 V16 Z",
    "R": """M0 16 V0 H3.46 Q8 0 8 4.94 Q8 8.37 5.8 9.43 L8.36 16 H5.48 L3.29 10 H2.62 V16 Z
    M2.62 2.58 V7.41 H3.5 Q5.31 7.41 5.31 4.94 Q5.31 2.58 3.45 2.58 Z""",
    "G": """M8.54 4.72 L6.02 5.16 Q5.85 2.34 4.52 2.34 C2.88 2.34 2.67 5.5 2.67 8.04
    Q2.67 13.65 4.68 13.65 Q5.5 13.65 6.05 13.07 V10.07 H4.54 V7.62 H8.64 V14.3
    Q6.9 16.21 4.51 16.21 Q0 16.21 0 8 Q0 -.21 4.52 -.21 Q8.05 -.21 8.54 4.72 Z""",
    "N": "M0 16 V0 H2.46 L6 9.84 V0 H8.43 V16 H5.91 L2.42 6.3 V16 Z",
    "C": """M8.47 4.6 L5.96 5.41 Q5.7 2.33 4.5 2.33 Q2.68 2.33 2.68 8
    Q2.68 13.63 4.5 13.63 Q5.71 13.63 6.05 10.27 L8.56 11.11 Q7.97 16.22 4.45 16.22
    Q0 16.22 0 8 Q0 -.22 4.45 -.22 Q7.78 -.22 8.47 4.6 Z""",
    "Y": "M0 0 H2.8 L4.72 6.85 L6.65 0 H9.41 L6.02 9.64 V16 H3.39 V9.64 Z",
}
OFFSETS = [-41.15, -32.7, -22.22, -13.24, -4.0, 6.09, 14.93, 24.26, 33.4]


def master():
    svg = ET.Element(
        "svg",
        xmlns="http://www.w3.org/2000/svg",
        viewBox="-84 -49 168 98",
        width="2016",
        height="1176",
        fill="white",
    )
    # Draw adjoining sides once. The top and bottom edges meet on the tile boundary.
    ET.SubElement(
        svg,
        "path",
        d="M-84 0 H-56 L-28 -49 H28 L56 0 H84 M-56 0 L-28 49 H28 L56 0",
        fill="none",
        stroke="white",
        **{"stroke-width": "5.12"},
    )
    for x, y in ((0, 0), (-84, 49), (-84, -49), (84, 49), (84, -49)):
        g = ET.SubElement(svg, "g", transform=f"translate({x} {y})")
        ET.SubElement(
            g,
            "path",
            transform="translate(.5 -.4)",
            d="M0 -34 L11.3 -17 H-11.3 Z M0 34 L11.3 17 H-11.3 Z",
        )
        for c, offset in zip("EMERGENCY", OFFSETS, strict=True):
            ET.SubElement(
                g,
                "path",
                d=LETTERS[c],
                transform=f"translate({offset} -7.57)",
                **{"fill-rule": "evenodd"},
            )
    return svg


def render(source, scale):
    """source is the disc's picture as an array. Returns the new one."""
    tile = Image.open(
        io.BytesIO(subprocess.check_output(["rsvg-convert"], input=ET.tostring(master())))
    ).getchannel("A")
    tile = np.asarray(tile, dtype=np.float32) / 255
    inv = np.linalg.inv(PLANE)
    h, w = source.shape[:2]
    # Integrate over each output pixel with four subpixel samples.
    mask = np.zeros((h * scale, w * scale), np.float32)
    for dy in [0.25, 0.75]:
        for dx in [0.25, 0.75]:
            y, x = np.ogrid[: h * scale, : w * scale]
            x, y = (x + dx) / scale, (y + dy) / scale
            u, v, t = (a * x + b * y + c for a, b, c in inv)
            mask += 0.25 * map_coordinates(
                tile,
                [(v / t + 49) * 12 - 0.5, (u / t + 84) * 12 - 0.5],
                order=1,
                mode="grid-wrap",
            )
    # The glow grows towards the distant end. Fit the mix of direct light
    # and two diffusion radii to the red channel, never to individual strokes.
    layers = [
        mask,
        gaussian_filter(mask, scale * 1.05),
        gaussian_filter(mask, scale * 3.65),
    ]
    target = source[:, :, 0]
    small = np.stack([l.reshape(h, scale, w, scale).mean((1, 3)) for l in layers], 2)
    anchors = np.arange(0, w + 1, 64)
    gains = []
    for x in anchors:
        zone = slice(max(0, x - 56), x + 56)
        gains.append(
            np.linalg.lstsq(
                small[:, zone].reshape(-1, 3), (target[:, zone] - 5).ravel(), rcond=None
            )[0]
        )
    gains = np.asarray(gains)
    # Draw the near end sharper than the disc could, and leave the far end out of focus.
    crisp = np.interp(anchors, [w * 0.25, w * 0.8], [0.68, 0])
    gains[:, 0] += crisp * gains[:, 1]
    gains[:, 1] *= 1 - crisp
    X = (np.arange(w * scale) + 0.5) / scale
    red = 5 + sum(
        layer * np.interp(X, anchors, g)
        for layer, g in zip(layers, np.array(gains).T, strict=True)
    )
    rgb = np.stack(
        [np.clip(red, 5, 254), np.full_like(red, 5), np.full_like(red, 4)], axis=2
    )
    return rgb
