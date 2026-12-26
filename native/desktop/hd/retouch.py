"""Redraw small parts of an enlarged face where every upscaler invents a wrong shape.

The outlines are drawn by hand over the disc's pixels and measured in them, so they stay editable.
"""

import math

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
REI_LIGHT = 253, 246, 229  # Status portrait
REI_SHADOW = 203, 182, 157
MISATO_SHADOW = 228, 163, 117
TOJI_SKIN = 220, 183, 154
TOJI_SHADOW = 172, 113, 83
MAYA_SHADOW = 244, 163, 114
MAYA_LINE = 38, 22, 20
HIKARI_SKIN = 254, 233, 214
KENSUKE_SKIN = 254, 222, 200
FRECKLE = 150, 125, 110
KAJI_SHADOW = 229, 160, 119
CLEARED = SKIN, REI_SKIN, REI_LIGHT, KAJI_SHADOW, MISATO_SHADOW, TOJI_SKIN, MAYA_SHADOW, HIKARI_SKIN, KENSUKE_SKIN  # Laid over the upscaler's shapes with a soft edge


def freckles(*centers):
    ring = [(math.cos(i * math.pi / 4) / 2, math.sin(i * math.pi / 4) / 2) for i in range(8)]
    return [(FRECKLE, " ".join(f"{x + a:.3f},{y + b:.3f}" for a, b in ring)) for x, y in centers]


