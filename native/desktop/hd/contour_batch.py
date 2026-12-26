"""Fixed 4x contour study on independent disc stills. No per-picture processing."""

import argparse
from base64 import b64encode
from concurrent.futures import ProcessPoolExecutor
from html import escape
from io import BytesIO
from pathlib import Path

import numpy as np
import stills
from copies import original
from pair_contours import draw
from PIL import Image
from trace_study import rgb

CASES = [
    ("s003_01a", "Shoreline", "Foam and pale gradients", (220, 83)),
    ("b016_01a", "Profile", "Expression and tapered lashes", (207, 7)),
    ("s002_11a", "Cockpit", "Pupils and hair tips", (201, 113)),
    ("IM036117", "Red armor", "Glow and faint edges", (185, 65)),
    ("f013_03a", "Press conference", "Small face and microphones", (213, 27)),
    ("f056_02a", "Paper cranes", "Sharp folds and distant silhouettes", (232, 74)),
    ("f002_05a", "Cat", "Whiskers and fur", (100, 88)),
    ("IM036109", "City", "Cables and distant buildings", (145, 34)),
    ("f050_01a", "Office", "Equipment and paper edges", (375, 271)),
    ("n008_10a", "Flashback", "Faces under grain and grid lines", (191, 133)),
    ("f089_01a", "Sketches", "Fine ink in deep shadow", (116, 42)),
    ("f011_02a", "Alert", "Lettering and honeycomb pattern", (86, 22)),
]


def render(job):
    folder, name, key = job
    disc = original(folder, key).convert("RGB")
    out = folder / "contour-batch"
    art = rgb(draw(np.asarray(disc, float), 4))
    art.save(out / (name + ".png"))
    disc.save(out / (name + "-disc.png"))
    print(name, disc.size, key[:8], flush=True)


def build(folder):
    keys = {name: key for key, name in reversed(stills.catalog(folder).items())}
    (folder / "contour-batch").mkdir(exist_ok=True)
    jobs = [(folder, name, keys[name]) for name, *_ in CASES]
    with ProcessPoolExecutor(3) as pool:
        list(pool.map(render, jobs))


def detail(image, x, y, scale):
    box = tuple(v * scale for v in (x, y, x + 110, y + 61))
    buffer = BytesIO()
    image.crop(box).save(buffer, "PNG")
    return "data:image/png;base64," + b64encode(buffer.getvalue()).decode("ascii")


def gallery(out):
    """Two standalone pages. Both original views use the very same disc PNG."""
    cards = []
    rows = [
        """<!doctype html><html lang="en"><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>EVA2 · Contour details</title>
<style>
body{margin:auto;max-width:1332px;background:#111315;color:#efefec;font:15px system-ui,sans-serif}
header,section{display:grid;grid-template-columns:repeat(3,1fr);gap:6px}
header{position:sticky;top:0;background:#292d30;text-align:center;padding:12px 0}
strong{color:#f3c678}
h2{font-size:16px;margin:22px 6px 9px}
span{font-size:14px;color:#b9bdbf;font-weight:400}
img{width:100%;min-width:0}
img:first-child{image-rendering:pixelated}
</style>
<header><b>Disc pixels</b><b>Smooth disc</b><strong>4× trace</strong></header>"""
    ]
    for name, title, focus, (x, y) in CASES:
        art, disc = out / f"{name}.png", out / f"{name}-disc.png"
        with Image.open(art) as large, Image.open(disc) as small:
            if small.width != 512 or large.size != (4 * small.width, 4 * small.height):
                raise ValueError(f"Unexpected dimensions for {name}")
            source = detail(small, x, y, 1)
            rows.append(
                f"<h2>{escape(title)} <span>· {name} · {escape(focus)}</span></h2>"
                f'<section><img alt="Disc pixels" src="{source}">'
                f'<img alt="Smooth disc" src="{source}">'
                f'<img alt="Trace" src="{detail(large, x, y, 4)}"></section>'
            )
            cards.append(
                f'<article data-title="{escape(title)}" data-height="{large.height}">'
                f"<h2>{escape(title)} <code>{name}</code><span>{escape(focus)}</span></h2>"
                '<div class="viewport"><figure>'
            )
        for kind, path in [("art", art), ("disc", disc)]:
            data = b64encode(path.read_bytes()).decode("ascii")
            cards.append(
                f'<img class="{kind}" alt="{name} {kind}" src="data:image/png;base64,{data}">'
            )
        cards.append("</figure></div></article>")
    (out / "details.html").write_text("\n".join(rows) + "</html>", encoding="utf-8")
    template = Path(__file__).with_suffix(".html").read_text(encoding="utf-8")
    (out / "index.html").write_text(
        template.replace("<!--STILLS-->", "\n".join(cards)), encoding="utf-8"
    )


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--gallery-only", action="store_true", help="Use the existing rendered PNGs"
    )
    folder = Path("build/native/hd")
    if not parser.parse_args().gallery_only:
        build(folder)
    gallery(folder / "contour-batch")
