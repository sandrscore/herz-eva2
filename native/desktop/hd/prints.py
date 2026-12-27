"""Draw the print in rooms that the game shows up close: the kitchen's calendar and the sign on the store's
freezer. The models gave every digit of the calendar a shape of its own and smeared the sign's letters, which
are 5 pixels high.

The typeface of both is a wide, heavy Helvetica. Nimbus Sans Bold, stretched and a little heavier, came closest
to the disc of the bold faces tried. Every number has the same digits, in the disc's size, place and colors.
"""

import numpy as np
from cards import draw, sheet
from fitting import NAMES, nimbus
from fontTools.pens.boundsPen import BoundsPen
from fontTools.pens.svgPathPen import SVGPathPen
from lettering import outline
from scipy.ndimage import gaussian_filter
from upscale import SCALE, enlarge, picture, pixels

OVER = 2
STYLE = "Bold"
INK, RED, GRAY = "#484441", "#bf5b34", "#9c9391"
WHITE = "#dcd6d3"
# The calendar in the disc's pixels
COLUMNS = 15.7, 35.5, 55.5, 75.5, 95.5, 115.0, 134.5
LINES = 6.5, 25.5, 45.5, 65.5, 85.5, 105.5, 124.5, 144.5
ROWS = 160.6, 177.6, 194.6, 211.6, 228.6
RULES = 159.6, 176.5, 193.5, 210.5, 227.5, 244.5, 256
DIGIT = 8.3, 5.6, 8.4  # width, width of a 1, height
SMALL = 4.9, 3.0, 4.5
GAP = 0.3
WEIGHT = 0.3  # added around every edge
DAYS = "日月火水木金土"
# The sign: each word with its left and right edge, then top and bottom
WORDS = ("BOA", 118.9, 133.4), ("ICE", 135.8, 147.3), ("CREAM", 149.7, 175.2)
SIGN = 63.3, 67.8
BLUE = "#9591fa"


def shape(char):
    """A letter's path with its left, bottom, right and top edges, and its advance."""
    letters = nimbus("Bold")
    glyph = letters[NAMES.get(char, char)]
    path, bounds = SVGPathPen(letters), BoundsPen(letters)
    glyph.draw(path)
    glyph.draw(bounds)
    return path.getCommands(), bounds.bounds, glyph.width


def placed(char, x, y, wide, tall, color, weight):
    """A letter that fills this box, with its edges made heavier by `weight` pixels."""
    path, (left, bottom, right, top), _ = shape(char)
    across, down = (wide - 2 * weight) / (right - left), (tall - 2 * weight) / (top - bottom)
    move = f"matrix({across:.6f} 0 0 {-down:.6f} {x + weight - left * across:.4f} {y + weight + top * down:.4f})"
    # This kind of stroke is measured in the drawing's own pixels.
    style = f'stroke="{color}" stroke-width="{2 * weight * SCALE * OVER}" vector-effect="non-scaling-stroke" stroke-linejoin="miter"'
    return f'<path transform="{move}" d="{path}" fill="{color}" {style}/>'


def number(value, center, y, size, color, weight):
    """Digits of one width, a 1 narrower, around the middle of a day."""
    wide, one, tall = size
    widths = [one if d == "1" else wide for d in value]
    x = center - (sum(widths) + GAP * (len(widths) - 1)) / 2
    result = ""
    for digit, width in zip(value, widths, strict=True):
        result += placed(digit, x, y, width, tall, color, weight)
        x += width + GAP
    return result


def paper(source):
    """The calendar's paper without its print: the light pixels, spread over the rest."""
    light = source[..., :3].min(2) > 226
    weight = gaussian_filter(light.astype(float), 2.5) + 1e-6
    return np.dstack([gaussian_filter(source[..., c] * light, 2.5) / weight for c in range(3)])


