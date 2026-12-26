"""Portions of the status cutouts absent from the larger conversation drawings."""

import io
import subprocess
from xml.etree import ElementTree as ET

from PIL import Image


def path(parent, d, fill, **attrs):
    ET.SubElement(parent, "path", d=d, fill=fill, **attrs)


def foot(parent):
    # Left leg in status-sheet coordinates. The conversation ends just
    # above the claws. Draw the whole ankle to avoid a join across the toes.
    g = ET.SubElement(
        parent, "g", **{"stroke-linejoin": "round", "stroke-linecap": "round"}
    )
    ink = "#1a1414"
    path(
        g,
        """M52.5 308 H65.5 V319 Q65.5 321 62 324 Q56 330 52 341
        H24 Q23 337 19 335 L14 338 Q14 334 18.5 330
        Q22 324 27 322.6 C41 318 52.5 318 52.5 308 Z""",
        "#696c5a",
        stroke=ink,
        **{"stroke-width": "1.1"},
    )
    path(
        g,
        """M61 308 H65 V319 Q65 321 61.6 324 Q55.6 330 51.5 341 H48
        Q56 329 58.6 320 Q62 315 61 308 Z""",
        "#4e4f48",
    )
    path(
        g,
        """M20 330 Q25 324 41 323 Q29 329 24 338 L19 334 Z
        M29 341 Q39 329 50 328 Q46 334 43 341 Z""",
        "#4e4f48",
    )
    path(
        g,
        """M20 334 Q25 327 35 326 Q25 331 23 336 Z
        M33 341 Q43 331 48 330 Q40 336 38 341 Z""",
        "#37362d",
    )
    path(
        g,
        """M19 330 Q13.6 334 14 338 Q16.5 335 20.4 334.3 Q20.4 331 19 330 Z""",
        "#ebe7d6",
        stroke=ink,
        **{"stroke-width": ".9"},
    )
    path(
        g,
        """M57 309 Q59 315 54 321 M22 332 Q27 326 38 324
        M26 335 Q31 328 41 322 M30 341 Q40 330 48.8 328.6
        M49 329 Q45 334 42 341 M53 311 Q55 311 57 313
        M51 315 Q52 316 53 319 M47 317 Q48 319 49 322
        M41 319 Q42 321 43 324 M33 322 L34 323 M29 323 L30 325
        M35 326 Q38 327 39 330 M49 330 Q52 330 53 332 M44 337 L47 339""",
        "none",
        stroke="#2f2b27",
        **{"stroke-width": ".75"},
    )
    path(
        g,
        """M53.5 310 Q55 310 57 312 M52 314 Q52 315 54 318 M48 317 Q48 318 50 321
        M42 319 Q42 320 44 323 M30 323 L31 324 M35 325 Q38 326 40 329
        M50 329 Q52 329 54 331""",
        "none",
        stroke="#abab90",
        **{"stroke-width": ".65"},
    )


def complete(name, original, art):
    if name not in ("stface13", "stface16"):
        return art
    if original.size != (180, 340) or art.size != (720, 1360):
        raise ValueError("unexpected status sheet")
    svg = ET.Element(
        "svg",
        xmlns="http://www.w3.org/2000/svg",
        width="720",
        height="1360",
        viewBox="0 0 180 340",
    )
    # Unlike the talking figures, both status sheets have solid dark
    # interiors. Keep this backing inside the figure's outer contour.
    if name == "stface13":
        color = "#" + bytes(original.getpixel((48, 290))[:3]).hex()
        path(svg, "M32 232 H157 V340 H32 Z", color)
    else:
        path(svg, "M60 280 H126 V320 L143 340 H43 L60 320 Z", "#000")
        foot(svg)
        foot(ET.SubElement(svg, "g", transform="translate(186 0) scale(-1 1)"))
    png = subprocess.check_output(["rsvg-convert"], input=ET.tostring(svg))
    base = Image.open(io.BytesIO(png)).convert("RGBA")
    if name == "stface16":
        # Blend through two rows at the ankles, before the old drawing ends.
        art = art.copy()
        art.paste((0, 0, 0, 0), (0, 310 * 4, art.width, art.height))
        for y in range(8):
            row = 308 * 4 + y
            strip = art.crop((0, row, art.width, row + 1))
            strip.putalpha(strip.getchannel("A").point(lambda a, y=y: a * (8 - y) / 8))
            art.paste(strip, (0, row))
    base.alpha_composite(art)
    return base
