"""Place type using measured ink boxes, independent of the rasterizer's font fallback."""

import subprocess
from functools import lru_cache
from xml.etree import ElementTree as ET

from fontTools.pens.boundsPen import BoundsPen
from fontTools.pens.svgPathPen import SVGPathPen
from fontTools.pens.transformPen import TransformPen
from fontTools.ttLib import TTFont


@lru_cache(maxsize=12)
def face(family, style):
    match = subprocess.check_output(
        ["fc-match", "-f", "%{family[0]}\n%{file}\n%{index}", family + ":style=" + style], text=True
    )
    actual, path, index = match.splitlines()
    font = TTFont(path, fontNumber=int(index), lazy=True)
    families = {r.toUnicode() for r in font["name"].names if r.nameID in (1, 16)}
    if family not in families:
        raise ValueError(f"expected {family} {style}, fontconfig selected {actual}")
    return font


@lru_cache(maxsize=4096)
def outline(char, family, style, slant=0):
    font = face(family, style)
    glyphs = font.getGlyphSet()
    key = font.getBestCmap().get(ord(char))
    if not key:
        raise ValueError(f"no {char} in {family}")
    glyph = glyphs[key]
    bounds = BoundsPen(glyphs)
    commands = SVGPathPen(glyphs)
    for pen in (bounds, commands):
        glyph.draw(TransformPen(pen, (1, 0, slant, 1, 0, 0)))
    return commands.getCommands(), bounds.bounds, glyph.width


def lettering(parent, text, box, color, family="DejaVu Sans", style="Bold", tracking=0, slant=0, pitch=0, outlined=None):
    """Fit one line by its vector extents. Tracking is in thousandths of an em.
    Slant is the shift to the right per unit of height, before fitting. With a pitch, also in
    thousandths of an em, each letter gets the same room and the widest ones are squeezed
    into it. An outline is a color and a width in the parent's units."""
    glyphs = []
    pen = 0
    spacing = face(family, style)["head"].unitsPerEm * tracking / 1000
    for c in text:
        path, bounds, advance = outline(c, family, style, slant)
        cell = face(family, style)["head"].unitsPerEm * pitch / 1000 or advance
        squeeze = min(1, cell / advance) if advance else 1
        if bounds:
            glyphs.append((pen + (cell - advance * squeeze) / 2, squeeze, path, bounds))
        pen += cell + spacing
    left = min(x + b[0] * k for x, k, _, b in glyphs)
    right = max(x + b[2] * k for x, k, _, b in glyphs)
    top = max(b[3] for *_, b in glyphs)
    bottom = min(b[1] for *_, b in glyphs)
    x, y, w, h = box
    sx, sy = w / (right - left), h / (top - bottom)
    line = ET.SubElement(
        parent,
        "g",
        fill=color,
        transform=f"translate({x} {y}) scale({sx:.9f} {-sy:.9f}) translate({-left} {-top})",
    )
    ET.SubElement(line, "title").text = text
    if outlined:
        color, width = outlined
        line.set("stroke", color)
        line.set("stroke-width", f"{width / (sx * sy) ** 0.5:.3f}")
        line.set("paint-order", "stroke")
    for offset, squeeze, path, _ in glyphs:
        place = f"translate({offset} 0)" + (f" scale({squeeze:.6f} 1)" if squeeze < 1 else "")
        ET.SubElement(line, "path", d=path, transform=place)
    return line
