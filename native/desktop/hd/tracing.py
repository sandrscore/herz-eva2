"""Trace a layer of flat artwork, given how much of each pixel it covers."""

import numpy as np


def contours(field, level=0.5):
    """Closed outlines around the parts above a level, in pixel units. Holes turn the other way."""
    f = np.pad(np.asarray(field, float), 1) - level
    f[f == 0] = 1e-9
    links = {}

    def crossing(a, b):
        (ay, ax), (by, bx) = a, b
        t = f[a] / (f[a] - f[b])
        return ax + (bx - ax) * t - 0.5, ay + (by - ay) * t - 0.5

    inside = f > 0
    mixed = inside[:-1, :-1].astype(int) + inside[1:, :-1] + inside[:-1, 1:] + inside[1:, 1:]
    for y, x in zip(*np.nonzero((mixed > 0) & (mixed < 4)), strict=True):
        y, x = int(y), int(x)
        corners = [(y, x), (y, x + 1), (y + 1, x + 1), (y + 1, x)]
        edges = [(corners[i], corners[(i + 1) % 4]) for i in range(4)]
        # Edges are named by their sorted ends. Where only opposite corners are inside, they
        # are joined if the middle is inside as well.
        leave = [i for i, (a, b) in enumerate(edges) if inside[a] and not inside[b]]
        enter = [i for i, (a, b) in enumerate(edges) if not inside[a] and inside[b]]
        joined = sum(f[c] for c in corners) > 0
        for i in leave:
            j = enter[0] if len(enter) == 1 else (i + (1 if joined else -1)) % 4
            links[tuple(sorted(edges[j]))] = tuple(sorted(edges[i]))
    outlines = []
    while links:
        start, at = links.popitem()
        line = [start]
        while at != start:
            line.append(at)
            at = links.pop(at)
        outlines.append(np.array([crossing(a, b) for a, b in line]))
    return outlines


def simplify(points, tolerance):
    """Douglas-Peucker on a closed outline. Returns the indices kept."""
    far = int(np.hypot(*(points - points.mean(0)).T).argmax())
    n = len(points)
    ring = np.vstack([points, points])

    def split(a, b):
        if b - a < 2:
            return []
        d = ring[b] - ring[a]
        length = np.hypot(*d)
        rest = ring[a + 1 : b] - ring[a]
        away = np.abs(rest @ [-d[1], d[0]]) / length if length > 1e-6 else np.hypot(*rest.T)
        i = int(away.argmax())
        if away[i] <= tolerance:
            return []
        i += a + 1
        return split(a, i) + [i] + split(i, b)

    opposite = far + 1 + int(np.hypot(*(ring[far + 1 : far + n] - ring[far]).T).argmax())
    kept = [far, *split(far, opposite), opposite, *split(opposite, far + n)]
    return sorted({k % n for k in kept})


def line_through(points):
    """Middle and direction of the best line."""
    middle = points.mean(0)
    return middle, np.linalg.svd(points - middle)[2][0]


def meet(one, two):
    (p, d), (q, e) = one, two
    turn = d[0] * e[1] - d[1] * e[0]
    if abs(turn) < 0.08:
        return None
    r = q - p
    return p + d * (r[0] * e[1] - r[1] * e[0]) / turn


def polygon(points, tolerance=0.5, tip=3.5):
    """Straight edges with sharp corners. An outline cuts its corners off, so find each corner
    from the lines on both sides of it. A short edge that only cuts off a tip is dropped."""
    kept = simplify(points, tolerance)
    n = len(points)
    sides = []
    for i, a in enumerate(kept):
        b = kept[(i + 1) % len(kept)] + (n if i + 1 == len(kept) else 0)
        part = points[np.arange(a, b + 1) % n]
        away = np.minimum(np.hypot(*(part - part[0]).T), np.hypot(*(part - part[-1]).T))
        clear = part[away > 1]
        sides.append((part[0], part[-1], line_through(clear) if len(clear) > 3 else None))
    corners = []
    i = 0
    while i < len(sides):
        start, end, line = sides[i]
        before = sides[i - 1][2]
        after = sides[(i + 1) % len(sides)][2]
        if not line and before and after and np.hypot(*(end - start)) < tip:
            corner = meet(before, after)
            middle = (start + end) / 2
            # A tip lies beyond the short edge, on both of the lines.
            if corner is not None and np.hypot(*(corner - middle)) < 2 * tip:
                ahead = (corner - start) @ (start - sides[i - 1][0]), (corner - end) @ (end - sides[(i + 1) % len(sides)][1])
                if min(ahead) > 0:
                    corners.append(corner)
                    i += 2
                    continue
        corner = meet(before, line) if before and line else None
        near = corner is not None and np.hypot(*(corner - start)) < 3
        corners.append(corner if near else start)
        i += 1
    if i > len(sides):
        # The last tip also replaced the corner at the start.
        corners.pop(0)
    return np.array(corners)


