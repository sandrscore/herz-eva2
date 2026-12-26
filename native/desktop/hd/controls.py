"""Editable system window, button symbols and directional arrows."""

from xml.etree import ElementTree as ET


def rgb(color):
    return "#" + bytes(color[:3]).hex()


def canvas(image, size):
    if image.size != size:
        raise ValueError("unexpected system sheet dimensions")
    w, h = size
    return ET.Element(
        "svg",
        xmlns="http://www.w3.org/2000/svg",
        width=str(4 * w),
        height=str(4 * h),
        viewBox=f"0 0 {w} {h}",
    )


def window(image):
    svg = canvas(image, (64, 32))
    gold = rgb(image.getpixel((8, 0)))
    glass = image.getpixel((12, 12))
    black = rgb(image.getpixel((31, 7)))
    # Nine parts in a single 24px square. Keep straight sections constant
    # across both seams so the middle tiles can stretch independently.
    ET.SubElement(
        svg,
        "rect",
        x="1",
        y="1",
        width="22",
        height="22",
        rx="3.5",
        fill=rgb(glass),
        **{"fill-opacity": str(glass[3] / 255), "stroke": gold, "stroke-width": "2"},
    )
    for y in (0, 16):
        g = ET.SubElement(svg, "g", transform=f"translate(24 {y})")
        for offset, color in ((2, black), (0, gold)):
            ET.SubElement(
                g,
                "rect",
                x=str(offset),
                y=str(offset),
                width="15",
                height="14",
                rx="1.5",
                fill=color,
            )
        ET.SubElement(
            g,
            "path",
            d="M7.5 2 L12.4 10 H2.6 Z" if not y else "M2.6 4 H12.4 L7.5 12 Z",
            fill=black,
        )
    g = ET.SubElement(svg, "g", transform="translate(42 0)")
    ET.SubElement(
        g, "rect", x="2", y="2", width="19", height="19", rx="1.6", fill=black
    )
    ET.SubElement(g, "rect", width="19", height="19", rx="1.6", fill=gold)
    ET.SubElement(g, "rect", x="2", y="2", width="15", height="15", fill=black)
    ET.SubElement(g, "circle", cx="9.5", cy="9.5", r="6.6", fill=gold)
    ET.SubElement(g, "path", d="M5.6 6 H13.4 L9.5 14.2 Z", fill=black)
    return svg


def button(image, index):
    svg = canvas(image, (22, 22))
    # The disc artwork leaves a blank final row and column. Cross is
    # centred half a pixel farther right and down than the other marks.
    colors = sorted(image.getcolors(), reverse=True)
    base, ink = [rgb(c) for _, c in colors if c[3] == 255][:2]
    ET.SubElement(svg, "circle", cx="10.5", cy="10.5", r="10.5", fill=base)
    g = ET.SubElement(svg, "g", fill="none", stroke=ink, **{"stroke-width": "2"})
    if index == 1:
        ET.SubElement(
            g, "circle", cx="10.5", cy="10.5", r="6.54", **{"stroke-width": "2.15"}
        )
    elif index == 2:
        ET.SubElement(g, "path", d="M5.55 5.55 L16.45 16.45 M5.55 16.45 L16.45 5.55")
    elif index == 3:
        ET.SubElement(g, "rect", x="5", y="5", width="11", height="11")
    elif index == 4:
        ET.SubElement(
            g, "path", d="M10.5 3.6 L17.2 15 H3.8 Z", **{"stroke-linejoin": "round"}
        )
    else:
        raise ValueError("unknown button")
    return svg


def arrow(image, index):
    svg = canvas(image, (22, 22))
    if not 1 <= index <= 7:
        raise ValueError("unknown arrow")
    # Seven poses around the same pivot. Preserve the slight offset
    # between the shaft and the rotation centre on the original sheet.
    ET.SubElement(
        svg,
        "path",
        fill=rgb(image.getpixel((10, 10))),
        transform=f"rotate({(index - 1) * 30} 10.52 10.52)",
        d="M11.05 0 L17.85 6.6 H12.45 V21 H9.65 V6.6 H4.25 Z",
    )
    return svg


def render(name, image):
    if name == "window01":
        return window(image)
    if name.startswith("button"):
        return button(image, int(name[-2:]))
    if name.startswith("arrow"):
        return arrow(image, int(name[-2:]))
    raise ValueError(name)
