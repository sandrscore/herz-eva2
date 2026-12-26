"""Story stills drawn again at 4x: signs, screens, faces and scenes.

Each picture is built from typefaces, strokes and corners chosen by a person looking at the disc's
picture. fitting.py finds their exact places from its pixels, and glow() the strength of the light
around them. Faces and scenes are drawings in the folder drawings, see painting.py.
"""

import os

os.environ.setdefault("OPENBLAS_NUM_THREADS", "1")  # fit runs a process per core instead.

import argparse
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

import alert_art
import grid
import numpy as np
import painting
import stills
from copies import original
from fitting import bounds, close_up, coverage, depths, drawn, glyph, letter, moved
from pack import load_catalog
from PIL import Image
from scipy.ndimage import gaussian_filter

SCALE = 4
PLACE = Path(__file__).parent / "drawings"


def fit(jobs):
    """Fit many shapes at once. A job is a shape, the target and the options of close_up."""
    with ProcessPoolExecutor(6) as pool:
        waiting = [pool.submit(close_up, shape, target, **options) for shape, target, options in jobs]
        return [w.result()[0] for w in waiting]


def spread(text, make, boxes, base, height):
    """The letters of a line with their left and right edges at boxes, as a start for the solver."""
    line = []
    for char, (left, right) in zip(text, boxes, strict=True):
        shape = make(char)
        x0, _, x1, _ = bounds(shape)
        k = (right - left) / (x1 - x0)
        line.append(moved(shape, k, height, left - x0 * k, base))
    return line


def frame(left, top, right, bottom, width):
    a, b, c, d = left + width, top + width, right - width, bottom - width
    return drawn(
        f"M{left} {top} L{right} {top} L{right} {bottom} L{left} {bottom} Z M{a} {b} L{a} {d} L{c} {d} L{c} {b} Z"
    )


def fill(canvas, shape, color):
    size = canvas.shape[1] // SCALE, canvas.shape[0] // SCALE
    share = coverage(shape, size, SCALE)[..., None]
    canvas += (np.asarray(color, float) - canvas) * share


def shrink(a):
    h, w = a.shape[0] // SCALE, a.shape[1] // SCALE
    return a.reshape(h, SCALE, w, SCALE).mean((1, 3))


# --- F013: DANGER. The four pictures blink its parts on and off.

