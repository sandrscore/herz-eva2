#!/usr/bin/env python3
"""English for EVA2's UI textures: menus, labels and HUD pieces drawn as images.

Each texture in textures/ui.json lists patches. A patch is a rectangle of the texture whose Japanese is
painted out and replaced by English. The fill is interpolated from the pixels just outside the
rectangle, which suits flat and graded backgrounds. The mod carries one image per patch, holding only
that fill and the English, applied with "mode": "replace".

  eva2_ui.py render [member ...]   draw the patches and list the edits in mod.json
  eva2_ui.py grid ARCHIVE:MEMBER OUT.png [scale]   a zoomed copy with a 10-pixel grid, for finding rects

ui.json: {"textures": [{"members": ["GAME/OPTION.HAR:option.zpt", ...], "patches": [{
  "rect": [x, y, w, h], "text": "English" ("\\n" between lines), "fill": "auto" | "#rrggbb" | "clear" (more in fill_rect),
  "color": "#rrggbb", "stroke": "#rrggbb" (optional), "stroke_width": 1, "font": "Noto Serif",
  "weight": "bold", "size": 12 (largest size; shrunk to fit), "align": "center" | "left" | "right",
  "pad": 1, "dy": 0, "squeeze": 0.8 (optional horizontal scale),
  "text_rect": [x, y, w, h] (optional: draw the English only in this part of rect)}],
  "sprites": {"52": [x, y, w, h]} (optional: corrects the rectangle the game cuts out as that piece)}]}
"""

import argparse
import html
import json
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parent.parent
from eva2_assets import Texture, open_archive, read_png, write_png  # noqa: E402

DISC_ROOT = REPO / "disc"
MOD = REPO / "mods" / "translation-en"
SPEC = MOD / "textures" / "ui.json"
# rsvg-convert sees the system fonts plus tools/translation/fonts (Caveat, for handwriting).
FONT_ENV = {**__import__("os").environ, "FONTCONFIG_FILE": str(HERE / "fonts" / "fonts.conf")}
IMAGES = "textures/ui"


def load_texture(where, disc_root=DISC_ROOT, cache={}):
    archive_name, member = where.split(":", 1)
    if archive_name not in cache:
        cache[archive_name] = open_archive((Path(disc_root) / archive_name).read_bytes())
    texture = Texture(cache[archive_name].find(member).data)
    return texture.width, texture.height, bytes(texture.rgba())


def pixel(rgba, width, x, y):
    i = (y * width + x) * 4
    return rgba[i:i + 4]


