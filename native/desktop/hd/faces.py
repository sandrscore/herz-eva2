"""Enlarge the conversation portraits to 3x: 179 bodies and the mouths and eyes drawn over them.

These are the disc's largest drawings of the characters, so one faithful model does nearly all of it.
On its own it narrows the round pupils of colored eyes to a V, so the eyes are its average with the
sharp model. A mouth or an eye is enlarged in place on its body and then cut out, so no seam shows.
"""

import argparse
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

import numpy as np
from pack import load_catalog
from PIL import Image, ImageChops, ImageDraw, ImageFilter
from upscale import SCALE as MODEL_SCALE
from upscale import upscale

ARCHIVES = "FACE/"
SCALE = 3
# Native pixels kept around the mouth and eyes, so that the model sees what they join
AROUND = 24
BATCH = 12


def rows(folder):
    """The catalog rows by name: f01_01_1 is a body, f01_01_2 holds its mouths and eyes."""
    return {Path(r["member"]).stem: r for r in load_catalog(folder) if r["archive"].startswith(ARCHIVES)}


def load(folder, row):
    (file,) = (folder / "original").glob(f"{row['rgba']}-*.png")
    with Image.open(file) as image:
        return image.convert("RGBA")


def parts(row):
    """Each cell of a sheet with its place on the body: three mouths, then three pairs of eyes.
    The last cell is not a picture. It holds the two places."""
    cells = [tuple(c[3:]) for c in row["cells"]]
    mouth, eyes = cells[7][:2], cells[7][2:]
    # The game stores a width and height one less than what it draws.
    return [((x, y, x + w + 1, y + h + 1), mouth if k < 3 else eyes) for k, (x, y, w, h) in enumerate(cells[1:7])]


def onto_body(body, sheet, row, n):
    """The body with its nth mouth and nth eyes, as the game draws them."""
    image = body.copy()
    for box, at in (parts(row)[n], parts(row)[n + 3]):
        image.alpha_composite(sheet.crop(box), at)
    return image


def region(row, size):
    """The part of the body to enlarge for a sheet."""
    boxes = [(x, y, x + b[2] - b[0], y + b[3] - b[1]) for b, (x, y) in parts(row)]
    x0, y0 = (max(0, min(b[k] for b in boxes) - AROUND) for k in (0, 1))
    x1, y1 = (min(size[k], max(b[k + 2] for b in boxes) + AROUND) for k in (0, 1))
    return x0, y0, x1, y1


def reduced(image, size):
    """The models only enlarge 4x. Clear pixels must not tint the edges on the way down."""
    return image.convert("RGBa").resize([v * SCALE for v in size], Image.Resampling.LANCZOS).convert("RGBA")


def with_eyes(face, soft, sharp, row, origin):
    """The enlarged face with the average of two models around the eyes."""
    at = [((x - origin[0]) * MODEL_SCALE, (y - origin[1]) * MODEL_SCALE) for _, (x, y) in parts(row)[3:]][0]
    width, height = (max(b[k + 2] - b[k] for b, _ in parts(row)[3:]) * MODEL_SCALE for k in (0, 1))
    # A little wider than the eyes that are cut out, so that a cut never runs through the blend
    edge = 4 * MODEL_SCALE
    mask = Image.new("L", soft.size)
    ImageDraw.Draw(mask).rectangle((at[0] - edge, at[1] - edge, at[0] + width + edge, at[1] + height + edge), fill=255)
    result = face.copy()
    place = [v * MODEL_SCALE for v in origin[:2]] if face.size != soft.size else (0, 0)
    result.paste(Image.blend(soft, sharp, 0.5), tuple(place), mask.filter(ImageFilter.GaussianBlur(6)))
    return result


def cut_sheet(sheet, row, faces, origin):
    """The mouths and eyes of three enlarged faces, laid out like the disc's sheet."""
    art = sheet.resize([v * SCALE for v in sheet.size], Image.Resampling.NEAREST)
    for k, (box, at) in enumerate(parts(row)):
        x, y = ((at[i] - origin[i]) * SCALE for i in (0, 1))
        large = [v * SCALE for v in box]
        cell = faces[k % 3].crop((x, y, x + large[2] - large[0], y + large[3] - large[1]))
        cell.putalpha(ImageChops.darker(cell.getchannel("A"), art.crop(large).getchannel("A")))
        art.paste(cell, large[:2])
    return art


def save(job):
    out, name, body, art, sheet, row, box = job
    whole, *faces = [
        with_eyes(face, soft, sharp, row, box) for face, (soft, sharp) in zip([body] + [a[0] for a in art[1:]], art, strict=True)
    ]
    size = [v // MODEL_SCALE for v in body.size]
    reduced(whole, size).save(out / f"{name}_1.png", compress_level=1)
    size = box[2] - box[0], box[3] - box[1]
    cut_sheet(sheet, row, [reduced(f, size) for f in faces], box).save(out / f"{name}_2.png", compress_level=1)


def render(folder, tools, names=()):
    known = rows(folder)
    out = folder / "faces"
    out.mkdir(exist_ok=True)
    every = sorted({n[:-2] for n in known})
    if set(names) - set(every):
        raise ValueError(f"unknown portraits: {sorted(set(names) - set(every))}")
    names = names or every
    for start in range(0, len(names), BATCH):
        bodies, crops, jobs = {}, {}, []
        for name in names[start : start + BATCH]:
            row = known[name + "_2"]
            body, sheet = load(folder, known[name + "_1"]), load(folder, row)
            box = region(row, body.size)
            bodies[name] = body
            crops[f"{name}-body"] = body.crop(box)
            for n in range(3):
                crops[f"{name}-{n}"] = onto_body(body, sheet, row, n).crop(box)
            jobs.append((name, sheet, row, box))
        whole = upscale(bodies, tools, ["soft"])
        close = upscale(crops, tools, ["soft", "sharp"])
        work = [
            (
                out,
                name,
                whole[name]["soft"],
                [tuple(close[f"{name}-{n}"].values()) for n in ("body", 0, 1, 2)],
                sheet,
                row,
                box,
            )
            for name, sheet, row, box in jobs
        ]
        with ProcessPoolExecutor(6) as pool:
            list(pool.map(save, work))
        print(f"{min(start + BATCH, len(names))}/{len(names)}", flush=True)


def finished(folder):
    """(reference, file) pairs for a pack, for the pictures that render has written."""
    files = {row["rgba"]: folder / "faces" / f"{name}.png" for name, row in rows(folder).items()}
    return [(key, file) for key, file in files.items() if file.exists()]


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--folder", type=Path, default=Path("build/native/hd"))
    parser.add_argument("--tools", type=Path, help="folder with the upscalers (default: FOLDER/upscalers)")
    parser.add_argument("names", nargs="*", help="only these, for example f01_01")
    a = parser.parse_args()
    render(a.folder, a.tools or a.folder / "upscalers", a.names)