KIKEN = (
    """M212.2 30.2 C210 37.5 204.5 44 197.6 48.3 L200 52.6 C208 48 214.5 40 217.6 31.4 Z
M212 34.3 L231 34.3 L232.4 33.2 L236 36.6 L228 45.5 L222.8 45.5 L227.8 38.8 L212 38.8 Z
M206 44.3 L245.7 44.3 L245.7 48.7 L206 48.7 Z
M205.6 46 L205.6 58 C205.6 66 203.5 71.5 197.8 76.6 L201.6 80.6 C207.5 75.5 210.4 69 210.4 59 L210.4 46 Z
M215.4 52.6 L237.6 52.6 L237.6 66 C237.6 68.2 236.5 69.3 234.5 69.3 L228.4 69.3 L228.4 65.4 L233.1 65.4 """
    """L233.1 57.3 L220.4 57.3 L220.4 75.6 L238.5 75.6 C240.5 75.6 241.7 73 242.1 69.2 L247.8 70.2 """
    """C247.2 76.5 246 80.1 242 80.1 L220 80.1 C217 80.1 215.4 78.5 215.4 75.5 Z""",
    """M257.4 32.3 L262.5 32.3 L262.5 81.6 L257.4 81.6 Z
M260 32.3 L268.5 32.3 L269.3 31.4 L273 34.8 C271.5 40 270 45 268.6 50.2 C271.5 54.5 273.1 59 273.1 65 """
    """C273.1 70 271.5 72.7 268 72.7 L264 72.7 L264 67.7 L266.5 67.7 C268 67.7 268.4 66.5 268.4 63.5 """
    """C268.4 58.5 266.8 54.5 264 50.5 C264.8 46 266 41.5 267.3 36.7 L260 36.7 Z
M284.3 30.4 L290.3 30.4 C293 35.5 299 39.5 306.2 42.3 L304.2 47.2 C297 44.5 291 40.5 287.5 35.7 """
    """C284 41 279 45.5 272.9 48.7 L270.8 44 C277.5 41 282 36.5 284.3 30.4 Z
M279.3 44.6 L297.7 44.6 L297.7 49.3 L279.3 49.3 Z
M275.4 52.6 L301.6 52.6 L301.6 65.5 L275.4 65.5 Z M279.3 56.4 L279.3 61.6 L297.4 61.6 L297.4 56.4 Z
M286.5 48 L290.4 48 L290.4 66 L286.5 66 Z
M286 64 L291.6 64 C293 69.5 298.5 73.5 306.2 75.6 L304.4 80.7 C297 78.5 291.5 75 288.7 70.6 """
    """C284.5 76.5 278 80.5 270.2 81.4 L269.2 76.2 C277.5 75.5 284.5 71.5 286 64 Z""",
)
ALERT = """
M27 8.3 L32.6 8.3 L39 33.4 L33.3 33.4 L32.3 29 L27.4 29 L26.4 33.4 L21 33.4 Z M29.9 17.5 L28.3 24.6 L31.5 24.6 Z
M40 8.3 L45.3 8.3 L45.3 29 L55.2 29 L55.2 33.4 L40 33.4 Z
M59 8.3 L73.6 8.3 L73.6 12.5 L64.2 12.5 L64.2 18.4 L72.6 18.4 L72.6 22.7 L64.2 22.7 L64.2 29.3 L73.6 29.3 L73.6 33.4 """
ALERT += """L59 33.4 Z
M77 8.3 L84.5 8.3 C90 8.3 91.7 11.5 91.7 15.5 C91.7 19 90.5 21.5 88 23 L92.8 33.4 L87 33.4 L83 24.5 L82.5 24.5 """
ALERT += """L82.5 33.4 L77 33.4 Z M82.4 12.6 L82.4 19.6 L83.8 19.6 C85.5 19.6 86.4 18.5 86.4 16 C86.4 14 86 12.6 84 12.6 Z
M95.4 8.3 L111.6 8.3 L111.6 12.5 L106.2 12.5 L106.2 33.4 L100.8 33.4 L100.8 12.5 L95.4 12.5 Z
"""
DANGER = [(24.5, 98), (97.5, 180), (182, 254), (258, 340), (347.5, 414), (417, 488.5)]
# From the first ALERT and the upper 危険 to the others.
SECOND = 385, 342
LOWER = 273


def danger(disc):
    """disc maps the member names to the disc's pictures. Returns the same for the new ones."""
    full = disc["f013_11a"]
    red, black, orange, white = full[60, 60], full[125, 5], full[190, 30], full[4, 14]
    ink = (red[0] - full[..., 0]) / (red[0] - full[60:80, 200:240, 0].min())
    light = (full[..., 1] - red[1]) / (white[1] - red[1])
    word = (full[..., 0] - black[0]) / (orange[0] - black[0])
    tight = {"room": 3}
    kanji = [moved(drawn(k), y=y) for y in (0, LOWER - 0.4) for k in KIKEN]
    tags = [moved([part], x=x, y=y) for x, y in ((0, 0), SECOND) for part in drawn(ALERT)]
    capitals = spread("DANGER", lambda c: glyph(c, "Bold"), DANGER, 243, 108)
    done = fit([(k, ink, tight) for k in kanji] + [(t, light, tight) for t in tags] + [(c, word, {}) for c in capitals])
    kanji, tags, capitals = done[:4], done[4:14], done[14:]

    parts = {
        "ALERT": [(frame(13 + x, 3 + y, 119 + x, 39 + y, 3), white) for x, y in ((0, 0), SECOND)]
        + [(t, white) for t in tags],
        "DANGER": [(c, orange) for c in capitals],
    }
    pictures = {}
    for name, shown in zip("abcd", (("ALERT", "DANGER"), ("DANGER",), ("ALERT",), ()), strict=True):
        canvas = np.empty((full.shape[0] * SCALE, full.shape[1] * SCALE, 3))
        canvas[:] = red
        canvas[118 * SCALE : 263 * SCALE] = black
        for y in (0, LOWER):
            fill(canvas, frame(185, 20 + y, 321, 93 + y, 4), black)
        for k in kanji:
            fill(canvas, k, full[60, 208])
        for kind in shown:
            for shape, color in parts[kind]:
                fill(canvas, shape, color)
        pictures[f"f013_11{name}"] = canvas
    return pictures


# --- BS094: the password screen.

