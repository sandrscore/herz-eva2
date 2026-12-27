"""Draw the text cards at 4x from the disc's own lettering.

The cards are white letters on black, or with a thin black rim on nothing. Every different letter is
traced once (outlines.py). The English lines of the translation are set again in the font that drew them,
at the place and size of the layer in mods/translation-en, over the traced Japanese of the same card.
"""

import argparse
import csv
import json
import subprocess
from collections import namedtuple
from concurrent.futures import ProcessPoolExecutor, as_completed
from hashlib import sha256
from html import escape
from io import BytesIO
from pathlib import Path

import numpy as np
import outlines
from copies import original
from pack import load_catalog
from PIL import Image

MOD = Path(__file__).parents[3] / "mods/translation-en"
SIZE = 512, 448
FINE = {"s009_02a"}  # A card with more tones than the others, which have a palette of 16.
SCALE = 4
OVER = 2  # The vector picture is drawn this much larger and averaged, for smoother edges.
RIM = 0.7  # Width of the black rim on the clear cards, in disc pixels.

# base is the Japanese card's reference. Only a translated card has a layer, an edit in the mod.
Card = namedtuple("Card", "key name base layer")


def catalog(folder):
    """Every text card: {reference: Card}."""
    edits = json.loads((MOD / "mod.json").read_text())["textures"]
    layers = {(e["archive"], e["member"]): e for e in edits if (e.get("image") or "").startswith("textures/cards/")}
    rows = [
        row
        for row in load_catalog(folder)
        if row.get("rgba")
        and tuple(row["size"]) == SIZE
        and (row["bits"] == 4 or Path(row["member"]).stem in FINE)
        and row["archive"].startswith(("EVENT/", "GAME/", "IM/"))
    ]
    japanese = {(r["archive"], r["index"]): r["rgba"] for r in rows if r["lang"] == "base"}
    found = {}
    for row in rows:
        base = japanese[row["archive"], row["index"]]
        layer = None
        if row["rgba"] != base:
            layer = layers.get((row["archive"], row["member"] or f"#{row['index']}"))
            if not layer:
                raise ValueError(f"{row['archive']} {row['member']}: no layer in the translation")
        name = Path(row["member"] or row["archive"]).stem
        found.setdefault(row["rgba"], Card(row["rgba"], name, base, layer))
    return found


def targets(folder):
    return {
        key: folder / "cards" / f"{card.name}-{'en-' if card.layer else ''}{key[:8]}.png"
        for key, card in catalog(folder).items()
    }


def finished(folder):
    return [(key, path) for key, path in targets(folder).items() if path.is_file()]


def colors(image):
    """The color of the card, or None if it is clear, and of its letters."""
    data = np.asarray(image.convert("RGBA")).reshape(-1, 4)
    if data[0, 3] == 0:
        return None, (255, 255, 255)
    found, count = np.unique(data[:, :3], axis=0, return_counts=True)
    card = data[0, :3].astype(int)
    away = np.abs(found - card).sum(1)
    letters = found[np.where(away > 0.8 * away.max(), count, 0).argmax()]
    return tuple(card.tolist()), tuple(letters.tolist())


def ink(image, card, letters):
    """How much of every pixel the letters cover."""
    data = np.asarray(image.convert("RGBA")).astype(float)
    card = np.array(card or (0, 0, 0), float)
    way = np.array(letters) - card
    return np.clip((data[..., :3] - card) @ way / (way @ way), 0, 1) * (data[..., 3] / 255)


def fingerprint(cover):
    return sha256(str(cover.shape).encode() + np.round(cover * 255).astype(np.uint8).tobytes()).hexdigest()


def trace_letter(cover, path, plain=False):
    shape, off = outlines.trace(cover, plain)
    save(path, json.dumps({"off": round(off, 3), "shape": shape}).encode())
    return off


def save(path, data):
    temp = path.with_suffix(".tmp")
    temp.write_bytes(data)
    temp.replace(path)


def draw(svg):
    done = subprocess.run(["rsvg-convert"], input=svg.encode(), capture_output=True, check=True)
    return Image.open(BytesIO(done.stdout)).convert("RGBA")


def sheet(body, scale=1, size=SIZE):
    w, h = size
    return (
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{w * scale}" height="{h * scale}" '
        f'viewBox="0 0 {w} {h}">{body}</svg>'
    )


def english(lines, size, outlined, x=0, y=0):
    """The lines as tools/translation/eva2_cards.py sets them, moved by x and y."""
    rim = f'stroke="#000" stroke-width="{max(2, size // 8)}" stroke-linejoin="round" paint-order="stroke"'
    return "".join(
        f'<text x="{SIZE[0] / 2 + x}" y="{size + i * round(size * 1.25) + y}" text-anchor="middle" '
        f'font-family="Noto Serif" font-weight="bold" font-size="{size}" fill="#fff" {rim if outlined else ""}>'
        f"{escape(line)}</text>"
        for i, line in enumerate(lines)
    )


def drawn(image):
    """The part of a layer that has ink, and where it starts."""
    box = image.getchannel("A").point(lambda a: 255 if a > 32 else 0).getbbox()
    return np.asarray(image.crop(box)).astype(int), box[:2]


