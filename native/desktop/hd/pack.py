"""Compile explicit review selections. The game reads only the resulting file."""

import argparse
import json
import struct
import zlib
from pathlib import Path

from catalog import digest
from PIL import Image
from validate import describe


def pixels(image):
    data = bytearray(image.convert("RGBA").tobytes())
    data[3::4] = data[3::4].translate(bytes((a * 128 + 127) // 255 for a in range(256)))
    return data


def load_catalog(folder):
    text = (folder / "catalog.js").read_text()
    return json.loads(text.removeprefix("const library=").removesuffix(";\n"))["rows"]


def compile_pack(folder, selections, custom, output):
    report = {}
    pending = set(selections)
    overrides = dict(custom)
    if len(overrides) != len(custom):
        raise ValueError("conflicting custom artwork for one reference")
    missing = set(overrides)
    entries = {}
    for row in load_catalog(folder):
        key = row.get("rgba")
        for ref in row.get("refs", {}).values():
            name = ref["reg"]
            if name in selections:
                if ref["issue"]:
                    raise ValueError(f"{name}: {ref['issue']}")
                pending.discard(name)
                if key in overrides:
                    raise ValueError(f"{name}: also selected custom artwork")
                file = folder / "art" / (ref["art"] + ".png")
                if key in entries and entries[key][1] != file:
                    raise ValueError(f"{name}: conflicting artwork for the same reference")
                if digest(file.read_bytes()) != ref["art"]:
                    raise ValueError(f"{name}: modified artwork, use --replace explicitly")
                entries[key] = (row, file, name)
        if key in overrides:
            missing.discard(key)
            entries[key] = (row, Path(overrides[key]), key)
    if (
        len(entries) > 4096
        or sum(r["size"][0] * r["size"][1] * 4 for r, _, _ in entries.values()) > 256 << 20
    ):
        raise ValueError("pack exceeds runtime reference limits")
    if pending or missing or not entries:
        raise ValueError(f"no verified selection for {sorted(pending | missing)}")
    temp = output.with_suffix(output.suffix + ".tmp")
    with temp.open("wb") as f:
        f.write(struct.pack("<8sI", b"EVA2HD01", len(entries)))
        for key, (row, file, name) in sorted(entries.items()):
            w, h = row["size"]
            with Image.open(folder / "original" / f"{key}-{w}.png") as original, Image.open(file) as hd:
                if digest(original.convert("RGBA").tobytes()) != key or original.size != (w, h):
                    raise ValueError(f"{name}: modified reference")
                check = describe(row, original, hd)
                report[key] = dict(name=name, art=digest(file.read_bytes()), **check)
                scale = check["scale"]
                for cell in check["cells"]:
                    if cell.get("flags") or cell.get("warning"):
                        print("Review", name, cell["cell"], cell.get("flags", cell.get("warning")))
                source, art = pixels(original), pixels(hd)
                f.write(struct.pack("<5I", w, h, scale, zlib.crc32(source), zlib.crc32(art)))
                f.write(source)
                f.write(art)
                print(name, w, h, scale, "x", key[:12])
    temp.replace(output)
    output.with_suffix(output.suffix + ".json").write_text(json.dumps(report, indent=2) + "\n")


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--folder", type=Path, default=Path("build/native/hd"))
    p.add_argument("--replace", nargs=2, metavar=("RGBA_SHA256", "PNG"), action="append", default=[])
    p.add_argument("output", type=Path)
    p.add_argument("registrations", nargs="*")
    a = p.parse_args()
    compile_pack(a.folder, a.registrations, a.replace, a.output)
