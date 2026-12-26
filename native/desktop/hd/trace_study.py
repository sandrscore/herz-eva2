"""Propose painting.py layers from small selected regions of a disc still."""

import argparse
from base64 import b64encode
from html import escape
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw
from scipy.ndimage import find_objects, gaussian_filter, gaussian_filter1d, label
from scipy.signal import find_peaks

import painting
import stills
import tracing
from copies import original


def shape(name, points, corners=None):
    kind = "line" if len(points[0]) == 3 else "area"
    if corners is None:
        corners = [True] * len(points)
    tokens = [",".join(f"{v:.2f}" for v in p) + ("!" if sharp else "")
              for p, sharp in zip(points, corners, strict=True)]
    return " ".join([kind, name, *tokens])


def islands(light):
    """Separate dark islands at a common level, then trace each at its own half contrast."""
    paper = np.percentile(light, 90)
    depth = paper - light
    floor = max(8, depth.max() * 0.21)
    result = []
    labels, _ = label(depth > floor)
    for key, (ys, xs) in enumerate(find_objects(labels), 1):
        if xs.stop - xs.start < 8 or ys.stop - ys.start < 3:
            continue
        if xs.start == 0 or ys.start == 0 or xs.stop == light.shape[1] or ys.stop == light.shape[0]:
            continue
        region = labels == key
        level = max(floor, np.percentile(depth[region], 98) / 2)
        field = gaussian_filter(np.where(region, depth, 0), 0.7)
        rings = tracing.contours(field, level)
        if len(rings) != 1:
            continue
        points = tracing.polygon(rings[0], tolerance=1.15, tip=5)
        if len(points) < 3:
            continue
        # Merge a short bevel if both sides lead to a nearby point outside it.
        for j in np.flatnonzero(np.linalg.norm(points - np.roll(points, -1, axis=0), axis=1) < 5):
            if len(points) < 5:
                break
            a, b, c, d = points[(j + np.arange(-1, 3)) % len(points)]
            u, v = b - a, c - d
            if u @ v <= 0:
                continue
            tip = tracing.meet((b, u / np.linalg.norm(u)), (c, v / np.linalg.norm(v)))
            if tip is not None and (tip-b) @ u > 0 and (tip-c) @ v > 0 and np.linalg.norm(tip-(b+c)/2) < 6:
                points[j] = tip
                points = np.delete(points, (j+1) % len(points), axis=0)
                break
        edge = points - np.roll(points, 1, axis=0)
        edge /= np.linalg.norm(edge, axis=1)[:, None]
        ahead = np.roll(edge, -1, axis=0)
        turn = edge[:, 0] * ahead[:, 1] - edge[:, 1] * ahead[:, 0]
        sharp = ((edge * ahead).sum(1) < 0.76) & (turn * turn.sum() > 0)
        result.append(shape(f"patch{len(result)}", points, sharp))
    return result


def trend(x, y, tolerance):
    """Fit a straight edge across interruptions by another object."""
    keep = np.ones(len(x), bool)
    for _ in range(4):
        if keep.sum() < max(4, len(x) * 0.55):
            raise ValueError("No consistent edge across the selection")
        line = np.poly1d(np.polyfit(x[keep], y[keep], 1))
        error = abs(y - line(x))
        keep = error < max(tolerance, 3 * np.median(error))
    return line


def rails(light):
    result = []
    for field, name in [(light.T, "cross"), (light, "@post")]:
        gradient = np.diff(gaussian_filter1d(field, 1, axis=1), axis=1)
        a, b = -4, len(field) + 4
        low, high = [trend(np.arange(len(field)) + 0.5, (sign * gradient).argmax(1) + 1, 1.5)
                     for sign in (-1, 1)]
        if any(not (0 < low(x) < high(x) - 1 < field.shape[1] - 1) for x in (a, b)):
            raise ValueError("Select one dark band per axis")
        points = np.array([[low(a), a], [high(a), a], [high(b), b], [low(b), b]])
        result.append(shape(name, points[:, ::-1] if name == "cross" else points))
    return result