def notes(source, ground):
    """The pale notes under the numbers, the same for every day: the mean of all days, as a share of the paper."""
    share = source[..., :3] / ground
    days = [
        share[round(ROWS[(n + 1) // 7] + 8.4) : round(ROWS[(n + 1) // 7] + 8.4) + 7, round(COLUMNS[(n + 1) % 7]) - 9 :][:, :18]
        for n in range(1, 32)
    ]
    mean = np.median(days, 0)
    mean[0] = mean[1]  # The numbers end in this row.
    return np.minimum(mean, 1)


def calendar(source, art):
    """The month with one set of digits, on even paper. Its frame and small print stay as they are."""
    ground = paper(source)
    large = enlarge(ground)
    done = art.copy()
    # The rows of days, then the first three days of the last row
    for row, (top, bottom) in enumerate(zip(RULES, RULES[1:], strict=False)):
        for left, right in list(zip(LINES, LINES[1:], strict=False))[: 3 if row == 5 else 7]:
            box = [round(v * SCALE) for v in (left + 0.7, top + (1.2 if row == 0 else 0.7), right - 0.2, bottom - 0.2)]
            spot = slice(box[1], box[3]), slice(box[0], box[2])
            done[(*spot, slice(3))] = large[spot]
    note = enlarge(notes(source, ground)).clip(0, 1)
    body = ""
    for n in range(1, 32):
        row, column = divmod(n + 1, 7)
        color = RED if column == 0 or n in (1, 14) else GRAY if column == 6 else INK
        y, x = round(ROWS[row] + 8.4) * SCALE, (round(COLUMNS[column]) - 9) * SCALE
        done[y : y + note.shape[0], x : x + note.shape[1], :3] *= note
        body += number(str(n), COLUMNS[column], ROWS[row], DIGIT, color, WEIGHT)
    for text, column, y, color in (
        ("30", 0, 160.6, RED),
        ("31", 1, 160.6, INK),
        ("1", 5, 229.9, INK),
        ("2", 6, 229.9, GRAY),
        ("3", 0, 245.8, RED),
        ("4", 1, 245.8, INK),
        ("5", 2, 245.8, INK),
    ):
        body += number(text, COLUMNS[column], y, SMALL, color, WEIGHT * 0.4)
    for column, day in enumerate(DAYS):
        middle = COLUMNS[column]
        # The bar goes on where the models smeared the letter.
        y, x = slice(154 * SCALE, 160 * SCALE + 2), slice(round((middle - 4) * SCALE), round((middle + 4) * SCALE))
        done[(y, x, slice(3))] = np.median(art[y, x.start - 8 : x.start - 2, :3], 1)[:, None]
        path, (left, low, right, high), _ = outline(day, "Noto Sans CJK JP", "Bold")
        scale = 4.5 / 1000
        move = f"translate({middle - (left + right) / 2 * scale:.4f} {157.5 + (low + high) / 2 * scale:.4f})"
        body += f'<path transform="{move} scale({scale} {-scale})" d="{path}" fill="{WHITE}"/>'
    return body, done


def sign(source, art):
    """BOA ICE CREAM, each word at the disc's place."""
    done = art.copy()
    top, bottom = SIGN
    # The band goes on where the models smeared the letters.
    y = slice(62 * SCALE, 69 * SCALE)
    done[y, 117 * SCALE : 177 * SCALE, :3] = np.median(art[y, 113 * SCALE : 117 * SCALE, :3], 1)[:, None]
    body = ""
    for word, left, right in WORDS:
        shapes = [shape(c) for c in word]
        at = np.cumsum([0] + [advance for *_, advance in shapes[:-1]])
        first, last = shapes[0][1][0], at[-1] + shapes[-1][1][2]
        across = (right - left) / (last - first)
        for char, x, (_, (start, _, end, _), _) in zip(word, at, shapes, strict=True):
            body += placed(char, left + (x + start - first) * across, top, (end - start) * across, bottom - top, BLUE, 0.05)
    return body, done


PRINTS = {"55235c": calendar, "4fdda8": sign}


def drawn(name, image, art):
    """The enlarged picture with its print drawn anew."""
    body, done = PRINTS[name](pixels(image), pixels(art))
    done = picture(done)
    ink = draw(sheet(body, SCALE * OVER, image.size)).convert("RGBa").reduce(OVER).convert("RGBA")
    done.alpha_composite(ink)
    done.putalpha(art.getchannel("A"))
    return done