def inpaint(rgba, width, height, rect, threshold=30, window=7, grow=1, blue=0, ink_color=None, ink_dist=0):
    """The rectangle with dark ink strokes removed: a pixel darker than the median of its window by more
    than `threshold` (and `grow` pixels around it) is refilled from the surrounding paper by diffusion.
    Keeps paper texture and lighting, unlike the interpolating fills."""
    x0, y0, w, h = rect
    luma = [[0] * w for _ in range(h)]
    px = [[None] * w for _ in range(h)]
    for j in range(h):
        for i in range(w):
            r, g, b, a = pixel(rgba, width, x0 + i, y0 + j)
            px[j][i] = [r, g, b, a]
            luma[j][i] = (r * 3 + g * 6 + b) // 10
    def slide(rows, k, pick):
        out = []
        for row in rows:
            n = len(row)
            out.append([pick(row[max(0, i - k):i + k + 1]) for i in range(n)])
        return out

    def transpose(rows):
        return [list(col) for col in zip(*rows)]

    k = window // 2
    # Closing (max, then min, over a window x window square) estimates the paper under strokes thinner
    # than the window; a pixel well below that estimate is ink.
    closed = transpose(slide(transpose(slide(luma, k, max)), k, max))
    closed = transpose(slide(transpose(slide(closed, k, min)), k, min))
    ink = [[luma[j][i] < closed[j][i] - threshold and (not blue or px[j][i][2] - px[j][i][0] >= blue)
            for i in range(w)] for j in range(h)]   # blue > 0: only bluish ink (blue - red >= blue)
    if ink_color:
        target = [int(ink_color[q:q + 2], 16) for q in (1, 3, 5)]
        ink = [[px[j][i][3] > 0 and sum((px[j][i][q] - target[q]) ** 2 for q in range(3)) <= ink_dist ** 2
                for i in range(w)] for j in range(h)]
    for _ in range(grow):
        grown = [row[:] for row in ink]
        for j in range(h):
            for i in range(w):
                if ink[j][i]:
                    for jj in range(max(0, j - 1), min(h, j + 2)):
                        for ii in range(max(0, i - 1), min(w, i + 2)):
                            grown[jj][ii] = True
        ink = grown
    known = [[not ink[j][i] for i in range(w)] for j in range(h)]
    todo = [(i, j) for j in range(h) for i in range(w) if ink[j][i]]
    while todo:
        rest, filled = [], []
        for i, j in todo:
            near = [px[jj][ii] for jj in range(max(0, j - 1), min(h, j + 2))
                    for ii in range(max(0, i - 1), min(w, i + 2)) if known[jj][ii]]
            if near:
                filled.append((i, j, [sum(c[q] for c in near) // len(near) for q in range(4)]))
            else:
                rest.append((i, j))
        if not filled:
            break
        for i, j, c in filled:
            px[j][i] = c
            known[j][i] = True
        todo = rest
    return b"".join(bytes(px[j][i]) for j in range(h) for i in range(w))


def blur(rows, radius, tilt=0):
    """Three running means along the rows, each `radius` to both sides. With `tilt` the rows climb by that
    much per pixel."""
    h, w = len(rows), len(rows[0])
    drop = [round(tilt * (x - w // 2)) for x in range(w)]
    top = min(drop)
    lines = [[0] * w for _ in range(h + max(drop) - top)]
    for y, row in enumerate(rows):
        for x, value in enumerate(row):
            lines[y - drop[x] + max(drop)][x] = value
    for _ in range(3):
        for y, line in enumerate(lines):
            total = [0]
            for value in line:
                total.append(total[-1] + value)
            lines[y] = [total[min(w, x + radius + 1)] - total[max(0, x - radius)] for x in range(w)]
    return [[lines[y - drop[x] + max(drop)][x] for x in range(w)] for y in range(h)]


def paper(rgba, width, rect, poly, threshold, grow, radius, tilt=None):
    """The rectangle with the writing taken off a sheet of paper. `poly` is the outline of the sheet.

    A pixel darker than the smoothed paper around it by `threshold` is ink, and so are the `grow` pixels
    around it. It takes the color of the smoothed paper, which does not see the ink. With `tilt` the paper
    is ruled and the ink is blue: the test is on blue minus red, and the lines, which climb by `tilt` per
    pixel, run on under the writing."""
    x0, y0, w, h = rect
    px = [[pixel(rgba, width, x0 + i, y0 + j) for i in range(w)] for j in range(h)]
    sheet = [[not poly or inside(poly, x0 + i + 0.5, y0 + j + 0.5) for i in range(w)] for j in range(h)]

    def around(values, known, radius):
        def both(rows):
            rows = blur(rows, radius)
            return [list(row) for row in zip(*blur([list(col) for col in zip(*rows)], radius))]
        total = both([[v if k else 0 for v, k in zip(*pair)] for pair in zip(values, known)])
        count = both([[int(k) for k in row] for row in known])
        return [[t / c if c else None for t, c in zip(*pair)] for pair in zip(total, count)]

    ink_of = (lambda c: c[2] - c[0]) if tilt is not None else (lambda c: -(c[0] * 3 + c[1] * 6 + c[2]) // 10)
    test = [[ink_of(c) for c in row] for row in px]
    known = sheet
    for _ in range(4):   # each round sees less of the ink
        smooth = around(test, known, 16)
        known = [[sheet[j][i] and (smooth[j][i] is None or test[j][i] < smooth[j][i] + threshold)
                  for i in range(w)] for j in range(h)]
    ink = [(i, j) for j in range(h) for i in range(w) if sheet[j][i] and not known[j][i]]
    for i, j in ink:
        for jj in range(max(0, j - grow), min(h, j + grow + 1)):
            for ii in range(max(0, i - grow), min(w, i + grow + 1)):
                known[jj][ii] = False
    out = [[list(c) for c in row] for row in px]
    for q in range(3):
        values = [[c[q] for c in row] for row in px]
        smooth = around(values, known, radius)
        for wider in 3 * radius, 9 * radius:   # wide strokes have no paper that near
            if any(None in row for row in smooth):
                smooth = [[a if a is not None else b for a, b in zip(*pair)]
                          for pair in zip(smooth, around(values, known, wider))]
        rest = None
        if tilt is not None:
            rows = [[round((values[j][i] - smooth[j][i]) * 64) if known[j][i] else 0 for i in range(w)] for j in range(h)]
            count = blur([[int(k) for k in row] for row in known], 3 * radius, tilt)
            rest = [[t / c / 64 if c else 0 for t, c in zip(*pair)]
                    for pair in zip(blur(rows, 3 * radius, tilt), count)]
        for j in range(h):
            for i in range(w):
                if sheet[j][i] and not known[j][i] and smooth[j][i] is not None:
                    out[j][i][q] = min(255, max(0, round(smooth[j][i] + (rest[j][i] if rest else 0))))
    return b"".join(bytes(c) for row in out for c in row)


def fill_rect(rgba, width, height, rect, mode, poly=None):
    """RGBA bytes for the rectangle with its contents painted out."""
    x0, y0, w, h = rect
    if mode.startswith("paper:"):
        # "paper:THRESHOLD,GROW,RADIUS[,TILT]", see paper(). `poly` says where the sheet is.
        threshold, grow, radius, *tilt = mode[6:].split(",")
        return paper(rgba, width, rect, poly, int(threshold), int(grow), int(radius), *map(float, tilt))
    if mode.startswith("shrink:"):
        # The rectangle's own art scaled down (by SCALE, centred, DY from the top) to make room for
        # English: the day-count tiles are cut tight around their kanji. Averaged with alpha weights;
        # pixels keep their colour under alpha 0 (the GS filters without premultiplied alpha).
        # "shrink:SCALE,DY,#rrggbb[aa]" fills the freed pixels with that colour instead (opaque cards).
        scale, dy, background = (mode[7:].split(",") + ["", ""])[:3]
        scale, dy = float(scale), int(dy or 0)
        sw, sh = max(1, round(w * scale)), max(1, round(h * scale))
        ox = (w - sw) // 2
        out = bytearray()
        if background:
            color = bytes(int(background[i:i + 2], 16) for i in (1, 3, 5))
            out += (color + bytes([int(background[7:9] or "ff", 16)])) * (w * h)
        else:
            for j in range(h):
                for i in range(w):
                    out += bytes(pixel(rgba, width, x0 + i, y0 + j)[:3]) + b"\0"
        for j in range(min(sh, h - dy)):
            ys = range(int(j / scale), max(int(j / scale) + 1, min(h, int((j + 1) / scale))))
            for i in range(sw):
                xs = range(int(i / scale), max(int(i / scale) + 1, min(w, int((i + 1) / scale))))
                src = [pixel(rgba, width, x0 + x, y0 + y) for y in ys for x in xs]
                alpha = sum(p[3] for p in src)
                if alpha:
                    color = [round(sum(p[k] * p[3] for p in src) / alpha) for k in range(3)]
                else:
                    color = list(src[len(src) // 2][:3])
                d = ((dy + j) * w + ox + i) * 4
                out[d:d + 4] = bytes(color + [round(alpha / len(src))])
        return bytes(out)
    if mode.startswith("inkcolor:"):
        # Remove pixels within `dist` of an ink colour (bright stamps on dark screens), then refill them
        # from their neighbours like inpaint.
        color, dist, grow = mode[9:].split(",")
        return inpaint(rgba, width, height, rect, ink_color=color, ink_dist=int(dist), grow=int(grow))
    if mode.startswith("inpaint"):
        args = [int(v) for v in mode.partition(":")[2].split(",") if v]
        return inpaint(rgba, width, height, rect, *args)
    if mode.startswith("clear"):
        # Transparent, but keeping a colour: the GS filters bilinearly without premultiplied alpha,
        # so the colour under alpha 0 shows at glyph edges. "clear:#rrggbb" picks it.
        color = mode.partition(":")[2] or "#000000"
        return (bytes(int(color[i:i + 2], 16) for i in (1, 3, 5)) + b"\0") * (w * h)
    if mode.startswith("#"):
        alpha = bytes([int(mode[7:9], 16)]) if len(mode) == 9 else b"\xff"
        color = bytes(int(mode[i:i + 2], 16) for i in (1, 3, 5)) + alpha
        return color * (w * h)
    if mode.startswith("rowsref:"):
        # Like "rows", but the right-hand colours come from another, clean copy of the same button
        # (column refx, rows from refy): for text that runs to the button's edge.
        xl, refx, refy = (int(v) for v in mode[8:].split(","))
        out = bytearray()
        for j in range(h):
            a, b = pixel(rgba, width, xl, y0 + j), pixel(rgba, width, refx, refy + j)
            for i in range(w):
                t = (x0 + i - xl) / (x0 + w - xl)
                out += bytes(round(a[k] * (1 - t) + b[k] * t) for k in range(4))
        return bytes(out)
    if mode.startswith("rows:"):
        # Row interpolation between two given sample columns (e.g. to skip an icon beside the text).
        xl, xr = (int(v) for v in mode[5:].split(","))
        out = bytearray()
        for j in range(h):
            a, b = pixel(rgba, width, xl, y0 + j), pixel(rgba, width, xr, y0 + j)
            for i in range(w):
                t = (x0 + i - xl) / (xr - xl)
                out += bytes(round(a[k] * (1 - t) + b[k] * t) for k in range(4))
        return bytes(out)
    if mode in ("rows", "cols"):
        # Interpolate along each row (from the left and right edges) or each column (top and bottom).
        out = bytearray()
        for j in range(h):
            for i in range(w):
                if mode == "rows":
                    a = pixel(rgba, width, max(x0 - 1, 0), y0 + j)
                    b = pixel(rgba, width, min(x0 + w, width - 1), y0 + j)
                    t = (i + 1) / (w + 1)
                else:
                    a = pixel(rgba, width, x0 + i, max(y0 - 1, 0))
                    b = pixel(rgba, width, x0 + i, min(y0 + h, height - 1))
                    t = (j + 1) / (h + 1)
                out += bytes(round(a[k] * (1 - t) + b[k] * t) for k in range(4))
        return bytes(out)
    # Transfinite (Coons) interpolation from the ring of pixels just outside the rectangle.
    def edge(x, y):
        return pixel(rgba, width, min(max(x, 0), width - 1), min(max(y, 0), height - 1))
    left = [edge(x0 - 1, y0 + j) for j in range(h)]
    right = [edge(x0 + w, y0 + j) for j in range(h)]
    top = [edge(x0 + i, y0 - 1) for i in range(w)]
    bottom = [edge(x0 + i, y0 + h) for i in range(w)]
    c00, c10, c01, c11 = edge(x0 - 1, y0 - 1), edge(x0 + w, y0 - 1), edge(x0 - 1, y0 + h), edge(x0 + w, y0 + h)
    out = bytearray()
    for j in range(h):
        v = (j + 1) / (h + 1)
        for i in range(w):
            u = (i + 1) / (w + 1)
            px = []
            for k in range(4):
                a = (1 - u) * left[j][k] + u * right[j][k]
                b = (1 - v) * top[i][k] + v * bottom[i][k]
                c = ((1 - u) * (1 - v) * c00[k] + u * (1 - v) * c10[k] + (1 - u) * v * c01[k] + u * v * c11[k])
                px.append(min(255, max(0, round(a + b - c))))
            out += bytes(px)
    return bytes(out)


def render_text(patch, w, h, scale=1):
    """RGBA (w x h) with the patch's English, shrunk until it fits; ValueError if it can't. With a scale,
    the same text drawn that much larger, for HD packs."""
    lines = patch["text"].split("\n")
    pad = patch.get("pad", 1)
    size = patch.get("size", h)
    stroke = patch.get("stroke")
    while size >= patch.get("min_size", 6):
        line_height = size * patch.get("leading", 1.05)
        block = line_height * len(lines)
        top = (h - block) / 2 + size * 0.82 + patch.get("dy", 0)
        anchor, x = {"center": ("middle", w / 2), "left": ("start", pad), "right": ("end", w - pad)}[patch.get("align", "center")]
        stroke_attr = (f'stroke="{stroke}" stroke-width="{patch.get("stroke_width", 1)}" stroke-linejoin="round" '
                       f'paint-order="stroke"') if stroke else ""
        texts = "".join(
            f'<text x="{x}" y="{top + i * line_height:.2f}" text-anchor="{anchor}" '
            f'font-family="{patch.get("font", "Noto Serif")}" font-weight="{patch.get("weight", "bold")}" '
            f'font-style="{patch.get("style", "normal")}" letter-spacing="{patch.get("spacing", 0)}" '
            f'font-size="{size}" fill="{patch.get("color", "#ffffff")}" {stroke_attr}>{html.escape(line)}</text>'
            for i, line in enumerate(lines))
        if patch.get("squeeze"):
            # Narrower letters about the anchor, like the game's own squeezed names (惣流・アスカ・ラングレー).
            texts = (f'<g transform="translate({x} 0) scale({patch["squeeze"]} 1) translate({-x} 0)">'
                     f'{texts}</g>')
        if patch.get("rotate"):
            texts = f'<g transform="rotate({patch["rotate"]} {w / 2} {h / 2})">{texts}</g>'
        defs = ""
        if patch.get("glow"):
            # A soft halo in the glow colour under the text (neon signs).
            defs = (f'<defs><filter id="g" x="-50%" y="-50%" width="200%" height="200%"><feGaussianBlur '
                    f'stdDeviation="{patch.get("glow_radius", 3)}"/></filter></defs>')
            halo = texts.replace(f'fill="{patch.get("color", "#ffffff")}"', f'fill="{patch["glow"]}"')
            texts = f'<g filter="url(#g)">{halo}</g>{texts}'
        svg = f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="{h}">{defs}{texts}</svg>'
        with tempfile.TemporaryDirectory() as tmp:
            (Path(tmp) / "t.svg").write_text(svg)
            subprocess.run(["rsvg-convert", "-o", f"{tmp}/t.png", f"{tmp}/t.svg"], check=True,
                           stderr=subprocess.DEVNULL, env=FONT_ENV)
            # Measure on a wider canvas so clipped text is caught.
            wide = svg.replace(f'width="{w}"', f'width="{w * 3}"', 1).replace(f' x="{x}"', f' x="{x + w}"')
            (Path(tmp) / "m.svg").write_text(wide)
            subprocess.run(["rsvg-convert", "-o", f"{tmp}/m.png", f"{tmp}/m.svg"], check=True,
                           stderr=subprocess.DEVNULL, env=FONT_ENV)
            _, _, rows = read_png(f"{tmp}/t.png")
            mw, mh, mrows = read_png(f"{tmp}/m.png")
        measure = b"".join(mrows)
        cols = [c for c in range(mw) if any(measure[(r * mw + c) * 4 + 3] > 24 for r in range(mh))]
        rws = [r for r in range(mh) if any(measure[(r * mw + c) * 4 + 3] > 24 for c in range(mw))]
        ink_w = (cols[-1] - cols[0] + 1) if cols else 0
        fits = ink_w <= w - 2 * pad and rws and rws[0] >= 0 and rws[-1] <= h - 1
        if patch.get("rotate") or patch.get("glow"):
            fits = ink_w <= (w - 2 * pad) * 1.15     # rotated or glowing text may overhang a little
        if fits and scale != 1:
            large = svg.replace(f'width="{w}" height="{h}"',
                                f'width="{w * scale}" height="{h * scale}" viewBox="0 0 {w} {h}"', 1)
            with tempfile.TemporaryDirectory() as tmp:
                (Path(tmp) / "t.svg").write_text(large)
                subprocess.run(["rsvg-convert", "-o", f"{tmp}/t.png", f"{tmp}/t.svg"], check=True,
                               stderr=subprocess.DEVNULL, env=FONT_ENV)
                _, _, rows = read_png(f"{tmp}/t.png")
        if fits:
            return b"".join(rows)
        size -= 0.5
    raise ValueError(f"{patch['text']!r} does not fit in {w}x{h}")


def over(base, image):
    out = bytearray(base)
    for i in range(0, len(image), 4):
        sa = image[i + 3] / 255
        if sa <= 0:
            continue
        da = out[i + 3] / 255
        oa = sa + da * (1 - sa)
        for k in range(3):
            out[i + k] = round((image[i + k] * sa + out[i + k] * da * (1 - sa)) / oa)
        out[i + 3] = round(oa * 255)
    return bytes(out)


def inside(poly, px, py):
    """Even-odd point-in-polygon test."""
    result = False
    for (ax, ay), (bx, by) in zip(poly, poly[1:] + poly[:1]):
        if (ay > py) != (by > py) and px < ax + (py - ay) * (bx - ax) / (by - ay):
            result = not result
    return result


def render(spec_path=SPEC, only=None):
    spec = json.loads(Path(spec_path).read_text())
    out_dir = MOD / IMAGES
    out_dir.mkdir(parents=True, exist_ok=True)
    edits, problems, drawn = [], [], 0
    for entry in spec["textures"]:
        first = entry["members"][0]
        stem = first.replace("/", "_").replace(":", "__").replace(".", "_")
        if only and stem not in only and first not in only:
            continue
        width, height, rgba = load_texture(first)
        for n, patch in enumerate(entry["patches"]):
            x, y, w, h = patch["rect"]
            if x < 0 or y < 0 or x + w > width or y + h > height:
                problems.append(f"{first} patch {n}: rect {patch['rect']} is outside {width}x{height}")
                continue
            # Only the English ships (a transparent text layer); the build paints the background out
            # from the player's own texture with the same fill (apply_patch below).
            path = None
            if patch.get("text"):
                try:
                    if patch.get("text_rect"):
                        # Erase the whole rect, but draw the English only inside text_rect (texture
                        # coordinates), e.g. the Japanese ink box of a piece the game cuts out tightly.
                        tx, ty, tw, th = patch["text_rect"]
                        if tx < x or ty < y or tx + tw > x + w or ty + th > y + h:
                            raise ValueError(f"text_rect {patch['text_rect']} is outside rect {patch['rect']}")
                        inner = render_text(patch, tw, th)
                        layer = bytearray(w * h * 4)
                        for j in range(th):
                            d = ((ty - y + j) * w + tx - x) * 4
                            layer[d:d + tw * 4] = inner[j * tw * 4:(j + 1) * tw * 4]
                        layer = bytes(layer)
                    else:
                        layer = render_text(patch, w, h)
                except ValueError as error:
                    problems.append(f"{first} patch {n}: {error}")
                    continue
                path = f"{IMAGES}/{stem}__{n:02d}.png"
                write_png(str(MOD / path), w, h, layer)
            drawn += 1
            for where in entry["members"]:
                archive_name, member = where.split(":", 1)
                edit = {"archive": archive_name, "member": member, "at": [x, y], "size": [w, h], "mode": "patch",
                        "fill": patch.get("fill", "auto"), "note": f"UI English: {patch.get('text', '(erase)')!r}"[:80]}
                if path:
                    edit["image"] = path
                if patch.get("poly"):
                    edit["poly"] = patch["poly"]
                edits.append(edit)
        for index, (x, y, w, h) in entry.get("sprites", {}).items():
            for where in entry["members"]:
                archive_name, member = where.split(":", 1)
                edits.append({"archive": archive_name, "member": member, "at": [x, y], "size": [w, h],
                              "mode": "sprite", "sprite": int(index), "note": f"UI English: sprite {index}"})
    manifest_path = MOD / "mod.json"
    manifest = json.loads(manifest_path.read_text())

    def ours(t):
        # Not every "patch" edit is ours: eva2_cards.py writes some (title cards shrunk for English).
        return t.get("note", "").startswith("UI English:") or t.get("image", "").startswith(IMAGES + "/")
    kept = [t for t in manifest.get("textures", [])
            if not ours(t) or (only and not any(f'{t["archive"]}:{t["member"]}' == o or
                                                (t.get("image") and Path(t["image"]).stem.startswith(
                                                    o.replace("/", "_").replace(":", "__").replace(".", "_")))
                                                for o in only))]
    manifest["textures"] = kept + edits
    manifest_path.write_text(json.dumps(manifest, ensure_ascii=False, indent=2) + "\n")
    return drawn, len(edits), problems


def apply_patch(base, original, width, height, edit, layer=None):
    """Paint one "patch" edit into RGBA bytearray `base`: the fill (computed from the `original` texture's
    pixels), the English layer over it, and the polygon mask."""
    x, y = edit["at"]
    w, h = edit["size"]
    image = fill_rect(original, width, height, [x, y, w, h], edit.get("fill", "auto"), edit.get("poly"))
    if layer is not None:
        image = over(image, layer)
    if edit.get("poly"):
        keep = bytearray(image)
        for j in range(h):
            for i in range(w):
                if not inside(edit["poly"], x + i + 0.5, y + j + 0.5):
                    keep[(j * w + i) * 4:(j * w + i) * 4 + 4] = pixel(original, width, x + i, y + j)
        image = bytes(keep)
    for j in range(h):
        d = ((y + j) * width + x) * 4
        base[d:d + w * 4] = image[j * w * 4:(j + 1) * w * 4]


def grid(where, out, scale=4):
    width, height, rgba = load_texture(where)
    W, H = width * scale, height * scale
    img = bytearray()
    for Y in range(H):
        for X in range(W):
            x, y = X // scale, Y // scale
            r, g, b, a = pixel(rgba, width, x, y)
            bg = 90 if ((x // 4 + y // 4) & 1) else 70
            px = [(r * a + bg * (255 - a)) // 255, (g * a + bg * (255 - a)) // 255, (b * a + bg * (255 - a)) // 255]
            if X % (10 * scale) == 0 or Y % (10 * scale) == 0:
                px = [255, 0, 255] if (X % (50 * scale) == 0 or Y % (50 * scale) == 0) else [0, 200, 255]
            img += bytes(px + [255])
    write_png(out, W, H, bytes(img))


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest="command", required=True)
    p = sub.add_parser("render")
    p.add_argument("only", nargs="*")
    p = sub.add_parser("grid")
    p.add_argument("member")
    p.add_argument("out")
    p.add_argument("scale", nargs="?", type=int, default=4)
    args = parser.parse_args()
    if args.command == "render":
        drawn, edits, problems = render(only=set(args.only) if args.only else None)
        for problem in problems:
            print(problem)
        print(f"{drawn} patches drawn, {edits} texture edits in mod.json, {len(problems)} problems")
        sys.exit(1 if problems else 0)
    grid(args.member, args.out, args.scale)


if __name__ == "__main__":
    main()
