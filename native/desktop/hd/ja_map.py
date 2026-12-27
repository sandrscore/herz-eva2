"""Draw the scrolling street map of the Jet Alone minigame at 4x.

The map is eight tiles that follow each other in two columns and repeat. It is thin lines over their green
glow. Only the lines have red in them, which tells them apart. Lines along the rows and columns stay as they
are, since their edges lie on the pixels. The others are fitted and drawn anew. The glow is soft paint.
"""

import argparse
from pathlib import Path

import numpy as np
from copies import original
from pack import load_catalog
from PIL import Image
from scipy.ndimage import gaussian_filter, zoom

SCALE = 4
TILE = 256
INK = 0.05  # Red above this is a line, as a share of white.
# Even pixels in a row, or in a column, that make a straight line.
# Slanted lines have up to four in a row, two in a column.
RUN = 7, 4
NEAR = 1.15  # How far a pixel's center lies from the line it belongs to.
GAP = 2.6  # Slanted lines break off at the mouths of alleys. Those are three pixels wide.
SHORT = 4
SLANT = 0.35  # Anything steeper or flatter is a piece of a line along the pixels.
FRINGE = 2.1  # The faint pixels beside a line go this far.
REACH = 2.5  # How far apart ends may be that meet.


def catalog(folder):
    """{reference: number of the tile}"""
    rows = [r for r in load_catalog(folder) if r["archive"] == "GAME/JA.HAR"]
    return {r["rgba"]: int(name[6:]) for r in rows if (name := Path(r["member"]).stem).startswith("ja_map")}


def finished(folder):
    files = [(key, folder / "ja" / f"ja_map{i:02}.png") for key, i in catalog(folder).items()]
    return [(key, path) for key, path in files if path.is_file()]


def straight(ink, run):
    """Pixels of the lines along the rows."""
    found = np.zeros(ink.shape, bool)
    for y, row in enumerate(ink):
        x = 0
        while x < len(row):
            end = x + 1
            while end < len(row) and abs(row[end] - row[x]) < 0.12:
                end += 1
            if row[x] > 0.2 and end - x >= run:
                found[y, x:end] = True
            x = end
    return found


def longest(along):
    """The longest stretch of sorted positions without a gap, as a slice."""
    breaks = [0, *(np.flatnonzero(np.diff(along) > GAP) + 1), len(along)]
    a, b = max(zip(breaks, breaks[1:], strict=False), key=lambda s: along[s[1] - 1] - along[s[0]])
    return slice(a, b)


def members(spots, middle, way):
    """The pixels of a line through a point, in order along it."""
    away = spots - middle
    near = np.flatnonzero(abs(away @ (-way[1], way[0])) < NEAR)
    along = away[near] @ way
    near = near[np.argsort(along)]
    return near[longest(np.sort(along))] if len(near) else near


def slanted(ink, seed=1):
    """Fit lines to pixels one after another, the longest first: [[start, end, width, shade]], and what is left."""
    rng = np.random.default_rng(seed)
    left = ink.copy()
    lines = []
    while True:
        y, x = np.nonzero(left > INK)
        spots = np.stack([x, y], 1) + 0.5
        best = np.array([], int)
        for i in rng.permutation(len(spots))[:160]:
            near = np.hypot(*(spots - spots[i]).T)
            others = np.flatnonzero((near > 3) & (near < 40))
            for j in rng.permutation(others)[:12]:
                way = (spots[j] - spots[i]) / near[j]
                if min(abs(way)) > SLANT:
                    found = members(spots, spots[i], way)
                    if len(found) > len(best):
                        best = found
        if len(best) < SHORT:
            return lines, left
        for _ in range(4):
            weight = left[y[best], x[best]]
            middle = np.average(spots[best], axis=0, weights=weight)
            way = np.linalg.svd((spots[best] - middle) * np.sqrt(weight)[:, None], full_matrices=False)[2][0]
            again = members(spots, middle, way)
            if len(again) < SHORT or min(abs(way)) < SLANT:
                break
            best = again
        along = (spots[best] - middle) @ way
        low, high = along.min(), along.max()
        shade = np.percentile(left[y[best], x[best]], 90)
        shade = 1 if shade > 0.8 else shade
        away, on = abs((spots - middle) @ (-way[1], way[0])), (spots - middle) @ way
        beside = (away < FRINGE) & (on > low - 1) & (on < high + 1) & (left[y, x] < 0.55 * shade)
        beside[best] = True
        width = left[y[beside], x[beside]].sum() / shade / (high - low + 1)
        lines.append([middle + way * low, middle + way * high, width, shade])
        left[y[beside], x[beside]] = 0