# Pictures that show a face drawn below at another size and place: its name, scale, x and y.
PLACED = {
    "plate24": ("plate07", 1, -1, 0),
    "stface12": ("plate23", 0.902, 32, 53.05),
    "stface13": ("plate07", 0.893, 34.81, 50.85),
    "stface14": ("plate25", 0.898, 31.1, 52.1),
}
# The skin of the status portraits, less that of the plates
TINT = -3, 1, -3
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
    "stface03": (  # Rei: below the right eye, and the nose. The disc has white halos around them.
        [
            (REI_LIGHT, "96.8,69.8! 99.3,70.3 101.4,72.6 103.5,74.2! 103.5,76.5! 96.8,76.5!"),
            (REI_LIGHT, "84.8,76.6! 95.6,76.6! 95.6,91.3! 84.8,91.3!"),
            (REI_SHADOW, "90.6,77.2! 90.95,80! 91,87.9! 94,87.5! 92.8,89.2 91.5,90.1! 86.1,85.9! 88.2,81.6"),
            (NOSTRIL, "90.7,80! 91.05,87.9! 89.6,86.7 88.6,85.2 89.2,83.2 90,81.6"),
        ],
        [],
    ),
    "stface11": (  # Kaji: the creases above the eyes, traced from the larger plate, and a loose strand
        [
            (KAJI_SHADOW, "73.4,56.9! 74.2,55.6 77,55.1 80.5,55.3 82.3,56.6 82,58.4! 80.2,57.5 78.8,56.8 77.3,56.9 75.8,57.5 73.6,57.8!"),
            (CREASE, "73.6,56.6! 76,56.3 78.5,55.75 80,56 81.3,56.75! 80,56.4 78.5,56.25 76,56.75 73.6,57!"),
            (KAJI_SHADOW, "97.3,56.5! 98.5,55 100.5,54.5 102.6,54.5! 103.2,55.6 104,56.4 105.6,57.3 106.4,58! 104,57.4 102,56.8 100.2,56.6 98.6,57 97.6,57.6!"),
            (BROW, "102.8,53.8! 104,53.8! 104.7,55.3 106.6,57.2! 104.6,56.4 103.4,55.2"),
            (CREASE, "97.4,56.6! 98.6,55.6 100.2,54.95 101.6,55.15 103,55.7 105,56.5! 103,56.1 101.5,55.6 100.2,55.4 98.8,55.9"),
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
    "plate07": (  # Toji: nose
        [
            (TOJI_SKIN, "59.5,22.5! 71,22.5! 71,41.2! 59.5,41.2!"),
            (TOJI_SHADOW, "66.2,23.6! 66.45,26! 66.45,36.2! 69.7,36.1! 68.6,38.2 66.4,40! 60.9,35.9! 63.4,29.6"),
            (NOSTRIL, "66.4,25.6! 66.45,36.9! 64.4,35.7 63.7,34.6 64.4,32.2 65.5,29.2"),
        ],
        [],
    ),
    "plate19": (  # Maya: the crease above the left eye, and the end of the brow
        [
            (MAYA_SHADOW, "56.2,8! 57.4,8.7 59.2,9.4 61,9.9 61.8,10.8 61.2,12.1 60.3,13.1 59,14.2 57.6,14.7! 57.2,13.2 56.4,11.8 55.4,10.8! 55.7,9.6"),
            (MAYA_LINE, "56.4,7! 58.2,7.35 59.6,8.2 60.6,9.2 61.5,10.6! 60.1,9.45 58.8,8.7 57.6,8.2 56.4,7.8!"),
            (MAYA_LINE, "54.6,8.4! 55.4,8.6! 56.2,9.75 57.5,10.9 58.7,12.6! 57.1,11.4 55.7,10.2 54.6,9.2!"),
        ],
        [],
    ),
    "plate23": (  # Hikari: freckles
        [
            (HIKARI_SKIN, "44,25! 56.2,25! 56.2,34.4! 48.4,34.4! 44,29!"),
            (HIKARI_SKIN, "77,24.4! 88,24.4! 88,28! 84.4,35! 79.5,35! 77,29!"),
            *freckles((46, 27), (54, 26.9), (50.5, 32.15), (79, 26.1), (86.2, 26.3), (81.9, 32.9)),
        ],
        [],
    ),
    "plate25": (  # Kensuke: freckles
        [
            (KENSUKE_SKIN, "45.4,24.8! 48.6,24.8! 48.6,26.9! 46.9,26.4! 45.4,25.6!"),
            (KENSUKE_SKIN, "52,24.8! 55.4,24.8! 54.4,26! 53,26.8! 52,27!"),
            (KENSUKE_SKIN, "77.2,24.8! 80.2,24.8! 80.2,27! 78.4,26.9! 77.2,26.2!"),
            (KENSUKE_SKIN, "84,24.8! 86.4,24.8! 85.6,25.8! 84.4,26.7! 84,26.8!"),
            (KENSUKE_SKIN, "46.8,31.5! 51,31.5! 51,35! 46.8,35!"),
            (KENSUKE_SKIN, "81,31.5! 85.2,31.5! 85.2,35! 81,35!"),
            *freckles((46.4, 25.7), (53.7, 25.9), (78.5, 26), (85.1, 25.8), (49, 33), (83.1, 33.1)),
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


def coverage(text, size, scale, place=(1, 0, 0)):
    mask = Image.new("L", (size[0] * FINE, size[1] * FINE))
    points = (outline(text) * place[0] + place[1:]) * scale * FINE - 0.5
    ImageDraw.Draw(mask).polygon([tuple(p) for p in points], fill=255)
    return mask.reduce(FINE)


def retouch(art, name, scale):
    tint = TINT if name.startswith("stface") and name in PLACED else (0, 0, 0)
    name, *place = PLACED.get(name, (name, 1, 0, 0))
    if name not in SHAPES:
        return art
    shapes, lids = SHAPES[name]
    result = art.convert("RGB")
    for color, text in shapes:
        mask = coverage(text, art.size, scale, place)
        if color in CLEARED:
            mask = mask.filter(ImageFilter.GaussianBlur(1))
            color = tuple(c + t for c, t in zip(color, tint, strict=True))
        result.paste(color, mask=mask)
    # The eyelids go back in front. Their soft edge darkens what is behind it, and the whole eye
    # returns below the first solid dark.
    source = np.asarray(art.convert("RGB")).astype(float)
    solid = ((90 - source.mean(2)) / 50).clip(0, 1)
    for text in lids:
        inside = np.asarray(coverage(text, art.size, scale, place))[..., None] / 255
        eye = np.maximum.accumulate(solid[..., None] * inside, axis=0) * inside
        behind = np.asarray(result).astype(float)
        edge = behind * (1 + inside * ((source / SKIN).clip(0, 1) - 1))
        result = Image.fromarray((source * eye + edge * (1 - eye)).round().astype("uint8"))
    result = result.convert("RGBA")
    result.putalpha(art.convert("RGBA").getchannel("A"))
    return result
