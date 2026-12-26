"""Shop window lettering. Read only the parts that can be verified on the disc."""

import base64
import io
from xml.etree import ElementTree as ET

from lettering import lettering

SHOP = "0002eca3e2fe98a0a43fa43d7f6dc92dc74704df4e3813900cabd9f697a46ee2"


def rect(g, x, y, w, h, fill, rx=0):
    ET.SubElement(
        g,
        "rect",
        x=str(x),
        y=str(y),
        width=str(w),
        height=str(h),
        fill=fill,
        rx=str(rx),
    )


def fragment(svg, image, box, scale=1):
    # Preserve the reference itself in the SVG, without guessing the copy
    # on the smaller notices or inventing strokes in the orange logotype.
    x, y, right, bottom = box
    buf = io.BytesIO()
    image.crop(tuple(x * scale for x in box)).save(buf, format="PNG")
    href = "data:image/png;base64," + base64.b64encode(buf.getvalue()).decode()
    ET.SubElement(
        svg,
        "image",
        x=str(x),
        y=str(y),
        width=str(right - x),
        height=str(bottom - y),
        **{
            "{http://www.w3.org/1999/xlink}href": href,
            "image-rendering": "optimizeSpeed",
        },
    )


def shop(image, surrounding=None):
    if image.size != (128, 128):
        raise ValueError("unexpected window signs")
    svg = ET.Element(
        "svg",
        xmlns="http://www.w3.org/2000/svg",
        width="512",
        height="512",
        viewBox="0 0 128 128",
    )

    def sample(x, y):
        return "#" + bytes(image.getpixel((x, y))[:3]).hex()

    gothic = "Noto Sans CJK JP"
    white = sample(13, 4)
    lettering(svg, "年中無休", (10, 3, 60, 14), white, gothic, "Black", tracking=45)
    lettering(svg, "24", (2, 22, 14, 12), white, "Noto Sans", "Black")
    lettering(svg, "時間営業", (17, 21, 59, 14), white, gothic, "Black", tracking=40)

    # The age notice is stored sideways and shares a boundary with the hours.
    cream, blue, red = sample(81, 17), sample(85, 5), sample(93, 17)
    g = ET.SubElement(svg, "g", transform="translate(128 0) rotate(90)")
    rect(g, 0, 0, 37, 47, cream)
    rect(g, 2, 2, 33, 41, blue)
    lettering(g, "UNDER", (4, 3, 29, 8), cream, "DejaVu Sans", "Bold", tracking=30)
    ET.SubElement(
        g,
        "circle",
        cx="18.5",
        cy="25.5",
        r="10",
        fill="none",
        stroke=red,
        **{"stroke-width": "3"},
    )
    ET.SubElement(
        g, "path", d="M11.5 32.5 L25.5 18.5", stroke=red, **{"stroke-width": "3"}
    )
    lettering(g, "20", (9, 18, 19, 14), cream, "DejaVu Sans", "Bold", slant=0.15)
    fragment(svg, image, (85, 4, 90, 33))

    rect(svg, 0, 37, 62, 65, cream)
    rect(svg, 2, 39, 58, 61, sample(3, 44), 2.4)
    lettering(svg, "募集", (8, 42, 45, 16), cream, gothic, "Bold")
    lettering(svg, "パート", (6, 59, 34, 10.5), cream, gothic, "Bold")
    lettering(svg, "さん", (41, 65, 17, 6), cream, gothic, "Bold")
    fragment(svg, image, (5, 71, 58, 83))
    fragment(svg, image, (6, 83, 25, 92))
    lettering(svg, "800", (26, 84, 21, 7), cream, "DejaVu Sans", "Bold", tracking=30)
    fragment(svg, image, (48, 83, 59, 92))
    rect(svg, 9, 93, 44, 4, cream)
    # Retain adjacent panels without resampling when a map pass exists.
    if surrounding is not None and surrounding.size != (512, 512):
        raise ValueError("unexpected surrounding sheet dimensions")
    for box in [(62, 37, 128, 102), (0, 102, 128, 128)]:
        if surrounding is None:
            fragment(svg, image, box)
        else:
            fragment(svg, surrounding, box, 4)
    g = ET.SubElement(svg, "g", transform="translate(10 103) rotate(90)")
    rect(g, 0, 0, 24, 9, sample(1, 112))
    ET.SubElement(
        g, "path", d="M.6 4.5 L4.1 .8 V3 H7 V6 H4.1 V8.2 Z", fill=sample(5, 106)
    )
    lettering(
        g, "AUTO", (8, 2, 15, 5), sample(4, 120), "DejaVu Sans", "Bold", tracking=45
    )
    return svg
