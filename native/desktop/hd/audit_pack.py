"""Read a compiled pack end to end and rank discrepancies for visual review."""

import argparse
import csv
import json
from pathlib import Path

import numpy as np
import packfile
from pack import load_catalog, reference
from PIL import Image


def differences(source, art, w, h, scale):
    # Average in premultiplied color so a transparent pixel's hidden color
    # cannot make a good edge look wrong. Alpha on the GS is 0..128.
    def channels(data, size):
        im = Image.frombytes("RGBA", size, data)
        im.putalpha(im.getchannel("A").point(lambda a: min(255, a * 255 / 128)))
        return im.convert("RGBa")

    before = channels(source, (w, h))
    after = channels(art, (w * scale, h * scale)).resize((w, h), Image.Resampling.BOX)
    a, b = (np.asarray(im, dtype=np.int16) for im in (before, after))
    delta = np.abs(a - b)
    visible = (a[..., 3] > 0) | (b[..., 3] > 0)
    lost = (a[..., 3] >= 192) & (b[..., 3] < 32)
    gained = (b[..., 3] >= 192) & (a[..., 3] < 32)
    n = max(1, int(visible.sum()))
    return {
        "lost": int(lost.sum()),
        "gained": int(gained.sum()),
        "alpha": round(delta[..., 3].sum() / n, 3),
        "rgb": round(delta[..., :3].sum() / (3 * n), 3),
    }


def audit(pack, report, names, original):
    """`original` gives the pixels of a key, as the game decodes them."""
    with pack.open("rb") as f:
        # compile_pack writes records in order of their original RGBA digest.
        keys = iter(sorted(report))
        for w, h, s, known, art in packfile.read(f):
            key = next(keys, None)
            source = original(key, w) if key else b""
            if key is None or report[key]["scale"] != s or packfile.marks(source, w, h) != known:
                raise ValueError(f"wrong manifest at {key}")
            yield dict(
                name=names.get(key, key),
                key=key,
                scale=s,
                **differences(source, art, w, h, s),
            )
        if next(keys, None):
            raise ValueError("the manifest has more records than the pack")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("pack", type=Path)
    pack = parser.parse_args().pack
    report = json.loads(Path(str(pack) + ".json").read_text())
    names = json.loads(
        (pack.parent / "masters.js")
        .read_text()
        .removeprefix("const masters=")
        .removesuffix(";\n")
    )
    bits = {row["rgba"]: row.get("bits") for row in load_catalog(pack.parent) if "rgba" in row}

    def original(key, w):
        with Image.open(pack.parent / "original" / f"{key}-{w}.png") as image:
            return bytes(reference(image, bits.get(key)))

    data = sorted(
        audit(pack, report, names, original), key=lambda r: r["lost"] + r["gained"], reverse=True
    )
    with Path(str(pack) + ".csv").open("w", newline="") as f:
        writer = csv.DictWriter(f, fieldnames=list(data[0]))
        writer.writeheader()
        writer.writerows(data)
    print(f"{len(data)} records checked")
