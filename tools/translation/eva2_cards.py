#!/usr/bin/env python3
"""English captions for EVA2's title cards: textures of large white Japanese on black (or on clear).

The Japanese stays; English is added under it. The mod carries only the English, as transparent
overlay PNGs that the mod builder composites onto each texture ("mode": "over").

  eva2_cards.py scan    find the cards on the disc and add new ones to textures/cards.json
  eva2_cards.py render  draw each translated card's English and list the edits in mod.json
  eva2_cards.py todo    print the cards still without English

cards.json: {"cards": [{"key", "members": ["ARCHIVE.HAR:member" or "DIR/FILE.ZPT:#0", ...], "size": [w, h], "kind":
"black"|"clear", "en": "", "skip": ""}]}. "en" uses "\\n" between lines; "ja_lines" is the number of
Japanese lines when more than one (the card's own text is not kept in the mod). A card with "skip" is left
alone.

Rendering needs rsvg-convert and the fonts named in STYLE (Noto Serif Bold); only `render` uses them.
"""

import argparse
import base64
import hashlib
import html
import json
import subprocess
import sys
import tempfile
from multiprocessing import Pool
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parent.parent
from eva2_assets import Texture, open_archive, read_png  # noqa: E402
import eva2_ui  # noqa: E402  (its "shrink" fill makes room on crowded cards)

DISC_ROOT = REPO / "disc"
MOD = REPO / "mods" / "translation-en"
SPEC = MOD / "textures" / "cards.json"
IMAGES = "textures/cards"            # relative to the mod folder
SKIP_FOLDERS = {"FACE", "BTFACE", "CHARA"}
STYLE = {"font": "Noto Serif", "weight": "bold", "fill": "#ffffff"}


# ---------------------------------------------------------------- detect -----


def classify(width, height, rgba):
    """"black", "clear" or "" for a texture's pixels: grey only, mostly dark or mostly clear, with white."""
    visible = dark = bright = grey = 0
    for i in range(0, len(rgba), 12):            # every third pixel is plenty
        r, g, b, a = rgba[i:i + 4]
        if a < 16:
            continue
        visible += 1
        if max(r, g, b) - min(r, g, b) < 24:
            grey += 1
        if max(r, g, b) < 40:
            dark += 1
        elif min(r, g, b) > 180:
            bright += 1
    samples = width * height / 3
    if not visible or grey < 0.97 * visible:
        return ""
    if visible > 0.9 * samples and dark > 0.6 * visible and bright > 0.003 * visible:
        return "black"
    if 0.01 * samples < visible < 0.6 * samples and bright > 0.3 * visible:
        return "clear"
    return ""


def _scan_archive(path):
    found = []
    try:
        archive = open_archive(path.read_bytes())
    except ValueError:
        return found
    rel = path.relative_to(DISC_ROOT).as_posix()
    names = [m.name for m in archive.members]
    for index, member in enumerate(archive.members):
        if member.data[:4] != b"HGPT":
            continue
        try:
            texture = Texture(member.data)
        except ValueError:
            continue
        rgba = bytes(texture.rgba())
        kind = classify(texture.width, texture.height, rgba)
        if kind:
            name = member.name if member.name and names.count(member.name) == 1 else f"#{index}"
            key = hashlib.sha1(rgba + bytes(f"{texture.width}x{texture.height}", "ascii")).hexdigest()[:16]
            found.append((key, f"{rel}:{name}", [texture.width, texture.height], kind))
    return found


def scan(disc_root=DISC_ROOT):
    # Archives, and the loose packed images free roam shows (IM/*.ZPT, member "#0").
    paths = [p for p in sorted([*Path(disc_root).rglob("*.HAR"), *Path(disc_root).rglob("*.ZPT")])
             if p.relative_to(disc_root).parts[0] not in SKIP_FOLDERS]
    cards = {}
    with Pool() as pool:
        for found in pool.imap(_scan_archive, paths, chunksize=4):
            for key, member, size, kind in found:
                card = cards.setdefault(key, {"key": key, "members": [], "size": size, "kind": kind})
                card["members"].append(member)
    return cards


# ---------------------------------------------------------------- render -----


def text_box(rgba, width, height):
    """(x0, y0, x1, y1) of the white text in a card."""
    rows = [y for y in range(height)
            if any(rgba[(y * width + x) * 4] > 128 and rgba[(y * width + x) * 4 + 3] > 64 for x in range(0, width, 2))]
    if not rows:
        return None
    cols = [x for x in range(width)
            if any(rgba[(y * width + x) * 4] > 128 and rgba[(y * width + x) * 4 + 3] > 64 for y in range(rows[0], rows[-1] + 1, 2))]
    return cols[0], rows[0], cols[-1], rows[-1]