def joined(lines, rows, columns):
    """Let the ends meet what they run into. Returns the corners where two slanted lines meet, with their widths."""
    ways = [(b - a) / np.hypot(*(b - a)) for a, b, _, _ in lines]
    ends = [(i, k) for i in range(len(lines)) for k in (0, 1)]
    corners, done = [], set()
    for n, (i, k) in enumerate(ends):
        for j, m in ends[n + 1 :]:
            if i == j or (i, k) in done or np.hypot(*(lines[i][k] - lines[j][m])) > REACH:
                continue
            turn = np.stack([ways[i], -ways[j]], 1)
            if abs(np.linalg.det(turn)) < 0.3 or (lines[i][3] == 1) != (lines[j][3] == 1):
                continue
            corner = lines[i][k] + ways[i] * np.linalg.solve(turn, lines[j][m] - lines[i][k])[0]
            if max(np.hypot(*(corner - lines[i][k])), np.hypot(*(corner - lines[j][m]))) < REACH:
                lines[i][k] = lines[j][m] = corner
                corners.append((corner, min(lines[i][2], lines[j][2]), lines[i][3]))
                done |= {(i, k), (j, m)}
    for i, k in ends:
        if (i, k) in done:
            continue
        end, way = lines[i][k], ways[i] if k else -ways[i]
        lines[i][k] = end + way * 0.5
        for step in np.arange(0.25, REACH, 0.25):
            x, y = np.floor(end + way * step).astype(int)
            if not (0 <= y < rows.shape[0] and 0 <= x < rows.shape[1]):
                break
            if rows[y, x] or columns[y, x]:
                # Stop just before the middle of the straight line, or a corner sticks out behind it.
                axis, middle = (1, y + 0.5) if rows[y, x] else (0, x + 0.5)
                lines[i][k] = end + way * ((middle - end[axis]) / way[axis] - 0.3)
                break
    return corners


def covered(size, start, end, width):
    """How much of each enlarged pixel a line covers, or a dot if it has no length, and where."""
    way = end - start
    long = np.hypot(*way)
    way = way / long if long else np.array([1.0, 0.0])
    low = np.maximum(np.floor((np.minimum(start, end) - 3) * SCALE), 0).astype(int)
    high = np.minimum(np.ceil((np.maximum(start, end) + 3) * SCALE), np.array(size) * SCALE).astype(int)
    y, x = np.mgrid[low[1] : high[1], low[0] : high[0]]
    away = (np.stack([x, y], 2) + 0.5) / SCALE - (start + end) / 2
    if long:
        beyond = np.maximum(abs(away @ way) - long / 2, abs(away @ (-way[1], way[0])) - width / 2)
    else:
        beyond = np.hypot(away[..., 0], away[..., 1]) - width / 2
    return (slice(low[1], high[1]), slice(low[0], high[0])), (0.5 - beyond * SCALE).clip(0, 1)


def glow(disc, ink):
    """The green light without the lines on it."""
    clear = (ink < 0.01).astype(float)[..., None]
    soft = (1.5, 1.5, 0)
    # The map repeats downwards.
    mode = ("wrap", "nearest", "nearest")
    under = gaussian_filter(disc * clear, soft, mode=mode) / gaussian_filter(clear, soft, mode=mode).clip(1e-6)
    paint = gaussian_filter(np.where(clear, disc, under), (0.8, 0.8, 0), mode=mode)
    rim = 8
    paint = np.pad(paint, ((rim, rim), (0, 0), (0, 0)), mode="wrap")
    large = np.stack([zoom(paint[..., c], SCALE, order=3, mode="nearest", grid_mode=True) for c in range(3)], 2)
    return large[rim * SCALE : -rim * SCALE]


def draw(disc):
    """The whole map: its picture as an array, enlarged."""
    ink = ((disc[..., 0] - 2) / 253).clip(0, 1)
    rows, columns = straight(ink, RUN[0]), straight(ink.T, RUN[1]).T
    exact = rows | columns
    lines, left = slanted(np.where(exact, 0, ink))
    exact |= left > INK
    corners = joined(lines, rows, columns)
    shapes = lines + [(spot, spot, width, shade) for spot, width, shade in corners]
    art = glow(disc, ink)

    def copied(which):
        big = which.repeat(SCALE, 0).repeat(SCALE, 1)
        art[big] = disc.repeat(SCALE, 0).repeat(SCALE, 1)[big]

    size = disc.shape[1::-1]
    copied(exact & (ink < 0.9))
    for start, end, width, shade in sorted(shapes, key=lambda line: line[3]):
        color = 255.0
        if shade < 0.9:
            y, x = np.nonzero(abs(ink - shade) < 0.02)
            color = np.median(disc[y, x], 0)
        place, cover = covered(size, start, end, width)
        art[place] += cover[..., None] * (color - art[place])
    copied(exact & (ink >= 0.9))
    return art, lines


def render(folder):
    tiles = catalog(folder)
    keys = {i: key for key, i in tiles.items()}
    disc = [np.asarray(original(folder, keys[i]).convert("RGB"), float) for i in range(8)]
    art, lines = draw(np.vstack([np.hstack(disc[i : i + 2]) for i in range(0, 8, 2)]))
    (folder / "ja").mkdir(exist_ok=True)
    side = TILE * SCALE
    for i in range(8):
        y, x = i // 2 * side, i % 2 * side
        tile = np.rint(art[y : y + side, x : x + side]).clip(0, 255).astype(np.uint8)
        Image.fromarray(tile).save(folder / "ja" / f"ja_map{i:02}.png", compress_level=1)
    print(f"8 tiles, {len(lines)} slanted lines")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--folder", type=Path, default=Path("build/native/hd"))
    render(**vars(parser.parse_args()))
