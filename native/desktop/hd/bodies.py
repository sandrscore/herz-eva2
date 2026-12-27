"""Enlarge the 65 large drawings of BODY to 4x: close-ups of eyes and mouths, and standing figures.

They slide across the screen in some scenes, at their own size. They have the inks and flat paints
of the conversation portraits, so the same faithful model draws them. The pupils are large enough
here to stay round without the sharp model, which adds lines to the whites of the eyes.
"""

import argparse
from pathlib import Path

from copies import original
from pack import load_catalog
from upscale import upscale

ARCHIVES = "BODY/"
MODEL = "soft"
# The standing figures are 2048 by 3584 when enlarged, so only a few are held at a time.
BATCH = 12


def catalog(folder):
    """{name: reference}. B02_01 has the eyes of person 2 closed and B02_02 open, B02_05 is the
    mouth from the side and B02_06 the standing figure. B07_07 is a second one."""
    rows = load_catalog(folder)
    return {Path(r["archive"]).stem: r["rgba"] for r in rows if r["archive"].startswith(ARCHIVES)}


def file_of(folder, name):
    return folder / "bodies" / f"{name}.png"


def render(folder, tools, names=()):
    known = catalog(folder)
    if set(names) - set(known):
        raise ValueError(f"unknown drawings: {sorted(set(names) - set(known))}")
    names = names or sorted(known)
    (folder / "bodies").mkdir(exist_ok=True)
    for start in range(0, len(names), BATCH):
        batch = names[start : start + BATCH]
        for name, art in upscale({n: original(folder, known[n]) for n in batch}, tools, [MODEL]).items():
            art[MODEL].save(file_of(folder, name), compress_level=1)
        print(f"{start + len(batch)}/{len(names)}", flush=True)


def finished(folder):
    """(reference, file) pairs for a pack, for the pictures that render has written."""
    files = {key: file_of(folder, name) for name, key in catalog(folder).items()}
    return [(key, file) for key, file in files.items() if file.exists()]


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--folder", type=Path, default=Path("build/native/hd"))
    parser.add_argument("--tools", type=Path, help="folder with the upscalers (default: FOLDER/upscalers)")
    parser.add_argument("names", nargs="*", help="only these, for example B02_02")
    a = parser.parse_args()
    render(a.folder, a.tools or a.folder / "upscalers", a.names)
