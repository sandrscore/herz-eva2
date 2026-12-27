"""Recover the outlines of flat lettering from how much of each disc pixel it covers.

An antialiased pixel says what share of it the ink covers. A first outline comes from a picture eight
times as large that averages back to the disc's pixels. It is cut into straight sides, corners and long
curves, and those are moved until the area they cover in every pixel is the disc's. Sides, corners and
curves that the pixels do not ask for are then dropped, which removes the wobble of a plain trace.

An outline is a list of points (x, y, kind) with y down and in disc pixels. The kind is "line" or "curve"
for the end of a segment and "off" for the two handles before a curve's end. Holes turn the other way.
"""

import numpy as np
from scipy import sparse
from scipy.ndimage import find_objects, gaussian_filter, label, map_coordinates, uniform_filter
from scipy.sparse.linalg import spsolve
from tracing import area, contours, cubic, line_through, meet, simplify

FINE = 8  # Size of the first picture, per disc pixel.
STEP = 0.12  # Length of the pieces that a curve is cut into, in disc pixels.
EVEN = 0.125  # Spacing of the points along a traced outline.
# What one more side or curve has to improve, as a sum of squared pixel differences.
PRICE = 0.09
# Tried in turn until every pixel is close: smoothing, tolerances of the two passes, corner angle, price.
PASSES = (
    (100, 2.4, (0.3, 0.22), 42, PRICE),
    (160, 1.7, (0.2, 0.16), 42, 0.035),
    (160, 1.2, (0.13, 0.11), 38, 0.035),
)
CLOSE = 0.4
# For letters without grey edges, whose steps are not to be copied.
STEPPED = (100, 6, (0.6, 0.5), 50, 0.25)
# For large plain shapes with soft and noisy edges.
PLAIN = (100, 5, (0.9, 0.7), 50, 2)


def enlarged(cover, rounds, soft):
    """A smooth picture, FINE times as large, whose part above a half averages back to cover."""
    h, w = cover.shape
    grid = np.meshgrid(
        (np.arange(h * FINE) + 0.5) / FINE - 0.5, (np.arange(w * FINE) + 0.5) / FINE - 0.5, indexing="ij"
    )

    def up(picture):
        return map_coordinates(picture, grid, order=1, mode="nearest")

    u = gaussian_filter(up(cover), 2)
    for _ in range(rounds):
        ink = np.clip((u - 0.5) * 6 + 0.5, 0, 1).reshape(h, FINE, w, FINE).mean((1, 3))
        u = np.clip(gaussian_filter(u + 0.7 * up(cover - ink), soft), -0.5, 1.5)
    return u


def evened(points):
    ring = np.vstack([points, points[:1]])
    along = np.concatenate([[0], np.cumsum(np.hypot(*np.diff(ring, axis=0).T))])
    n = max(8, int(along[-1] / EVEN))
    at = np.arange(n) * along[-1] / n
    return np.stack([np.interp(at, along, ring[:, i]) for i in (0, 1)], 1)


