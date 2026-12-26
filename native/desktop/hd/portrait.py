"""Enlarge a cel portrait to 4x by sharpening the lines it has. Nothing is added.

Each step finds the direction of every line, smooths along it and moves color across it
towards the side it belongs to (a coherence-enhancing shock filter). In between, the result
is corrected so that shrinking it gives the disc's pixels again. Colors are premultiplied.
"""

import argparse
from pathlib import Path

import numpy as np
from pack import compile_pack, load_catalog
from PIL import Image

# Transparency counts as this brightness, so that an outline stays a line at the edge.
BACKDROP = 0.8


def blur(a, sigma):
    reach = max(1, int(3 * sigma + 0.5))
    weights = np.exp(-(np.arange(-reach, reach + 1) ** 2) / (2 * sigma * sigma))
    weights /= weights.sum()
    for axis in (0, 1):
        pad = [(reach, reach) if i == axis else (0, 0) for i in range(a.ndim)]
        p = np.pad(a, pad, mode="edge")
        a = sum(w * p.take(range(i, i + a.shape[axis]), axis) for i, w in enumerate(weights))
    return a


def shift(a, dy, dx):
    p = np.pad(a, [(1, 1), (1, 1)] + [(0, 0)] * (a.ndim - 2), mode="edge")
    h, w = a.shape[:2]
    return p[1 + dy : 1 + dy + h, 1 + dx : 1 + dx + w]


def sample(a, across, down):
    """Values at an offset from each pixel, between pixels as well."""
    h, w = a.shape[:2]
    y, x = np.mgrid[:h, :w].astype(float)
    x, y = (x + across).clip(0, w - 1.001), (y + down).clip(0, h - 1.001)
    i, j = y.astype(int), x.astype(int)
    v, u = (y - i)[..., None], (x - j)[..., None]
    top = a[i, j] * (1 - u) + a[i, j + 1] * u
    return top * (1 - v) + (a[i + 1, j] * (1 - u) + a[i + 1, j + 1] * u) * v


def step(image, fine, wide, pull, smooth):
    g = blur(image, fine)
    g = np.concatenate([g[..., :3] + BACKDROP * (1 - g[..., 3:]), g[..., 3:]], 2)
    dx = (shift(g, 0, 1) - shift(g, 0, -1)) / 2
    dy = (shift(g, 1, 0) - shift(g, -1, 0)) / 2
    xx, xy, yy = (blur((a * b).sum(2), wide) for a, b in ((dx, dx), (dx, dy), (dy, dy)))
    angle = np.arctan2(2 * xy, xx - yy) / 2
    c, s = np.cos(angle), np.sin(angle)
    if pull:
        f = g[..., :3] @ [0.3, 0.55, 0.15]
        bend_x = shift(f, 0, 1) + shift(f, 0, -1) - 2 * f
        bend_y = shift(f, 1, 0) + shift(f, -1, 0) - 2 * f
        twist = (shift(f, 1, 1) + shift(f, -1, -1) - shift(f, 1, -1) - shift(f, -1, 1)) / 4
        bend = c * c * bend_x + 2 * c * s * twist + s * s * bend_y
        slope = c * (shift(f, 0, 1) - shift(f, 0, -1)) + s * (shift(f, 1, 0) - shift(f, -1, 0))
        move = np.sign(-bend * slope) * np.clip(np.abs(bend) * 60, 0, 1) * pull
        image = sample(image, c * move, s * move)
    sure = np.sqrt((xx - yy) ** 2 + 4 * xy**2) / (xx + yy + 1e-5)
    part = sure[..., None] * smooth
    along = (sample(image, -s, c) + sample(image, s, -c) + image) / 3
    return (1 - part) * image + part * along


def enlarge(a, scale):
    size = a.shape[1] * scale, a.shape[0] * scale
    planes = (Image.fromarray(p.astype("float32")).resize(size, Image.Resampling.BICUBIC) for p in a.transpose(2, 0, 1))
    return np.stack([np.asarray(p) for p in planes], 2).astype(float)


def limit(a):
    alpha = a[..., 3:].clip(0, 1)
    return np.concatenate([a[..., :3].clip(0, alpha), alpha], 2)


def correct(a, source, scale, amount):
    h, w = source.shape[:2]
    small = a.reshape(h, scale, w, scale, -1).mean((1, 3))
    return limit(a + amount * enlarge(source - small, scale))


def portrait(image):
    source = np.asarray(image.convert("RGBA")) / 255
    source = np.concatenate([source[..., :3] * source[..., 3:], source[..., 3:]], 2)
    a = limit(enlarge(source, 2))
    # Follow the lines first, which removes the pixel steps, and only then sharpen.
    for _ in range(3):
        a = step(a, 0.6, 1.4, 0, 0.9)
    for amount in (0.6, 0.5, 0.4):
        a = correct(a, source, 2, amount)
        for _ in range(3):
            a = step(a, 0.6, 1.5, 0.35, 0.8)
    a = limit(enlarge(a, 2))
    for _ in range(4):
        a = step(a, 1, 2.5, 0, 0.9)
    for amount in (0.5, 0.25, 0):
        a = correct(a, source, 4, amount)
        for _ in range(4):
            a = step(a, 1, 2.5, 0.35, 0.8)
    a = limit(a)
    a[..., :3] /= np.maximum(a[..., 3:], 1e-6)
    return Image.fromarray((a.clip(0, 1) * 255 + 0.5).astype("uint8"), "RGBA")


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--folder", type=Path, default=Path("build/native/hd"))
    p.add_argument("--glyphs", type=Path)
    p.add_argument("output", type=Path)
    p.add_argument("members", nargs="+", help="for example stface01.zpt")
    a = p.parse_args()
    art = {}
    for row in load_catalog(a.folder):
        if row["member"] in a.members and row["rgba"] not in art:
            with Image.open(a.folder / "original" / f"{row['rgba']}-{row['size'][0]}.png") as image:
                file = a.folder / f"{Path(row['member']).stem}-{row['rgba'][:8]}.png"
                portrait(image).save(file)
            art[row["rgba"]] = file
    compile_pack(a.folder, [], list(art.items()), a.output, a.glyphs)