def caption(layer):
    """The English lines of a card, at the size and place that repeat the translation's layer."""
    specs = json.loads((MOD / "textures/cards.json").read_text())["cards"]
    (spec,) = (card for card in specs if card["key"] == Path(layer["image"]).stem)
    lines, outlined = spec["en"].split("\n"), spec["kind"] == "clear"
    with Image.open(MOD / layer["image"]) as image:
        want, (left, top) = drawn(image.convert("RGBA"))
    best = None
    for size in range(8, 61):
        found, (x, y) = drawn(draw(sheet(english(lines, size, outlined))))
        if found.shape == want.shape:
            off = float(np.abs(found - want).mean())
            if best is None or off < best[0]:
                best = off, size, left + layer["at"][0] - x, top + layer["at"][1] - y
    if best is None or best[0] > 1:
        raise ValueError(f"{layer['image']}: the English lines have changed, best match {best}")
    return english(lines, best[1], outlined, *best[2:])


def shrunk(layer):
    """The SVG transform of a card whose Japanese the translation scales down to make room."""
    if layer.get("mode") != "patch":
        return ""
    scale, down, *_ = layer["fill"].removeprefix("shrink:").split(",")
    (x, y), w, scale = layer["at"], layer["size"][0], float(scale)
    # The translation samples the last of the pixels that share a place, which moves the art by half a one.
    x += (w - round(w * scale)) // 2 - x * scale + 0.5
    y += int(down) - y * scale + 0.5
    return f' transform="translate({x:.3f} {y:.3f}) scale({scale})"'


def hexed(color):
    return "#{:02x}{:02x}{:02x}".format(*color)


def render_card(folder, card, path):
    """Draw one card and compare it with the disc at the disc's size."""
    base = original(folder, card.base)
    paper, letters = colors(base)
    shapes = ""
    for cover, spot in outlines.pieces(ink(base, paper, letters)):
        shape = json.loads((folder / "cards/letters" / (fingerprint(cover) + ".json")).read_text())["shape"]
        shapes += f'<path d="{outlines.path(shape, *spot)}"/>'
    move = shrunk(card.layer) if card.layer else ""
    body = f'<g fill="{hexed(letters)}"{move}>{shapes}</g>'
    if paper:
        body = f'<rect width="100%" height="100%" fill="{hexed(paper)}"/>' + body
    else:
        body = f'<g stroke="#000" stroke-width="{2 * RIM}" stroke-linejoin="round"{move}>{shapes}</g>' + body
    if card.layer:
        body += caption(card.layer)
    svg = sheet(body, SCALE * OVER)
    # Averaged with premultiplied color, so that clear pixels do not darken an edge.
    art = draw(svg).convert("RGBa").reduce(OVER).convert("RGBA")
    data = BytesIO()
    (art.convert("RGB") if paper else art).save(data, "PNG", compress_level=1)
    path.with_suffix(".svg").write_text(svg)
    small = art.convert("RGBa").reduce(SCALE).convert("RGBA")
    off = np.abs(ink(small, paper, letters) - ink(original(folder, card.key), paper, letters))
    save(path, data.getvalue())
    return {"card": path.stem, "off": int((off > 0.25).sum()), "worst": round(float(off.max()), 2), "key": card.key}


def render(folder, workers, rebuild):
    (folder / "cards/letters").mkdir(parents=True, exist_ok=True)
    cards, files = catalog(folder), targets(folder)
    letters, plain = {}, set()
    for key in {card.base for card in cards.values()}:
        base = original(folder, key)
        paper, color = colors(base)
        for cover, _ in outlines.pieces(ink(base, paper, color)):
            name = fingerprint(cover)
            letters[name] = cover
            # The stripes and large letters of the two red ALERT screens.
            if paper and max(paper) > 100 and max(cover.shape) > 40:
                plain.add(name)
    paths = {name: folder / "cards/letters" / (name + ".json") for name in letters}
    # The largest first, so that no slow one is left for the end.
    todo = sorted((n for n in letters if rebuild or not paths[n].exists()), key=lambda n: -letters[n].size)
    print(f"{len(cards)} cards, {len(letters)} different letters, {len(todo)} to trace", flush=True)
    with ProcessPoolExecutor(workers) as pool:
        jobs = [pool.submit(trace_letter, letters[n], paths[n], n in plain) for n in todo]
        for i, job in enumerate(as_completed(jobs), 1):
            job.result()
            if i % 100 == 0 or i == len(jobs):
                print(f"{i}/{len(jobs)} letters", flush=True)
        jobs = [pool.submit(render_card, folder, cards[key], path) for key, path in files.items()]
        report = sorted((job.result() for job in jobs), key=lambda r: (-r["off"], -r["worst"]))
    with (folder / "cards/report.csv").open("w", newline="") as f:
        table = csv.DictWriter(f, ["card", "off", "worst", "key"])
        table.writeheader()
        table.writerows(report)
    print(f"{len(report)} cards drawn. Furthest from the disc:")
    for row in report[:10]:
        print(f"  {row['card']}: {row['off']} pixels off by a quarter, worst {row['worst']}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--folder", type=Path, default=Path("build/native/hd"))
    parser.add_argument("--workers", type=int, default=10)
    parser.add_argument("--rebuild", action="store_true", help="trace every letter again")
    render(**vars(parser.parse_args()))