def render_lines(lines, width, size, outline):
    """RGBA rows (width x band height) with the lines centred, and the band height."""
    line_height = round(size * 1.25)
    band = line_height * len(lines) + round(size * 0.4)
    stroke = (f'stroke="#000000" stroke-width="{max(2, size // 8)}" stroke-linejoin="round" paint-order="stroke"'
              if outline else "")
    texts = "".join(
        f'<text x="{width / 2}" y="{round(size * 1.0) + i * line_height}" text-anchor="middle" '
        f'font-family="{STYLE["font"]}" font-weight="{STYLE["weight"]}" font-size="{size}" '
        f'fill="{STYLE["fill"]}" {stroke}>{html.escape(line)}</text>' for i, line in enumerate(lines))
    svg = f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{band}">{texts}</svg>'
    with tempfile.TemporaryDirectory() as tmp:
        (Path(tmp) / "c.svg").write_text(svg)
        subprocess.run(["rsvg-convert", "-o", f"{tmp}/c.png", f"{tmp}/c.svg"], check=True,
                       stderr=subprocess.DEVNULL)
        w, h, rows = read_png(f"{tmp}/c.png")
    return b"".join(rows), h


def ink_box(rgba, width, height):
    """(x0, x1) of the drawn columns in an overlay."""
    cols = [x for x in range(width) if any(rgba[(y * width + x) * 4 + 3] > 32 for y in range(height))]
    return (cols[0], cols[-1]) if cols else (0, -1)


def ink_mask(rgba, width, height, pad):
    """Rows of booleans: True where the card's white text (grown by pad pixels) is."""
    ink = [[rgba[(y * width + x) * 4] > 100 and rgba[(y * width + x) * 4 + 3] > 64 for x in range(width)]
           for y in range(height)]
    rows_any = [any(row) for row in ink]
    grown = [[False] * width for _ in range(height)]
    for y in range(height):
        if not any(rows_any[max(0, y - pad):y + pad + 1]):
            continue
        for x in range(width):
            if ink[y][x]:
                for yy in range(max(0, y - pad), min(height, y + pad + 1)):
                    row = grown[yy]
                    for xx in range(max(0, x - pad), min(width, x + pad + 1)):
                        row[xx] = True
    return grown


def free(mask, x0, y0, x1, y1):
    return not any(any(mask[y][x0:x1 + 1]) for y in range(y0, y1 + 1))


# Free roam shows a title (GAME/SUBTITLE.HAR st_tNN) with the episode tile (第N話, st_xNN across or st_yNN
# down) drawn over it (FREE 0x1F76088). Byte 0 of title N's 12-byte entry in the table at FREE 0x1F8E530
# is its layout: bit 2 picks st_y, bits 0-1 the corner (x 24 or 488 - w, y 24 or 424 - h on the 512 x 448
# card). Episodes 1-10 have 160 x 60 tiles, 11-20 210 x 60, so the area kept clear is the larger one.
TITLE_LAYOUTS = ("PROG/FREE.BIN", 0x1F8E530 - 0x1F00000)


def episode_tile_area(where, disc_root=DISC_ROOT):
    """(x0, y0, x1, y1) of the card that the episode tile may cover, or None."""
    archive_name, member = where.split(":", 1)
    if archive_name != "GAME/SUBTITLE.HAR" or not (member.startswith("st_t") and member[4:6].isdigit()):
        return None
    path, table = TITLE_LAYOUTS
    layout_byte = (Path(disc_root) / path).read_bytes()[table + 12 * (int(member[4:6]) - 1)]
    w, h = (60, 210) if layout_byte & 4 else (210, 60)
    x = 488 - w if layout_byte & 2 else 24
    y = 424 - h if layout_byte & 1 else 24
    return x, y, x + w - 1, y + h - 1


# Events draw letterbox bars over their cards: of a 512 x 448 card only rows 34-414 show (in
# exampleSCs/engCutOffPic.png the bars cover texture rows 0-33 and 417-447, cutting off N008's English).
# Free-roam titles (GAME/SUBTITLE.HAR) show whole (exampleSCs/saveLoadENG_1.png).
EVENT_VISIBLE = (34, 415)


def visible_area(card):
    """(first, end) rows of the card that show on screen."""
    width, height = card["size"]
    if height == 448 and any(m.startswith("EVENT/") for m in card["members"]):
        return EVENT_VISIBLE
    return (0, height)