KIBOU = (
    """M197.5 155.5 C205 158 212 160.5 219 164 C226 167.5 233 170.5 240 173.5
M238.5 155.5 C226 161.5 210 169 192 172.5
M184.5 183.5 L249 183.5
M207 175 C206 190 198 198 184.5 207.5
M199 225.5 L199 197.5 L238 197.5 C242 197.5 243.5 199 243.5 203 L243.5 216 C243.5 222 241 223 237 223 C235 223 233 222.7 231 222
M220 184 L220 230.5""",
    """M281 153.5 L281 163
M266 163 L295.5 163
M273 163 L273 181 C273 185 274.5 185.8 278 185.8 L293 185.8
M300 193 C302.5 187 303.5 182 303.5 174 L303.5 161 C303.5 158 304.5 157 307.5 157 L323.5 157 C326.5 157 327.5 158 327.5 161 """
    """L327.5 186 C327.5 191.5 325.5 192.5 322 192.5 C320 192.5 318 192.3 316 192
M303.5 169 L325.5 169
M303.5 180.5 L325.5 180.5
M268.5 202.5 L328 202.5
M272 215 L326 215
M265.5 227.5 L331 227.5
M299 202.5 L299 226""",
)
PASSWORD = [(65.5, 103), (98.5, 142.5), (146.5, 186.5), (192.5, 232.5), (236.5, 299), (301.5, 350.5), (358.5, 400), (407.5, 449.5)]
HOPE = [(169, 210), (220, 269.5), (280, 314), (324, 358)]


def glow(disc, inside):
    """A lit shape on a dark ground. inside is the shape's depth at 4x.

    The strength of the light at several widths, and of a brighter rim within the strokes, is solved
    from the disc for each color. The disc's own soft edge, about a pixel wide, is drawn sharper.
    The light is orange, so red is full wherever there is much green.
    """
    mask = np.clip(inside * SCALE + 0.5, 0, 1)
    rim = mask * np.exp(-(((inside - 1.6) / 1.1) ** 2))
    layers = [gaussian_filter(m, w * SCALE) for m, w in ((mask, 0.9), (rim, 0.7), (mask, 2), (mask, 4), (mask, 8))]
    final = [gaussian_filter(mask, 0.6 * SCALE), gaussian_filter(rim, 0.9 * SCALE), *layers[2:]]
    small = np.stack([shrink(a) for a in layers] + [np.ones(disc.shape[:2])], -1).reshape(-1, len(layers) + 1)
    picture = np.empty((*mask.shape, 3))
    for i in range(3):
        want = disc[..., i].ravel()
        # Where the disc's color is full, the light may be any amount stronger.
        use = np.ones(len(want), bool)
        for _ in range(8):
            share = np.linalg.lstsq(small[use], want[use], rcond=None)[0]
            use = (want < 254) | (small @ share < 255)
        picture[..., i] = sum(a * s for a, s in zip(final, share, strict=False)) + share[-1]
    picture[..., 0] = np.maximum(picture[..., 0], 2.2 * picture[..., 1])
    return picture.clip(0, 255)


def password(disc):
    pictures = {}
    soft = {"blur": 1.0, "reach": 2.5, "room": 6}
    japanese, english = disc["b094_01a"], disc.get("b094_01a-en")
    lit = np.clip(japanese[..., 1] / 150, 0, 1.15)
    word = spread("PASSWORD", lambda c: glyph(c, "Regular"), PASSWORD, 84.5, 58)
    kanji = [drawn(k, 7.2) for k in KIBOU]
    jobs = [(s, lit, soft) for s in word + kanji]
    if english is not None:
        hope = spread("HOPE", lambda c: letter(c, "DejaVu Sans", "Book"), HOPE, 217, 53.5)
        lit = np.clip(english[..., 1] / english[200, 172, 1], 0, 1)
        jobs += [(s, lit, {"blur": 0.3, "room": 6}) for s in hope]
    done = fit(jobs)
    size = japanese.shape[1], japanese.shape[0]
    top = depths([part for s in done[:8] for part in s], size, SCALE, reach=20)
    low = depths([part for s in done[8:10] for part in s], size, SCALE, reach=20)
    pictures["b094_01a"] = glow(japanese, np.maximum(top, low))
    if english is not None:
        # The translation lays its word over a blurred red copy (see ui.json).
        word = coverage([part for s in done[10:] for part in s], size, SCALE)
        halo = gaussian_filter(word, 3 * SCALE)
        canvas = np.empty((*word.shape, 3))
        canvas[:] = english[-2, 2]
        for share, color in ((halo, (255, 58, 0)), (word, (255, 163, 26))):
            canvas += (np.array(color) - canvas) * share[..., None]
        half = size[1] // 2 * SCALE
        pictures["b094_01a-en"] = np.concatenate([pictures["b094_01a"][:half], canvas[half:]])
    return pictures


