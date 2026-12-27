"""Render the approved 4x contour trace for story and mini-event stills."""

import argparse
from concurrent.futures import ProcessPoolExecutor, as_completed
from pathlib import Path

import numpy as np
import redraws
import stills
from copies import original
from pack import load_catalog
from pair_contours import draw
from PIL import Image
from trace_study import rgb

# Gendo's office, an office ceiling and the empty bath: places that are one painting.
MAPS = {"fm008a", "fm010a", "fm017a"}


def paintings(folder):
    rows = [r for r in load_catalog(folder) if r["archive"].startswith("MAP/")]
    return {r["rgba"]: name for r in rows if (name := Path(r["member"]).stem) in MAPS}


def targets(folder):
    # Keep the dedicated drawings, including the two password languages.
    drawn = redraws.catalog(folder)
    return {
        key: folder / "contours" / f"{name}-{key[:8]}.png"
        for key, name in (stills.catalog(folder) | paintings(folder)).items()
        if key not in drawn
    }


def finished(folder):
    return [(key, path) for key, path in targets(folder).items() if path.is_file()]


def render_one(folder, key, path):
    disc = original(folder, key)
    art = rgb(draw(np.asarray(disc.convert("RGB"), float), 4))
    alpha = disc.getchannel("A")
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