def shrink_plan(card, original, scale, visible):
    """(rect, fill) that scales the card's Japanese by `scale` about its centre, keeping its top row,
    within the visible rows: an eva2_ui "shrink" patch, computed from the player's texture at build."""
    width, height = card["size"]
    x0, y0, x1, y1 = text_box(original, width, height)
    first, end = visible
    centre = (x0 + x1 + 1) / 2
    half = int(min(centre, width - centre))
    rect = [int(centre - half), first, 2 * half, end - first]
    dy = round((y0 - first) * (1 - scale))
    fill = f"shrink:{scale},{dy}"
    if card["kind"] == "black":
        r, g, b, a = original[0:4]               # the card's own background colour
        fill += f",#{r:02x}{g:02x}{b:02x}{a:02x}"
    return rect, fill


def fit(card, original, avoid=None):
    """layout() within the card's visible rows; if the English does not fit, the Japanese is shrunk by the
    largest scale that makes room. Returns (rgba, w, band, x, y, shrink) with shrink None or (rect, fill)."""
    visible = visible_area(card)
    try:
        return (*layout(card, original, avoid, visible), None)
    except ValueError:
        if visible == (0, card["size"][1]):
            raise
    width, height = card["size"]
    for step in range(1, 13):
        scale = round(1 - 0.025 * step, 3)           # 0.975 .. 0.7
        rect, fill = shrink_plan(card, original, scale, visible)
        shrunk = bytearray(original)
        eva2_ui.apply_patch(shrunk, original, width, height, {"at": rect[:2], "size": rect[2:], "fill": fill})
        try:
            return (*layout(card, bytes(shrunk), avoid, visible), (rect, fill))
        except ValueError:
            continue
    raise ValueError("the English does not fit on the visible card even with the Japanese at 70%")


def crop(rgba, width, height, x0, x1):
    out = bytearray()
    for y in range(height):
        out += rgba[(y * width + x0) * 4:(y * width + x1 + 1) * 4]
    return bytes(out), x1 - x0 + 1