def shaped(points, tolerance, angle, reach):
    """Straight sides and curves between the corners of a traced outline."""
    points = evened(points)
    n = len(points)
    k = min(max(2, round(reach / EVEN)), n // 4)
    ahead, behind = np.roll(points, -k, 0) - points, points - np.roll(points, k, 0)
    cross = behind[:, 0] * ahead[:, 1] - behind[:, 1] * ahead[:, 0]
    turn = np.abs(np.degrees(np.arctan2(cross, (behind * ahead).sum(1))))
    sharpest = np.max([np.roll(turn, i) for i in range(-k, k + 1)], 0)
    corners = []
    for i in np.nonzero((turn > angle) & (turn >= sharpest - 1e-9))[0].tolist():
        if not corners or i - corners[-1] > 2:
            corners.append(i)
    if len(corners) > 1 and corners[0] + n - corners[-1] <= 2:
        corners.pop()
    loop = not corners
    corners = corners or [int(turn.argmax())]
    runs = []
    for a, b in zip(corners, [*corners[1:], corners[0] + n], strict=True):
        run = points[np.arange(a, b + 1) % n]
        cut = min(4, len(run) // 4)
        core = run[cut : len(run) - cut]
        middle, along = line_through(core)
        straight = not loop and np.abs((core - middle) @ [-along[1], along[0]]).max() < tolerance
        runs.append((run, (middle, along) if straight else None))

    def side(run, line, end):
        """The line that a run leaves its corner on, without the part that the trace rounded off."""
        part = run[-10:-3] if end else run[3:10]
        return line or (line_through(part) if len(part) > 3 else None)

    starts = []
    for i, (run, line) in enumerate(runs):
        start = run[0]
        before, after = side(*runs[i - 1], True), side(run, line, False)
        if len(runs) > 1 and before and after:
            corner = meet(before, after)
            if corner is not None and np.hypot(*(corner - start)) < 0.9:
                start = corner
        starts.append(start)
    result = []
    for i, (run, line) in enumerate(runs):
        start, end = starts[i], starts[(i + 1) % len(runs)]
        cut = 3 if len(run) > 12 else 1
        run = np.vstack([start, run[cut:-cut], end])
        if line or len(run) < 6:
            result.append((*end, "line"))
            continue
        k = min(8, len(run) - 1)
        first, last = run[k] - run[0], run[-1 - k] - run[-1]
        if loop:
            first = run[k] - run[-1 - k]
            last = -first
        first, last = first / np.hypot(*first), last / np.hypot(*last)
        for a, b, c in cubic(run, first, last, tolerance * 1.1):
            result += [(*a, "off"), (*b, "off"), (*c, "curve")]
    return result


def sliver(points):
    """A thin gap as a plain polygon, which cannot collapse into a line."""
    tolerance = 0.12
    while tolerance > 0.01:
        kept = simplify(points, tolerance)
        if len(kept) > 2:
            return [(*points[i], "line") for i in kept]
        tolerance /= 2
    return None


def spots(shape):
    return np.array([p[:2] for outline in shape for p in outline], float)


def weights(outline):
    """How the points of an outline make the small steps along it: every step's end."""
    n = len(outline)
    ends = [i for i in range(n) if outline[i][2] != "off"]
    points = np.array([p[:2] for p in outline], float)
    rows = []
    for a, b in zip([ends[-1], *ends[:-1]], ends, strict=True):
        line = outline[b][2] == "line"
        use = [a, b] if line else [a, (b - 2) % n, (b - 1) % n, b]
        count = int(np.ceil(np.hypot(*np.diff(points[use], axis=0).T).sum() / STEP))
        t = (np.arange(max(1 if line else 2, count)) + 1) / max(1 if line else 2, count)
        shares = (1 - t, t) if line else ((1 - t) ** 3, 3 * t * (1 - t) ** 2, 3 * t * t * (1 - t), t**3)
        part = np.zeros((len(t), n))
        for i, share in zip(use, shares, strict=True):
            part[:, i] += share
        rows.append(part)
    return np.concatenate(rows)


def steps(shape):
    """Matrices that make the start and end of every small step from the points of a shape."""
    ends = [weights(outline) for outline in shape]
    return tuple(sparse.block_diag([sparse.csr_matrix(np.roll(e, k, 0)) for e in ends], "csr") for k in (1, 0))


def split(a, b, axis):
    """Cut the steps from a to b where they cross into another row or column of pixels."""
    one, two = np.floor(a[:, axis]), np.floor(b[:, axis])
    over = one != two
    if not over.any():
        return a, b
    way = b[over, axis] - a[over, axis]
    t = np.clip((np.maximum(one, two)[over] - a[over, axis]) / way, 0, 1)[:, None]
    middle = a[over] + (b[over] - a[over]) * t
    return np.concatenate([a[~over], a[over], middle]), np.concatenate([b[~over], middle, b[over]])


def covered(a, b, size):
    """The area that closed outlines, given as small steps, cover in each pixel."""
    h, w = size
    a, b = split(*split(a, b, 1), 0)
    middle, rise = (a + b) / 2, b[:, 1] - a[:, 1]
    y = np.clip(np.floor(middle[:, 1]).astype(int), 0, h - 1)
    x = np.clip(np.floor(middle[:, 0]).astype(int), 0, w - 1)
    left = np.clip(middle[:, 0] - x, 0, 1)
    total = np.zeros((h, w + 1))
    np.add.at(total, (y, x), rise * (1 - left))
    np.add.at(total, (y, x + 1), rise * left)
    return np.cumsum(total, 1)[:, :w]


def coverage(shape, size):
    """The share of each pixel that a shape covers. Holes take away."""
    if not shape:
        return np.zeros(size)
    points = spots(shape)
    a, b = steps(shape)
    return np.abs(covered(a @ points, b @ points, size))


def rules(shape):
    """Rows of (numbers, weights) that should add up to 0: level and upright sides, smooth joints."""
    first = 0
    for outline in shape:
        n = len(outline)
        for i in range(n):
            before, after = (i - 1) % n, (i + 1) % n
            p, q, r = (np.array(outline[k][:2]) for k in (before, i, after))
            one, two = q - p, r - q
            long, wide = np.hypot(*one), np.hypot(*two)
            if outline[after][2] == "line" and wide >= 1.2:
                lean = np.sin(np.radians(2.2)) * wide + 0.12
                axis = 1 if abs(two[1]) < lean else 0 if abs(two[0]) < lean else None
                if axis is not None:
                    yield [2 * (first + i) + axis, 2 * (first + after) + axis], [4, -4]
            joint = outline[i][2] != "off" and "off" in (outline[before][2], outline[after][2])
            if joint and min(long, wide) > 1e-6 and one @ two > 0.97 * long * wide:
                near = 1.5 * min(long, wide)
                for axis in (0, 1):
                    numbers = [2 * (first + k) + axis for k in (before, i, after)]
                    yield numbers, [-near / long, near / long + near / wide, -near / wide]
        first += n


def fit(shape, cover, rounds, stiff):
    """Move the points of a shape until it covers what the disc's pixels show."""
    h, w = cover.shape
    start = best = spots(shape).ravel()
    count = len(start)
    a, b = steps(shape)
    middle = (a + b) / 2
    rows = list(rules(shape))
    rule = sparse.csr_matrix(
        (
            np.concatenate([r[1] for r in rows]) if rows else [],
            (
                np.repeat(np.arange(len(rows)), [len(r[0]) for r in rows]) if rows else [],
                np.concatenate([r[0] for r in rows]) if rows else [],
            ),
        ),
        shape=(len(rows), count),
    )
    sign = np.sign(covered(a @ best.reshape(-1, 2), b @ best.reshape(-1, 2), (h, w)).sum()) or 1

    def miss(x):
        points = x.reshape(-1, 2)
        left = cover - sign * covered(a @ points, b @ points, (h, w))
        return left, (left**2).sum() + ((rule @ x) ** 2).sum() + stiff**2 * ((x - start) ** 2).sum()

    left, cost = miss(best)
    damping, slope = 0.01, None
    for _ in range(rounds):
        if slope is None:
            points = best.reshape(-1, 2)
            way, at = (b - a) @ points, np.floor(middle @ points).astype(int)
            inside = np.nonzero(((at >= 0) & (at < (w, h))).all(1))[0]
            pixel = at[inside, 1] * w + at[inside, 0]
            size = (h * w, len(way))
            # Moving a step sideways changes the area of the pixel it is in.
            x = (sparse.csr_matrix((-sign * way[inside, 1], (pixel, inside)), size) @ middle).tocoo()
            y = (sparse.csr_matrix((sign * way[inside, 0], (pixel, inside)), size) @ middle).tocoo()
            slope = sparse.csr_matrix(
                (
                    np.concatenate([x.data, y.data]),
                    (np.concatenate([x.row, y.row]), np.concatenate([2 * x.col, 2 * y.col + 1])),
                ),
                shape=(h * w, count),
            )
            square = slope.T @ slope + rule.T @ rule
            pull = slope.T @ left.ravel() - rule.T @ (rule @ best) - stiff**2 * (best - start)
        step = spsolve((square + sparse.identity(count) * (stiff**2 + damping)).tocsc(), pull)
        moved = best + np.clip(step, -0.4, 0.4)
        found, price = miss(moved)
        if price < cost - 1e-7:
            best, left, cost, slope = moved, found, price, None
            damping = max(damping / 3, 1e-3)
        else:
            damping *= 6
            if damping > 50:
                break
    points = iter(best.reshape(-1, 2).tolist())
    result = [[(*next(points), p[2]) for p in outline] for outline in shape]
    return result, float((left**2).sum())


def segments(outline):
    result, handles = [], []
    for p in outline:
        handles.append(p)
        if p[2] != "off":
            result.append(handles)
            handles = []
    return result


def spikes(outline):
    """How many straight sides turn back on themselves, as a hairline that no letter has."""
    count = len(outline)
    found = 0
    for i, spot in enumerate(outline):
        before, after = outline[i - 1], outline[(i + 1) % count]
        if spot[2] == after[2] == "line":
            one, two = (np.subtract(q[:2], p[:2]) for p, q in ((before, spot), (spot, after)))
            found += one @ two < -0.99 * np.hypot(*one) * np.hypot(*two)
    return int(found)


def without(outline, i, how):
    """The outline with segment i dropped, joined to the next one or made straight, or None."""
    parts = segments(outline)
    n = len(parts)
    if n < 3:
        return None
    j = (i + 1) % n
    here, after = parts[i], parts[j]
    a, b, c = (np.array(p[-1][:2]) for p in (parts[i - 1], here, after))
    if how == "drop":
        if np.hypot(*(b - a)) > 1.6:
            return None
        spot = (a + b) / 2
        if len(parts[i - 1]) == len(after) == 1:
            p = np.array(parts[i - 2][-1][:2])
            one, two = a - p, c - b
            if min(np.hypot(*one), np.hypot(*two)) > 0.5:
                corner = meet((p, one / np.hypot(*one)), (c, two / np.hypot(*two)))
                if corner is not None and np.hypot(*(corner - spot)) < 1.5:
                    spot = corner
        parts[i - 1] = [*parts[i - 1][:-1], (*spot, parts[i - 1][-1][2])]
        del parts[i]
    elif how == "join":
        if len(here) == len(after) == 1:
            way = c - a
            length = np.hypot(*way)
            if length < 1e-6 or abs((b - a) @ [-way[1], way[0]]) / length > 0.6:
                return None
            parts[j] = after[-1:]
        else:
            out = np.array(here[0][:2]) if len(here) > 1 else a + (b - a) / 3
            back = np.array(after[1][:2]) if len(after) > 1 else c - (c - b) / 3
            one = b - (np.array(here[1][:2]) if len(here) > 1 else a)
            two = (np.array(after[0][:2]) if len(after) > 1 else c) - b
            if one @ two < 0.6 * np.hypot(*one) * np.hypot(*two):
                return None
            first, second = np.hypot(*(b - a)), np.hypot(*(c - b))
            length = first + second
            out = a + (out - a) * 0.9 * length / max(first, 0.3)
            back = c + (back - c) * 0.9 * length / max(second, 0.3)
            if max(np.hypot(*(out - a)), np.hypot(*(back - c))) > length:
                return None
            parts[j] = [(*out, "off"), (*back, "off"), (*c, "curve")]
        del parts[i]
    else:
        way = b - a
        length = np.hypot(*way)
        if len(here) == 1 or length < 1e-6:
            return None
        if max(abs((np.array(p[:2]) - a) @ [-way[1], way[0]]) / length for p in here[:2]) > 0.8:
            return None
        parts[i] = [(*b, "line")]
    return [p for part in parts for p in part]


def shifted(outline, x, y):
    return [(p[0] + x, p[1] + y, p[2]) for p in outline]


def tidied(shape, cover, price):
    """Drop every side, corner and curve that the disc's pixels do not ask for."""
    whole = steps(shape)
    points = spots(shape)
    sign = np.sign(covered(*(m @ points for m in whole), cover.shape).sum()) or 1

    def signed(part):
        p = spots(part)
        return covered(*(m @ p for m in steps(part)), cover.shape) if part else np.zeros(cover.shape)

    shape = list(shape)
    for _ in range(3):
        changed = False
        for number, outline in enumerate(shape):
            p = spots([outline])
            left, top = np.maximum(np.floor(p.min(0)).astype(int) - 2, 0).tolist()
            right, bottom = (np.ceil(p.max(0)).astype(int) + 2).tolist()
            window = slice(top, bottom), slice(left, right)
            own = np.sign(signed([outline]).sum()) or 1
            # What this outline alone has to cover, counted as positive.
            rest = signed(shape[:number] + shape[number + 1 :])
            want = ((cover - sign * rest) * own * sign)[window]
            now = shifted(outline, -left, -top)
            cost = float(((want - coverage([now], want.shape)) ** 2).sum())
            i = 0
            while i < len(segments(now)):
                for how in ("drop", "join", "straighten"):
                    simpler = without(now, i, how)
                    if not simpler or len(segments(simpler)) < 2:
                        continue
                    (found,), left_over = fit([simpler], want, 8, 0.02)
                    if left_over < cost + price * (1.6 if how == "drop" else 1) and spikes(found) <= spikes(now):
                        now, cost, changed = found, left_over, True
                        break
                else:
                    i += 1
            shape[number] = shifted(now, left, top)
        if not changed:
            break
    return shape


def direction(points, weight=None):
    """The way along which some points spread the furthest."""
    return np.linalg.eigh(np.cov(points.T, aweights=weight, ddof=0))[1][:, 1]


def bar(points, weight, size, turn, room=0):
    """A straight thin rectangle along some points, and room more at the ends, with a given area."""
    middle, way = np.average(points, 0, weight), direction(points, weight)
    along = (points - middle) @ way
    first, last = along.min() - room, along.max() + room
    across = np.array([-way[1], way[0]]) * size / max(last - first, 0.5) / 2
    a, b = middle + way * first, middle + way * last
    corners = [a - across, b - across, b + across, a + across]
    (x0, y0), (x1, y1), (x2, y2) = corners[:3]
    if ((x1 - x0) * (y2 - y1) - (y1 - y0) * (x2 - x1)) * turn < 0:
        corners.reverse()
    return [(*p, "line") for p in corners]


def turning(outline):
    """The area inside an outline, negative if it turns the other way."""
    x, y = dense(outline).T
    return float(x @ np.roll(y, -1) - y @ np.roll(x, -1)) / 2


def flanked(gap, cover):
    """Whether a thin gap has solid ink on both sides. If not, it is only the grey edge of a letter."""
    points = dense(gap)
    way = direction(points)
    across = np.array([-way[1], way[0]])
    along = (points - points.mean(0)) @ way
    line = points.mean(0) + np.linspace(along.min(), along.max(), 24)[2:-2, None] * way
    half = area(points) / max(np.ptp(along), 0.5) / 2

    def solid(side):
        spots = [line + side * (half + away) * across for away in (0.75, 1.25, 1.75)]
        return max(map_coordinates(cover, (p - 0.5).T[::-1], order=1).mean() for p in spots)

    return min(solid(-1), solid(1)) > 0.75


def missed(off, cover):
    """Runs of pixels that are all off to the same side: places, amounts and area of each."""
    marks, _ = label((uniform_filter(off, 3) > 0.05) & (off > 0.05), np.ones((3, 3)))
    for i, box in enumerate(find_objects(marks), 1):
        y, x = np.nonzero(marks[box] == i)
        amount = off[box][y, x]
        if amount.sum() < 0.6 or len(amount) < 3:
            continue
        line = bar(np.stack([x + box[1].start, y + box[0].start], 1) + 0.5, amount, amount.sum(), 1, 0.5)
        if flanked(line, cover):
            yield line


def hairlines(shape, cover, price):
    """The strokes thinner than a pixel that the first picture lost, such as a bar inside 覚."""
    now = coverage(shape, cover.shape)
    found = []
    for line in missed(np.where(now < 0.03, cover - now, 0), 1 - cover):
        (line,), left = fit([line], np.clip(cover - now, 0, 1), 25, 0.02)
        if left < ((np.clip(cover - now, 0, 1)) ** 2).sum() - 2 * price:
            found.append(line)
            now = now + coverage([line], cover.shape)
    return found


def thin(outline):
    points = dense(outline)
    length = np.hypot(*(points[:, None] - points[None]).reshape(-1, 2).T).max()
    return area(points) < 1.3 * length


def joined(line, cover):
    """A thin bar that reaches into the solid ink past its ends, so that no seam shows."""
    points = spots([line])
    way = direction(dense(line))
    side = np.sign((points - points.mean(0)) @ way)
    for end in (-1, 1):
        past = points[side == end].mean(0) + end * way
        if map_coordinates(cover, (past - 0.5)[::-1, None], order=1)[0] > 0.75:
            points[side == end] += end * 0.5 * way
    return [(*p, "line") for p in points]


def opened(shape, cover, price):
    """Open the gaps that are thinner than a pixel. On the disc such a gap is only a grey line, often
    shared by two rows of pixels, and the first picture loses it or breaks it up."""
    now = coverage(shape, cover.shape)
    shape, cost = list(shape), ((now - cover) ** 2).sum()
    way = -np.sign(sum(turning(o) for o in shape))
    for line in missed(np.where(now > 0.97, now - cover, 0), cover):
        found, left = fit([*shape, line if turning(line) * way > 0 else line[::-1]], cover, 25, 0.02)
        if left < cost - 2 * price:
            shape, cost = found, left

    def gap(outline):
        return turning(outline) * way > 0 and thin(outline)

    # Gaps that came out bent or in pieces: one straight gap if that is as good.
    i = 0
    while i < len(shape):
        tries = [[i]] if gap(shape[i]) else []
        tries += [[i, j] for j in range(len(shape)) if j != i and tries and gap(shape[j])]
        for which in reversed(tries):
            points = np.vstack([dense(shape[k]) for k in which])
            size = sum(area(dense(shape[k])) for k in which)
            straight = bar(points, np.ones(len(points)), size, way)
            if len(which) == 2:
                # Only two parts of the same line, close to each other.
                line = direction(points)
                one, two = (np.sort(dense(shape[k]) @ line)[[0, -1]] for k in which)
                if np.ptp(points @ [-line[1], line[0]]) > 1.6 or max(one[0], two[0]) - min(one[1], two[1]) > 6:
                    continue
            saved = sum(len(segments(shape[k])) + len(shape[k]) for k in which) / 2 - 4
            rest = [o for k, o in enumerate(shape) if k not in which]
            found, left = fit([*rest, straight], cover, 20, 0.02)
            if left < cost + price * saved and (saved > 0 or left < cost - price):
                shape, cost, i = found, left, -1
                break
        i += 1
    return shape


def dense(outline):
    return weights(outline) @ spots([outline])


def attempt(cover, rounds, soft, tolerances, angle, price):
    shape = []
    for points in contours(enlarged(cover, rounds, soft)):
        points = points / FINE
        if area(points) < 0.12:
            continue
        outline = shaped(points, tolerances[0], angle, 1.1)
        if len(outline) < 3 or abs(area(dense(outline)) - area(points)) > 0.25 * area(points):
            outline = sliver(points) or outline
        if len(outline) > 2:
            shape.append(outline)
    if not shape:
        return shape
    shape, cost = fit(shape, cover, 25, 0.06)
    again = []
    for outline in shape:
        points = dense(outline)
        better = shaped(points, tolerances[1], angle - 4, 0.9) if area(points) > 0.3 else outline
        if len(better) < 3 or abs(area(dense(better)) - area(points)) > 0.2 * area(points):
            better = outline
        again.append(better)
    again, left = fit(again, cover, 30, 0.03)
    if np.sqrt(left / cover.size) < 1.25 * np.sqrt(cost / cover.size) + 0.001:
        shape = again
    shape = opened(tidied(shape, cover, price), cover, price)
    lines = hairlines(shape, cover, price)
    shape, _ = fit(shape, cover - coverage(lines, cover.shape), 25, 0.02)
    shape = [outline for outline in shape if abs(turning(outline)) > 0.1]  # Some have collapsed.
    ink = np.sign(sum(turning(o) for o in shape))
    shape += [o if turning(o) * ink > 0 else o[::-1] for o in lines]
    for i, outline in enumerate(shape):
        straight = len(outline) == 4 and all(p[2] == "line" for p in outline)
        if len(shape) > 1 and straight and turning(outline) * ink > 0 and thin(outline):
            shape[i] = joined(outline, cover)
    return shape


def trace(cover, plain=False):
    """The outlines of one letter, and the largest difference left in any pixel."""
    best = None
    grey = ((cover > 0.05) & (cover < 0.95)).sum()
    for options in [PLAIN] if plain else PASSES if grey > 0.02 * cover.sum() else [STEPPED]:
        shape = attempt(cover, *options)
        off = np.minimum(coverage(shape, cover.shape), 1) - cover
        # A lost line is a small difference in every pixel, but all of them to the same side.
        side = np.abs(uniform_filter(off, 3))
        off = np.abs(off)
        score = float((np.clip(off - 0.25, 0, None) ** 2).sum() + 9 * (np.clip(side - 0.08, 0, None) ** 2).sum())
        if best is None or score < best[0] - 0.05:
            best = score, shape, float(off.max())
        if off.max() < CLOSE and side.max() < 0.12:
            break
    return best[1:]


def pieces(cover):
    """Every connected bit of ink on its own with a clear margin, and where its corner lies."""
    marks, _ = label(cover > 0, np.ones((3, 3)))
    result = []
    for i, box in enumerate(find_objects(marks), 1):
        ink = np.where(marks[box] == i, cover[box], 0)
        if ink.sum() >= 0.25:
            result.append((np.pad(ink, 3), (box[1].start - 3, box[0].start - 3)))
    return result


def path(shape, x=0, y=0):
    """SVG path data for a shape moved by x and y."""
    result = ""
    for outline in shape:
        outline = shifted(outline, x, y)
        result += "M{:.3f} {:.3f}".format(*outline[-1][:2])
        for part in segments(outline):
            result += "C" if len(part) > 1 else "L"
            result += " ".join(f"{v:.3f}" for p in part for v in p[:2])
        result += "Z"
    return result
