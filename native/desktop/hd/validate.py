"""Report layout and palette diagnostics, never an artistic pass/fail score."""

from PIL import Image


def bounds(alpha, scale):
    box = alpha.point(lambda a: 255 if a >= 128 else 0).getbbox()
    return [v / scale for v in box] if box else None


def fringe(alpha):
    """Thin isolated rows or columns along an edge may belong to a nearby label."""
    edges = []
    for a, names in [
        (alpha, ("top", "bottom")),
        (alpha.transpose(Image.Transpose.TRANSPOSE), ("left", "right")),
    ]:
        for name, first in zip(names, (True, False)):
            lines = range(min(12, a.height))
            maxima = (
                [a.crop((0, y, a.width, y + 1)).getextrema()[1] for y in lines]
                if first
                else [a.crop((0, a.height - y - 1, a.width, a.height - y)).getextrema()[1] for y in lines]
            )
            on = next((i for i, v in enumerate(maxima) if v >= 128), None)
            if (
                on is not None
                and on <= 5
                and any(max(maxima[i : i + 2]) < 16 for i in range(on + 1, min(on + 4, len(maxima) - 1)))
            ):
                edges.append(name)
    return edges


def describe(row, original, hd):
    w, h = row["size"]
    scale = hd.width // w
    if not (2 <= scale <= 4 and hd.size == (w * scale, h * scale) and max(w, h) <= 1024):
        raise ValueError("expected uniform 2x, 3x or 4x")
    original = original.convert("RGBA")
    hd = hd.convert("RGBA")
    a, b = original.getchannel("A"), hd.getchannel("A")
    checks = []
    # On conversation sheets the final tuple is two placement points,
    # not a texture region. Mouth and eye widths and heights are inclusive.
    cells = row["cells"]
    facial = row.get("archive", "").startswith("FACE/") and row.get("member", "").endswith("_2.zpt") and len(cells) == 8
    if facial:
        cells = [cells[0]] + [[*c[:5], c[5]+1, c[6]+1] for c in cells[1:7]]
    for number, name, i, x, y, cw, ch in cells or [[-1, "full", 0, 0, 0, w, h]]:
        box = x, y, x + cw, y + ch
        if cw <= 0 or ch <= 0 or x < 0 or y < 0 or x + cw > w or y + ch > h:
            checks.append({"cell": [number, name, i], "warning": "outside source image"})
            continue
        src, dst = a.crop(box), b.crop(tuple(v * scale for v in box))
        before, after = bounds(src, 1), bounds(dst, scale)
        flags = []
        if bool(src.getbbox()) != bool(dst.getbbox()):
            flags.append("empty cell changed")
        if before and after and max(abs(u - v) for u, v in zip(before, after)) > 1:
            flags.append("ink moved more than one source pixel")
        if min(cw, ch) >= 8:
            flags.extend(f"isolated {side} edge" for side in fringe(dst))
        checks.append({"cell": [number, name, i], "native": before, "hd": after, "flags": flags})

    def dominant(image):
        colors = image.getcolors(maxcolors=65536)
        if colors is None:
            return None
        return max(((count, c[:3]) for count, c in colors if c[3] == 255), default=(0, None))[1]

    return {"scale": scale, "native_color": dominant(original), "hd_color": dominant(hd), "cells": checks}