def layout(card, original, avoid=None, visible=None):
    """(overlay RGBA, overlay width, overlay height, x, y) for a card; ValueError when the English cannot fit.

    Prefers a centred block right under (or above) the Japanese; otherwise the lowest free spot, flush
    left, flush right or centred, that clears the Japanese. Every spot also clears `avoid` (x0, y0, x1, y1),
    art the game draws over the card, and stays within the `visible` rows (first, end). Never smaller than
    a readable minimum."""
    width, height = card["size"]
    box = text_box(original, width, height)
    if box is None:
        raise ValueError("no white text found")
    x0, y0, x1, y1 = box
    lines = card["en"].split("\n")
    margin = card.get("margin", max(4, width // 32))
    jp_lines = card.get("ja_lines") or max(1, card.get("ja", "").count("\n") + 1)
    size = card.get("font_size") or max(12, min(34, round((y1 - y0 + 1) * 0.3 / jp_lines) + 14))
    minimum = min(card.get("font_size", 99), max(10, round(height * 0.04)))
    first, end = visible or (0, height)
    lowest, highest = max(margin // 2, first + 2), min(height - margin // 2, end - 2)   # rows [lowest, highest)
    mask = None
    while size >= minimum:
        rgba, band = render_lines(lines, width, size, card["kind"] == "clear")
        rows = [y for y in range(band) if any(rgba[(y * width + x) * 4 + 3] > 32 for x in range(width))]
        if rows:                                  # keep only the drawn rows, plus one pixel
            top, bottom = max(0, rows[0] - 1), min(band - 1, rows[-1] + 1)
            rgba, band = rgba[top * width * 4:(bottom + 1) * width * 4], bottom - top + 1
        ix0, ix1 = ink_box(rgba, width, band)
        ink_w = ix1 - ix0 + 1
        gap = card.get("gap", max(4, size // 2))

        def clear(x, y, w):
            return avoid is None or (x + w - 1 < avoid[0] - gap or x > avoid[2] + gap or
                                     y + band - 1 < avoid[1] - gap or y > avoid[3] + gap)
        if ink_w <= width - 2 * margin:
            part, w = crop(rgba, width, band, ix0, ix1)
            if y1 + gap + band <= highest and clear(ix0, y1 + gap, w):
                return part, w, band, ix0, y1 + gap
            if y0 - gap - band >= lowest and clear(ix0, y0 - gap - band, w):
                return part, w, band, ix0, y0 - gap - band
            if mask is None:
                mask = ink_mask(original, width, height, gap)
            for y in range(highest - band, lowest - 1, -4):
                # Flush left, flush right or centred; beside art drawn over the card, anywhere between.
                spots = [margin, width - margin - w, (width - w) // 2]
                if avoid is not None:
                    spots += range(margin, width - margin - w, 8)
                for x in spots:
                    if free(mask, x, y, x + w - 1, y + band - 1) and clear(x, y, w):
                        return part, w, band, x, y
        size -= 1
    raise ValueError("the English does not fit on the card at a readable size")


def render(spec_path=SPEC, disc_root=DISC_ROOT, only=None):
    spec = json.loads(Path(spec_path).read_text())
    out_dir = MOD / IMAGES
    out_dir.mkdir(parents=True, exist_ok=True)
    edits, problems, drawn = [], [], 0
    archives = {}
    for card in spec["cards"]:
        if card.get("skip") or not card.get("en", "").strip():
            continue
        if only and card["key"] not in only:
            continue
        archive_name, member = card["members"][0].split(":", 1)
        if archive_name not in archives:
            archives[archive_name] = open_archive((Path(disc_root) / archive_name).read_bytes())
        texture = Texture(archives[archive_name].find(member).data)
        try:
            rgba, w, band, x, y, shrink = fit(card, bytes(texture.rgba()),
                                              episode_tile_area(card["members"][0], disc_root))
        except ValueError as error:
            problems.append(f"{card['key']} ({card['members'][0]}): {error}")
            continue
        image = f"{IMAGES}/{card['key']}.png"
        if shrink:
            # One patch: the Japanese scaled down (computed at build from the player's texture) and the
            # English layer, which spans the patch, under it.
            (rx, ry, rw, rh), fill = shrink
            layer = bytearray(rw * rh * 4)
            for j in range(band):
                d = ((y - ry + j) * rw + x - rx) * 4
                layer[d:d + w * 4] = rgba[j * w * 4:(j + 1) * w * 4]
            _write_png(MOD / image, rw, rh, bytes(layer))
        else:
            _write_png(MOD / image, w, band, rgba)
        drawn += 1
        for where in card["members"]:
            archive_name, member = where.split(":", 1)
            if shrink:
                edits.append({"archive": archive_name, "member": member, "image": image, "at": [rx, ry],
                              "size": [rw, rh], "mode": "patch", "fill": fill,
                              "note": "title-card English, Japanese shrunk to make room (eva2_cards.py)"})
            else:
                edits.append({"archive": archive_name, "member": member, "image": image, "at": [x, y],
                              "mode": "over", "note": "title-card English (eva2_cards.py)"})
    manifest_path = MOD / "mod.json"
    manifest = json.loads(manifest_path.read_text())
    def ours(t):
        return t.get("image", "").startswith(IMAGES + "/")
    # A partial render (only=...) keeps the other cards' edits.
    kept = [t for t in manifest.get("textures", [])
            if not ours(t) or (only and Path(t["image"]).stem not in only)]
    manifest["textures"] = kept + edits
    manifest_path.write_text(json.dumps(manifest, ensure_ascii=False, indent=2) + "\n")
    return drawn, len(edits), problems


def _write_png(path, width, height, rgba):
    from eva2_assets import write_png
    write_png(str(path), width, height, rgba)


# ---------------------------------------------------------------- CLI --------


def cmd_scan(args):
    found = scan(args.disc_root)
    spec = json.loads(SPEC.read_text()) if SPEC.is_file() else {"cards": []}
    known = {c["key"]: c for c in spec["cards"]}
    added = 0
    for key, card in found.items():
        if key in known:
            known[key]["members"] = card["members"]
        else:
            spec["cards"].append({**card, "en": ""})
            added += 1
    SPEC.parent.mkdir(parents=True, exist_ok=True)
    SPEC.write_text(json.dumps(spec, ensure_ascii=False, indent=1) + "\n")
    print(f"{len(found)} cards on the disc, {added} new; {SPEC.relative_to(REPO)}")


def cmd_render(args):
    drawn, edits, problems = render(only=set(args.only) if args.only else None)
    for problem in problems:
        print(problem)
    print(f"{drawn} cards drawn, {edits} texture edits in mod.json, {len(problems)} problems")
    if problems:
        sys.exit(1)


def cmd_todo(args):
    spec = json.loads(SPEC.read_text())
    left = [c for c in spec["cards"] if not c.get("skip") and not c.get("en", "").strip()]
    for card in left:
        print(card["key"], card["kind"], card["size"], card["members"][0])
    print(f"{len(left)} cards without English")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest="command", required=True)
    p = sub.add_parser("scan")
    p.add_argument("--disc-root", default=DISC_ROOT)
    p.set_defaults(run=cmd_scan)
    p = sub.add_parser("render")
    p.add_argument("only", nargs="*", help="card keys to draw (default: all)")
    p.set_defaults(run=cmd_render)
    sub.add_parser("todo").set_defaults(run=cmd_todo)
    args = parser.parse_args()
    args.run(args)


if __name__ == "__main__":
    main()