def emergency(disc):
    return {"b006_03a": alert_art.render(disc["b006_03a"], SCALE)}


def grids(folder):
    """The strengths of the white grid, and {member: number of its strength}. Takes a while, once."""
    file = folder / "redraws" / "grids.npz"
    if not file.exists():
        members = {n: k for k, n in stills.catalog(folder).items() if n not in stills.LEFT_ALONE}
        strengths, chosen = grid.measure({n: original(folder, k) for n, k in members.items()})
        np.savez(file, strengths=strengths, names=list(chosen), numbers=list(chosen.values()))
    found = np.load(file)
    return found["strengths"], dict(zip(found["names"].tolist(), found["numbers"].tolist(), strict=True))


def painted(folder, disc):
    """The pictures of one drawing. Its file has the name of the first member."""
    text = (PLACE / f"{next(iter(disc))}.txt").read_text()
    log = lambda _: None  # noqa: E731
    if "grid" not in painting.read(text)[0]:
        return painting.paint(text, disc, SCALE, log=log)
    strengths, chosen = grids(folder)
    under = {n: strengths[chosen[n]] for n in disc}
    behind = {n: np.asarray(grid.lift(Image.fromarray(a.astype("uint8")), under[n]).convert("RGB")).astype(float) for n, a in disc.items()}
    clear = np.all([o <= 0.02 for o in under.values()], 0)
    pictures = painting.paint(text, behind, SCALE, clear, log)
    for name, picture in pictures.items():
        lines = grid.drawn(grid.place_of(under[name]), SCALE)[..., None]
        pictures[name] = picture.clip(0, 255) * (1 - lines) + 255 * lines
    return pictures


# The drawings in the folder drawings, by their first member, with other members of the same scene.
PAINTED = {
    "IM033111": (),
    "a002_01a": ("a002_01e", "a002_01n"),
}

# The members that each function draws. The English version of one has -en at the end.
DRAWINGS = {
    danger: ("f013_11a", "f013_11b", "f013_11c", "f013_11d"),
    password: ("b094_01a", "b094_01a-en"),
    emergency: ("b006_03a",),
}


def catalog(folder):
    """{reference: name} for the stills drawn here, with -en after translated ones."""
    known = {name for names in DRAWINGS.values() for name in names}
    found = {}
    for row in load_catalog(folder):
        name = Path(row["member"] or "").stem + ("" if row["lang"] == "base" else "-en")
        if row["archive"].startswith("EVENT/") and row.get("rgba") and name in known:
            found.setdefault(row["rgba"], name)  # Untranslated members have the base picture.
    scenes = {name for first, rest in PAINTED.items() for name in (first, *rest)}
    found |= {key: name for key, name in stills.catalog(folder).items() if name in scenes}
    return found


def file_of(folder, key, name):
    return folder / "redraws" / f"{name}-{key[:8]}.png"


def render(folder, names=()):
    keys = {name: key for key, name in catalog(folder).items()}
    (folder / "redraws").mkdir(exist_ok=True)
    jobs = list(DRAWINGS.items())
    jobs += [(lambda disc: painted(folder, disc), (first, *rest)) for first, rest in PAINTED.items()]
    for draw, members in jobs:
        members = [m for m in members if m in keys]
        if not members or names and not set(names) & set(members):
            continue
        disc = {m: np.asarray(original(folder, keys[m]).convert("RGB")).astype(float) for m in members}
        for member, picture in draw(disc).items():
            image = Image.fromarray(np.rint(picture).clip(0, 255).astype("uint8"))
            image.save(file_of(folder, keys[member], member))
            small = np.stack([shrink(picture[..., i]) for i in range(3)], -1)
            print(f"{member}: {np.abs(small - disc[member]).mean():.2f} from the disc on average, of 255", flush=True)


def finished(folder):
    """(reference, file) pairs for a pack, for the pictures that render has written."""
    files = {key: file_of(folder, key, name) for key, name in catalog(folder).items()}
    return [(key, file) for key, file in files.items() if file.exists()]


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--folder", type=Path, default=Path("build/native/hd"))
    parser.add_argument("names", nargs="*", help="only the drawings with these members, for example f013_11a")
    a = parser.parse_args()
    render(a.folder, a.names)
