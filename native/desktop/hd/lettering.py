"""Place type using measured ink boxes, independent of the rasterizer's font fallback."""

import subprocess
from functools import lru_cache
from xml.etree import ElementTree as ET

from fontTools.pens.boundsPen import BoundsPen
from fontTools.pens.svgPathPen import SVGPathPen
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
def outline(char, family, style):
    font = face(family, style)
    glyphs = font.getGlyphSet()
    key = font.getBestCmap().get(ord(char))
    if not key:
        raise ValueError(f"no {char} in {family}")
    glyph = glyphs[key]
    bounds = BoundsPen(glyphs)
    commands = SVGPathPen(glyphs)
    glyph.draw(bounds)
    glyph.draw(commands)
    return commands.getCommands(), bounds.bounds, glyph.width


def lettering(parent, text, box, color, family="DejaVu Sans", style="Bold", tracking=0):
    """Fit one line by its vector extents. Tracking is in thousandths of an em."""
    glyphs = []
    pen = 0
    spacing = face(family, style)["head"].unitsPerEm * tracking / 1000
    for c in text:
        path, bounds, advance = outline(c, family, style)
        if bounds:
            glyphs.append((pen, path, bounds))
        pen += advance + spacing
    left = min(x + b[0] for x, _, b in glyphs)
    right = max(x + b[2] for x, _, b in glyphs)
    top = max(b[3] for _, _, b in glyphs)
    bottom = min(b[1] for _, _, b in glyphs)
    x, y, w, h = box
    sx, sy = w / (right - left), h / (top - bottom)
    line = ET.SubElement(
        parent,
        "g",
        fill=color,
        transform=f"translate({x} {y}) scale({sx:.9f} {-sy:.9f}) translate({-left} {-top})",
    )
    ET.SubElement(line, "title").text = text
    for offset, path, _ in glyphs:
        ET.SubElement(line, "path", d=path, transform=f"translate({offset} 0)")
    return line
