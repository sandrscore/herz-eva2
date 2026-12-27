"""Render the approved 4x contour trace for the stills, the painted backgrounds and the travel menus."""

import argparse
import re
from concurrent.futures import ProcessPoolExecutor, as_completed
from pathlib import Path

import numpy as np
import redraws
import stills
from copies import original
from pack import load_catalog
from pair_contours import coverage, draw, paths
from PIL import Image
from scipy.ndimage import distance_transform_edt
from trace_study import rgb

# Gendo's office, an office ceiling and the empty bath: places that are one painting.
MAPS = {"fm008a", "fm010a", "fm017a"}
SCALE = 4
# Other painted scenes: backgrounds of events, of the briefing and of the menus, and a still that the
# minigame keeps to itself.
SCENES = {
    "fm033a", "im066000", "im057602", "im060502", "f006_01a", "e002_16a", "e002_18a", "s010_01a", "f067_01a",
    "IM003501", "IM033101", "IM033102", "IM035901", "IM035902", "IM035903", "IM048601", "IM050401", "IM066600",
    "rslt_bg", "f013_13a", "eye4", "eye5", "eye6", "eye7", "myroom01", "myroom02", "titlebg",
}  # fmt: skip
# The shape is in the alpha of these. Emblems and views of a room have a hard edge, and lit lettering a soft one.
HARD, LIT = {"s010_01a", "f067_01a", "myroom01", "myroom02"}, {"IM033101"}
# These repeat in both directions.
TILES = {"titlebg"}
# The cards of the travel menus: a frame of rings two or three pixels wide around a painting.
CARD = re.compile(r"[nw]map_b\d\d")
BACKDROP = re.compile(r"[nw]map_a\d\d")
RINGS, RING = (0, 2, 5, 7), (0, 2)
SINGLE = {"nmap_b06": 4.6, "wmap_b08": 3.7}
CORNER = 3.7


def paintings(folder):
    rows = [r for r in load_catalog(folder) if r["archive"].startswith("MAP/")]
    return {r["rgba"]: name for r in rows if (name := Path(r["member"]).stem) in MAPS}


def scenes(folder):
    """Terminal Dogma and SCENES. Some have several names, or black and clear versions."""
    found = {}
    for row in load_catalog(folder):
        name = Path(row["member"] or row["archive"]).stem
        if name in SCENES or row["archive"] == "GAME/DOGMA.HAR" and tuple(row["size"]) == (512, 256):
            found.setdefault(row["rgba"], name)
    return found


def travel(folder):
    """The places of the travel menus and the dim pictures behind them. Some are in the archives twice."""
    found = {}
    for row in load_catalog(folder):
        name = Path(row["member"]).stem
        menu = row["archive"] in ("GAME/NERVMAP.HAR", "GAME/WORLDMAP.HAR")
        if menu and (CARD.fullmatch(name) or BACKDROP.fullmatch(name)):
            found.setdefault(row["rgba"], name)
    return found


def targets(folder):
    # Keep the dedicated drawings, including the two password languages.
    drawn = redraws.catalog(folder)
    return {
        key: folder / "contours" / f"{name}-{key[:8]}.png"
        for key, name in (stills.catalog(folder) | paintings(folder) | scenes(folder) | travel(folder)).items()
        if key not in drawn
    }


def finished(folder):
    return [(key, path) for key, path in targets(folder).items() if path.is_file()]


def rounded(size, edge, radius):
    """How much of each pixel a rounded rectangle covers that lies `edge` pixels inside the picture."""
    w, h = size
    x, y = (np.abs((np.arange(n * SCALE) + 0.5) / SCALE - n / 2) - (n / 2 - edge - radius) for n in (w, h))
    x, y = np.meshgrid(x, y)
    beyond = np.hypot(x.clip(0), y.clip(0)) + np.maximum(x, y).clip(None, 0) - radius
    return (0.5 - beyond * SCALE).clip(0, 1)