def strokes(light):
    """Link narrow dark minima along columns and measure the thickness normal to the stroke."""
    tracks = []
    for x, column in enumerate(light.T):
        peaks, info = find_peaks(-column, prominence=12, width=(0.6, 6))
        for i in range(len(peaks)):
            center = (info["left_ips"][i] + info["right_ips"][i]) / 2 + 0.5
            options = []
            for track in tracks:
                last, prev, _ = track[-1]
                gap = x + 0.5 - last
                if 0 < gap <= 3 and abs(center - prev) < 2 * gap:
                    options.append((abs(center - prev), track))
            if options:
                chosen = min(options, key=lambda pair: pair[0])[1]
            else:
                chosen = []
                tracks.append(chosen)
            chosen.append((x + 0.5, center, info["widths"][i]))
    result = []
    for track in tracks:
        if len(track) < max(8, light.shape[1] * 0.8):
            continue
        x, y, width = np.array(track).T
        slope = np.gradient(gaussian_filter1d(y, 2), x)
        width = np.clip(width / np.hypot(1, slope) - 0.55, 0.5, 4)
        data = np.stack([x, gaussian_filter1d(y, 1), gaussian_filter1d(width, 2)], 1)
        points = data[np.linspace(0, len(data)-1, len(data)//18+2).astype(int)]
        for end, other, outside in [(0, 1, -3), (-1, -2, light.shape[1]+3)]:
            delta = points[end] - points[other]
            points[end, :2] += delta[:2] * (outside - points[end, 0]) / delta[0]
        result.append(shape("ink", points, [False] * len(points)))
    return result


# Crops are in original texture coordinates. Members in a group share a drawing.
CASES = {
    "lid": (("IM033111",), (82, 175, 221, 227), islands, "skin", painting.GLOW),
    "right-lid": (("IM033111",), (314, 175, 461, 240), islands, "skin", painting.GLOW),
    "nose": (("IM033111",), (224, 205, 306, 306), islands, "skin", painting.GLOW),
    "coat": (("e001_05a", "f048_02a"), (84, 150, 134, 222), strokes, "@cloth", ((0.4, 0.5), (1.6, 0.5))),
    "door": (("f060_01a",), (80, 58, 176, 260), rails, "@wall", ((0.8, 1),)),
}


def rgb(data):
    return Image.fromarray(np.rint(data).clip(0, 255).astype("uint8"))


def study(folder, case, members, box, detect, base, soft):
    out = folder / "trace-study"
    out.mkdir(exist_ok=True)
    keys = {n: k for k, n in stills.catalog(folder).items()}
    discs = []
    x, y, r, b = box
    for name in members:
        source = original(folder, keys[name])
        if not (0 <= x < r <= source.width and 0 <= y < b <= source.height):
            raise ValueError(f"Selection outside {name}")
        discs.append(source.convert("RGB").crop(box))
    w, h = discs[0].size
    rows = detect(np.asarray(discs[0], float).mean(2))
    if not rows:
        raise ValueError(f"No shapes found in {case}")
    _, layers = painting.read("\n".join(rows))
    stiff = 0.18 if detect == rails else 0.05
    # The soft glow in IM033111 is part of the finished artwork.
    draw = soft if detect == islands else ((0.35, 1),)
    layers, _ = painting.solve(layers, np.asarray(discs[0], float), base, rounds=8,
                               soft=soft, stiff=stiff, log=lambda _: None)
    header = [f"set base {base}", "set rounds 0", "set draw " + " ".join(f"{s}:{p}" for s, p in draw),
              "set glow " + " ".join(f"{s}:{p}" for s, p in soft)]
    fitted = [shape(k.paint, k.points, ["!" in p for p in row.split()[2:]])
              for k, row in zip(layers, rows, strict=True)]
    (out / f"{case}.txt").write_text("\n".join(header + fitted) + "\n")
    # Reload the rounded coordinates and rebuild the spline weights, exactly as an editor would.
    _, layers = painting.read((out / f"{case}.txt").read_text())
    for name, source in zip(members, discs, strict=True):
        disc = np.asarray(source, float)
        _, colors = painting.solve(layers, disc, base, rounds=0, soft=soft, log=lambda _: None)
        fitted_disc = painting.render(layers, colors, (w, h), 1, base, soft)
        error = np.abs(fitted_disc - disc)
        art = rgb(painting.render(layers, colors, (w, h), 4, base, draw))
        prefix = f"{case}-{name}"
        art.save(out / f"{prefix}.png")
        panels = [("Disc 4x", source.resize(art.size, Image.Resampling.NEAREST)), ("Trace", art)]
        prior = {"IM033111": folder / "redraws" / f"{name}-{keys[name][:8]}.png",
                 "e001_05a": folder / "pilot" / "pair-new.png"}.get(name)
        if prior and prior.exists():
            with Image.open(prior) as im:
                panels.append(("Earlier drawing", im.crop(tuple(v * 4 for v in box))))
        panels.append(("Fit error x6", rgb(error*6).resize(art.size, Image.Resampling.NEAREST)))
        sheet = Image.new("RGB", ((4*w+4)*len(panels), 4*h+24), "#181821")
        for j, (title, panel) in enumerate(panels):
            left = (4*w+4)*j
            ImageDraw.Draw(sheet).text((left+4, 4), title)
            sheet.paste(panel, (left, 24))
        review = out / f"{prefix}-review.png"
        sheet.save(review)
        summary = f"{prefix}  {len(rows)} layers  mean error {error.mean():.2f}/255"
        print(summary)
        png = b64encode(review.read_bytes()).decode("ascii")
        drawing = escape((out / f"{case}.txt").read_text())
        yield (f'<section><p>{escape(summary)}</p>'
               '<label><input type="checkbox"> Full size'
               f'<span><img alt="{escape(prefix)} comparison" src="data:image/png;base64,{png}"></span></label>'
               f'<details><summary>Drawing instructions</summary><pre>{drawing}</pre></details></section>')


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--folder", type=Path, default=Path("build/native/hd"))
    parser.add_argument("--case", choices=CASES)
    parser.add_argument("--box", type=int, nargs=4, metavar=("LEFT", "TOP", "RIGHT", "BOTTOM"))
    parser.add_argument("--members", nargs="+")
    args = parser.parse_args()
    custom = args.box or args.members
    if custom and not (args.case and args.box and args.members):
        parser.error("Provide --case, --box and --members together for a custom selection")
    page = ["<!doctype html><meta charset=utf-8><title>Trace study</title>",
            "<style>body{background:#181821;color:white;font:16px system-ui;margin:2vw}"
            "section{border-top:1px solid #454558;padding-bottom:1em}label,summary{color:#acf;cursor:pointer}"
            "span{display:block;overflow:auto;margin:1em 0}pre{white-space:pre-wrap}"
            "img{max-width:100%;cursor:zoom-in}input:checked+span img{max-width:none;cursor:zoom-out}</style>",
            "<h1>Trace study</h1><p>Click a comparison to toggle full size. "
            "Error compares the fitted drawing under the original blur with the disc.</p>"]
    for case, spec in CASES.items():
        if args.case in (None, case):
            if custom:
                spec = (args.members, args.box, *spec[2:])
                case = "custom-" + case
            page.extend(study(args.folder, case, *spec))
    filename = "custom" if custom else args.case or "index"
    (args.folder / "trace-study" / f"{filename}.html").write_text("\n".join(page))
