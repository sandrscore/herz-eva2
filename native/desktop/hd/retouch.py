"""Redraw small parts of an enlarged face where every upscaler invents a wrong shape.

The outlines are drawn by hand over the disc's pixels and measured in them, so they stay editable.
"""

import numpy as np
from PIL import Image, ImageDraw, ImageFilter

FINE = 8  # Outlines are filled this much larger than the art, then averaged down.
SKIN = 254, 223, 198
SHADOW = 229, 150, 111
CREASE = 58, 42, 40
BROW = 28, 25, 28
NOSTRIL = 16, 14, 18
REI_SKIN = 254, 244, 222
REI_MOUTH = 92, 70, 63
MISATO_SHADOW = 228, 163, 117
CLEARED = SKIN, REI_SKIN, MISATO_SHADOW  # Laid over the upscaler's shapes with a soft edge

# Each face: (color, outline) from back to front, then the eyelids that stay in front of them all.
# An outline runs smoothly through its points; "!" marks a corner.
SHAPES = {
    "plate01": (  # Shinji
        [
            # Clear the upscaler's shapes away
            (SKIN, "45.9,7.2! 60.6,7.2! 61.4,10 60.6,14.8 57.5,15.6 45.9,12.6!"),
            (SKIN, "70.4,8! 72,7! 87.4,6.8! 87.4,11.5! 76.5,14 74,15.6 71.6,14.5"),
            (SKIN, "57.5,23.5! 70.8,23.5! 70.8,40.4! 57.5,40.4!"),
            (SHADOW, "36.5,9.4! 38,9.6! 38.3,10.4 37.9,11.6! 36.3,11.6!"),
            # Shadows under the brows, and the creases above the eyelids
            (SHADOW, "49,8.6! 52,7.75 55.6,8.1 58.4,9.2 59.7,11 59.4,12.8 58,14.7! 56.2,13 54,11.8 51.6,10.2"),
            (CREASE, "51.4,9.25! 53.9,9.65 56,10.75 57.5,12.8! 55.5,11.15 53.7,10.2"),
            (SHADOW, "82.4,8.1! 80,9.4 78.6,10.6 77.2,12.2 75.6,13.2 74.1,14.8! 72.7,12.7 71.7,10.4 72.9,8.9 75.4,7.8 78.6,7.6"),
            (CREASE, "79,9.9! 77,9.45 75.1,10.25 73.9,11.3 73.3,12.6! 75.3,11 77,10.2"),
            # Brows
            (BROW, "39,9.1! 42,8.05 45,6.6 49,5.85 53.4,5.8 57.6,6.75 60.3,8.6! 57.2,7.4 53.6,7.15 50,7.2 46,7.75 42.2,8.6 39,9.4!"),
            (BROW, "70.8,8.2! 73.4,6.8 76,5.75 79.2,5.45 83,5.45 87,6.1 91,7.15 95,9.7! 91,7.7 87,7.2 83,6.8 79,6.7 75.8,7 73,7.8"),
            # Nose
            (SHADOW, "66.2,24.4! 66,29! 65.95,36.35! 69.4,36.5! 68.1,38.2 65.9,39.9! 60.2,34.1!"),
            (NOSTRIL, "66,29! 65.95,36.9! 64,35.2 63.4,33.8 64.1,31.9"),
        ],
        [
            "44,13.4! 46,11.5 49,10.9 52,10.8 54.4,11.4 55.6,12.8 56.4,14.9 56.4,16! 44,16!",
            "75.6,15! 76.4,12.4 77.4,10.8 81,10.1 85,10.6 88,12.4! 88,16! 75.6,16!",
        ],
    ),
    "plate03": (  # Rei: the mouth, with its gap
        [
            (REI_SKIN, "61,38.8! 76,38.8! 76,44! 61,44!"),
            (REI_MOUTH, "62.3,41.4! 64,41.05 66,41.05 68.3,41.35! 68.3,41.6! 66,41.9 64,41.9 62.3,41.65!"),
            (REI_MOUTH, "68.7,41.35! 71,41.05 73,41.05 74.8,41.4! 74.8,41.65! 73,41.9 71,41.9 68.7,41.6!"),
        ],
        [],
    ),
    "plate04": (  # Misato: the crease above the right eye
        [
            (MISATO_SHADOW, "72.8,12.6 72.9,11 74.8,9.5 76.6,9 78.6,9.3 78.5,10.5 76.4,11.4 74.2,13"),
            (CREASE, "77.7,8.8! 76.1,9.6 74.6,10.9 73.4,12.6! 75,11.2 76.5,10.1"),
        ],
        [],
    ),
}


def outline(text):
    """Points along an outline: a Catmull-Rom curve, broken at the corners."""
    marks = text.split()
    points = np.array([[float(v) for v in m.rstrip("!").split(",")] for m in marks])
    corner = [m.endswith("!") for m in marks]
    t = np.linspace(0, 1, 16, endpoint=False)[:, None]
    result = []
    for i in range(len(points)):
        j = (i + 1) % len(points)
        a, b = points[i], points[j]
        into = b - a if corner[i] else (b - points[i - 1]) / 2
        out = b - a if corner[j] else (points[(j + 1) % len(points)] - a) / 2
        result.append(
            (2 * t**3 - 3 * t**2 + 1) * a
            + (t**3 - 2 * t**2 + t) * into
            + (3 * t**2 - 2 * t**3) * b
            + (t**3 - t**2) * out
        )
    return np.concatenate(result)


def coverage(text, size, scale):
    mask = Image.new("L", (size[0] * FINE, size[1] * FINE))
    points = outline(text) * scale * FINE - 0.5
    ImageDraw.Draw(mask).polygon([tuple(p) for p in points], fill=255)
    return mask.reduce(FINE)


def retouch(art, name, scale):
    if name not in SHAPES:
        return art
    shapes, lids = SHAPES[name]
    result = art.convert("RGB")
    for color, text in shapes:
        mask = coverage(text, art.size, scale)
        if color in CLEARED:
            mask = mask.filter(ImageFilter.GaussianBlur(1))
        result.paste(color, mask=mask)
    # The eyelids go back in front. Their soft edge darkens what is behind it, and the whole eye
    # returns below the first solid dark.
    source = np.asarray(art.convert("RGB")).astype(float)
    solid = ((90 - source.mean(2)) / 50).clip(0, 1)
    for text in lids:
        inside = np.asarray(coverage(text, art.size, scale))[..., None] / 255
        eye = np.maximum.accumulate(solid[..., None] * inside, axis=0) * inside
        behind = np.asarray(result).astype(float)
        edge = behind * (1 + inside * ((source / SKIN).clip(0, 1) - 1))
        result = Image.fromarray((source * eye + edge * (1 - eye)).round().astype("uint8"))
    result = result.convert("RGBA")
    result.putalpha(art.convert("RGBA").getchannel("A"))
    return result