def framed(disc, name):
    """Trace the painting without its frame, which would bleed into it, and draw the frame around it."""
    data = np.asarray(disc.convert("RGB"), float)
    h, w = data.shape[:2]
    edges, radius = (RING, SINGLE[name]) if name in SINGLE else (RINGS, CORNER)
    e = edges[-1]
    inside = data[e : h - e, e : w - e]
    # Its corners belong to the frame. Continue the nearest paint there.
    rim = np.abs(inside - data[0, w // 2]).max(2) < 3
    corner = np.zeros(rim.shape, bool)
    for y in (slice(5), slice(-5, None)):
        for x in (slice(5), slice(-5, None)):
            corner[y, x] = rim[y, x]
    y, x = distance_transform_edt(corner, return_distances=False, return_indices=True)
    pad = e * SCALE
    art = np.pad(draw(inside[y, x], SCALE), ((pad, pad), (pad, pad), (0, 0)), mode="edge")
    inner = rounded((w, h), e, radius)[..., None]
    border = np.empty_like(art)
    border[:] = data[h // 2, 0]
    for edge in edges[1:-1]:
        part = rounded((w, h), edge, radius)[..., None]
        border += part * (data[h // 2, edge] - border)
    art = rgb(border + inner * (art - border))
    art.putalpha(Image.fromarray((rounded((w, h), 0, radius) * 255).round().astype(np.uint8)))
    return art


def cut_out(disc, soft):
    """Trace a shape on nothing: the paint continued past its edge, and the edge itself."""
    data = np.asarray(disc, float)
    alpha = data[..., 3]
    y, x = distance_transform_edt(alpha < alpha.max() / 2, return_distances=False, return_indices=True)
    art = rgb(draw(data[y, x, :3], SCALE))
    h, w = alpha.shape
    levels = (np.arange(16) + 0.5) / 16 if soft else [0.5]
    edge = alpha.max() * np.mean([1 - coverage(paths(alpha, alpha.max() * v), (w, h), SCALE) for v in levels], 0)
    art.putalpha(Image.fromarray(np.rint(edge).clip(0, 255).astype(np.uint8)))
    return art


def tiled(disc):
    """Trace a picture that repeats, with its neighbors around it."""
    rim = 16
    data = np.pad(np.asarray(disc.convert("RGB"), float), ((rim, rim), (rim, rim), (0, 0)), mode="wrap")
    cut = slice(rim * SCALE, -rim * SCALE)
    return rgb(draw(data, SCALE)[cut, cut])


def render_one(folder, key, path):
    disc = original(folder, key)
    name = path.stem.rpartition("-")[0]
    alpha = disc.getchannel("A")
    if CARD.fullmatch(name):
        art = framed(disc, name)
    elif name in HARD | LIT:
        art = cut_out(disc, name in LIT)
    elif name in TILES:
        art = tiled(disc)
    else:
        art = rgb(draw(np.asarray(disc.convert("RGB"), float), SCALE))
        if alpha.getextrema() != (255, 255):
            art.putalpha(alpha.resize(art.size, Image.Resampling.NEAREST))
    temp = path.with_suffix(".tmp")
    art.save(temp, "PNG", compress_level=1)
    temp.replace(path)
    return path.name


def render(folder, workers, rebuild):
    (folder / "contours").mkdir(exist_ok=True)
    files = targets(folder)
    with ProcessPoolExecutor(workers) as pool:
        jobs = [
            pool.submit(render_one, folder, key, path)
            for key, path in files.items()
            if rebuild or not path.exists()
        ]
        for i, job in enumerate(as_completed(jobs), 1):
            print(f"{i}/{len(jobs)} {job.result()}", flush=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--folder", type=Path, default=Path("build/native/hd"))
    parser.add_argument("--workers", type=int, default=4)
    parser.add_argument(
        "--rebuild", action="store_true", help="replace existing traces"
    )
    render(**vars(parser.parse_args()))
