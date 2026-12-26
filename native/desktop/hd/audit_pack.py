"""Read a compiled pack end to end and rank discrepancies for visual review."""

import argparse
import csv
import json
import struct
import zlib
from pathlib import Path

import numpy as np
from PIL import Image


def checked(f, length, crc):
    data = f.read(length)
    if len(data) != length or zlib.crc32(data) != crc:
        raise ValueError(
            f"truncated data or bad checksum at byte {f.tell() - len(data)}"
        )
    return data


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


def audit(pack, report, names):
    with pack.open("rb") as f:
        tag, count = struct.unpack("<8sI", f.read(12))
        if (
            tag not in (b"EVA2HD01", b"EVA2HD02")
            or not 0 < count <= 16384
            or count != len(report)
        ):
            raise ValueError("bad header or wrong manifest")
        # compile_pack writes records in order of their original RGBA digest.
        for key in sorted(report):
            w, h, s, src, dst = struct.unpack("<5I", f.read(20))
            if not (
                0 < w <= 1024
                and 0 < h <= 1024
                and s in (2, 3, 4)
                and report[key]["scale"] == s
            ):
                raise ValueError(f"invalid geometry for {key}")
            source = checked(f, w * h * 4, src)
            art = checked(f, w * h * 4 * s * s, dst)
            yield dict(
                name=names.get(key, key),
                key=key,
                scale=s,
                **differences(source, art, w, h, s),
            )
        if tag == b"EVA2HD02":
            count, length, crc = struct.unpack("<3I", f.read(12))
            if not 0 < count <= 16384 or not 0 < length <= 128 << 20:
                raise ValueError("bad glyph header")
            checked(f, length, crc)
        if f.read(1):
            raise ValueError("unexpected data at end of pack")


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
    data = sorted(
        audit(pack, report, names), key=lambda r: r["lost"] + r["gained"], reverse=True
    )
    with Path(str(pack) + ".csv").open("w", newline="") as f:
        writer = csv.DictWriter(f, fieldnames=list(data[0]))
        writer.writeheader()
        writer.writerows(data)
    print(f"{len(data)} records checked")