def cubic(points, start, end, tolerance):
    """Fit Bezier curves with given end directions to a run of points."""
    p, q = points[0], points[-1]
    steps = np.hypot(*np.diff(points, axis=0).T)
    length = steps.sum()
    t = np.concatenate([[0], np.cumsum(steps)]) / max(length, 1e-9)
    best = None
    for _ in range(6):
        b = [(1 - t) ** 3, 3 * t * (1 - t) ** 2, 3 * t**2 * (1 - t), t**3]
        one, two = b[1][:, None] * start, b[2][:, None] * end
        rest = points - (b[0] + b[1])[:, None] * p - (b[2] + b[3])[:, None] * q
        system = np.stack([one.ravel(), two.ravel()], 1)
        reach = np.linalg.lstsq(system, rest.ravel(), rcond=None)[0]
        if not (0.05 * length < reach[0] < length and 0.05 * length < reach[1] < length):
            reach = np.array([length / 3, length / 3])
        c, d = p + start * reach[0], q + end * reach[1]
        at = sum(k[:, None] * v for k, v in zip(b, (p, c, d, q), strict=True))
        miss = np.hypot(*(at - points).T)
        if best is None or miss.max() < best[0]:
            best = miss.max(), int(miss.argmax()), c, d
        slope = 3 * ((1 - t) ** 2)[:, None] * (c - p) + 6 * (t * (1 - t))[:, None] * (d - c)
        slope += 3 * (t**2)[:, None] * (q - d)
        t = (t - ((at - points) * slope).sum(1) / np.maximum((slope**2).sum(1), 1e-9)).clip(0, 1)
    worst, i, c, d = best
    if worst <= tolerance or len(points) < 6:
        return [(c, d, q)]
    i = min(max(i, 2), len(points) - 3)
    along = points[min(i + 2, len(points) - 1)] - points[max(i - 2, 0)]
    along = along / np.hypot(*along)
    return cubic(points[: i + 1], start, -along, tolerance) + cubic(points[i:], along, end, tolerance)


def curves(points, tolerance=0.45, long=5.5, sharp=55):
    """Path data for lettering: straight edges where the outline has them, with corners or
    curves in between. Edges that are nearly level or upright become exactly so."""
    n = len(points)
    if n < 8:
        return path(points)
    kept = simplify(points, tolerance)
    reach = 3
    ahead = np.roll(points, -reach, 0) - points
    behind = points - np.roll(points, reach, 0)
    turn = np.degrees(np.arctan2(*ahead.T[::-1]) - np.arctan2(*behind.T[::-1]))
    turn = np.abs((turn + 180) % 360 - 180)
    # Pieces of the outline: (points, line or None).
    pieces = []
    chords = points[np.roll(kept, -1)] - points[kept]
    heading = np.degrees(np.arctan2(*chords.T[::-1]))
    bend = np.abs((heading - np.roll(heading, 1) + 180) % 360 - 180)
    for i, a in enumerate(kept):
        b = kept[(i + 1) % len(kept)] + (n if i + 1 == len(kept) else 0)
        part = points[np.arange(a, b + 1) % n]
        line = None
        length = np.hypot(*chords[i])
        # An edge that turns only a little at both ends is a part of a curve.
        round_ = length < 3 * long and max(bend[i], bend[(i + 1) % len(kept)]) < 50
        if length >= long and not round_:
            away = np.minimum(np.hypot(*(part - part[0]).T), np.hypot(*(part - part[-1]).T))
            middle, along = line_through(part[away > 1])
            if np.abs((part[away > 1] - middle) @ [-along[1], along[0]]).max() < 0.75 * tolerance:
                along = along * np.sign(along @ (part[-1] - part[0]))
                small = np.abs(along) < 0.05
                line = middle, np.where(small, 0, np.sign(along)) if small.any() else along
        corner = max(turn[(a + k) % n] for k in (-1, 0, 1)) > sharp
        if line or not pieces or pieces[-1][1] or corner:
            pieces.append((part, line, corner))
        else:
            pieces[-1] = np.vstack([pieces[-1][0], part[1:]]), None, pieces[-1][2]
    if len(pieces) > 1 and not pieces[0][1] and not pieces[-1][1] and not pieces[0][2]:
        last = pieces.pop()
        pieces[0] = np.vstack([last[0], pieces[0][0][1:]]), None, last[2]

    def size(part):
        return np.hypot(*np.diff(part, axis=0).T).sum()

    # A short piece between two lines is a corner that the outline cut off.
    rest = []
    for i, (part, line, _) in enumerate(pieces):
        before, after = pieces[i - 1][1], pieces[(i + 1) % len(pieces)][1]
        if not line and before and after and size(part) < 3:
            corner = meet(before, after)
            if corner is not None and np.hypot(*(corner - part.mean(0))) < 3:
                continue
        rest.append((part, line))
    pieces = rest
    count = len(pieces)
    starts = []
    for i, (part, line) in enumerate(pieces):
        before = pieces[i - 1][1]
        at = part[0]
        if line and before:
            corner = meet(before, line)
            if corner is not None and np.hypot(*(corner - at)) < 4:
                at = corner
        elif line or before:
            middle, along = line or before
            at = middle + along * ((at - middle) @ along)
        starts.append(at)
    out = f"M{starts[0][0]:.2f} {starts[0][1]:.2f}"
    for i, (part, line) in enumerate(pieces):
        end = starts[(i + 1) % count]
        if line or len(part) < 4:
            out += f"L{end[0]:.2f} {end[1]:.2f}"
            continue
        run = np.vstack([starts[i], part[1:-1], end])
        k = min(3, len(run) - 1)
        first, last = run[k] - run[0], run[-1 - k] - run[-1]
        if count == 1 and turn[kept[0]] < sharp:
            first = run[k] - run[-1 - k]
            last = -first
        first, last = first / np.hypot(*first), last / np.hypot(*last)
        # Curves run smoothly out of the edges beside them.
        before, after = pieces[i - 1][1], pieces[(i + 1) % count][1]
        if before and before[1] @ first > 0.75:
            first = before[1]
        if after and -after[1] @ last > 0.75:
            last = -after[1]
        for c, d, q in cubic(run, first, last, tolerance):
            out += "C" + " ".join(f"{v:.2f}" for v in (*c, *d, *q))
    return out + "Z"


def path(points):
    return "M" + "L".join(f"{x:.2f} {y:.2f}" for x, y in points) + "Z"


def area(points):
    x, y = points.T
    return abs(x @ np.roll(y, 1) - y @ np.roll(x, 1)) / 2
