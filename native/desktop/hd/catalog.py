"""Build a local, offline review library from the player's files."""

import argparse
import json
import struct
import sys
import zlib
from collections import Counter
from functools import lru_cache
from hashlib import sha256
from pathlib import Path

import numpy as np
from PIL import Image

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[2] / "tools/translation"))
import eva2_assets as assets


def digest(data):
    return sha256(data).hexdigest()


def cells(data):
    # HHTexFileHeader and HHTexFileRecord in hhtex.c
    end, records, total, named = struct.unpack_from("<3HB", data, 4)
    if end > len(data):
        raise ValueError("truncated cell header")
    offset = 12
    result = []
    for _ in range(records):
        number, count = struct.unpack_from("<iH", data, offset)
        offset += 8
        name = ""
        if named:
            name = data[offset : offset + 8].split(b"\0")[0].decode("cp932", "replace")
            offset += 8
        if offset + 8 * count > end:
            raise ValueError("cells outside header")
        for i in range(count):
            result.append([number, name, i, *struct.unpack_from("<4h", data, offset)])
            offset += 8
    if total != len(result):
        raise ValueError("inconsistent cell count")
    return result


@lru_cache(maxsize=32)
def pixel_map(width, height, bits):
    # Reuse the translation decoder's GS addressing across identically sized sheets.
    w, h = width // 2, height // (2 if bits == 8 else 4)
    memory = np.zeros(max(w >> 6, 1) * ((h + 31) // 32) * 8192, dtype=np.int32)
    for y in range(h):
        for x in range(w):
            a = assets._addr32(w, x, y)
            n = (y * w + x) * 4
            memory[a : a + 4] = n, n + 1, n + 2, n + 3
    addr = assets._addr8 if bits == 8 else assets._addr4
    at = np.fromiter(
        (addr(width, x, y) for y in range(height) for x in range(width)), np.int32, width * height
    ).reshape(height, width)
    return (memory[at], None) if bits == 8 else (memory[at >> 1], ((at & 1) * 4).astype("uint8"))


def decode(t):
    if t.bits == 24:
        return Image.frombytes("RGBA", (t.width, t.height), t.rgba())
    data = np.frombuffer(t.data, dtype="uint8", offset=t.pixel_offset + 8)
    if t.linear:
        ix = data[: t.width * t.height].reshape(t.height, t.width)
    else:
        at, shift = pixel_map(t.stored_width, t.stored_height, t.bits)
        ix = data[at][: t.height, : t.width]
        if shift is not None:
            ix = (ix >> shift[: t.height, : t.width]) & 15
    return indexed(ix, t.palette())


def indexed(ix, palette):
    lut = np.array([(r, g, b, assets.ps2_to_png_alpha(a)) for r, g, b, a in palette], dtype="uint8")
    return Image.fromarray(lut[ix])


def candidates(pack, out):
    if not pack:
        return {}
    pack = pack.resolve()
    handoff = json.loads((pack / "art-handoff.json").read_text())
    origins = json.loads((pack / "selection.json").read_text())["registrations"]
    found = {}
    checked = {}
    for lang, variant in handoff["variants"].items():
        for item in variant["textures"]:
            name = item["registration"]
            key = (lang, item["archive"], int(item["id"].split("__")[1]))
            if name not in checked:
                file = pack / item["image"]
                problem = None
                if (
                    not file.resolve().is_relative_to(pack.resolve())
                    or not file.is_file()
                    or digest(file.read_bytes()) != item["sha256"]
                ):
                    problem = "missing or changed artwork"
                else:
                    with Image.open(file) as image:
                        if list(image.size) != item["size"] or list(image.size) != [
                            4 * n for n in item["native_size"]
                        ]:
                            problem = "wrong HD dimensions"
                        else:
                            (out / "art" / f"{item['sha256']}.png").write_bytes(file.read_bytes())
                checked[name] = problem
            found[key] = {
                "reg": name,
                "art": item["sha256"],
                "origin": origins[name]["origin"],
                "expected": item["native_rgba_sha256"],
                "issue": checked[name],
                "member": item["member"],
                "size": item["native_size"],
            }
    return found


def members_of(data):
    if data[:6] != b"HGAR\0\0":
        return assets.open_archive(data).members
    # Version zero omits filenames and stores offsets relative to byte 12.
    (count,) = struct.unpack_from("<H", data, 6)
    members = []
    for i, offset in enumerate(struct.unpack_from(f"<{count}I", data, 8)):
        start = 12 + offset
        flags, length = struct.unpack_from("<II", data, start)
        payload = data[start + 8 : start + 8 + length]
        if len(payload) != length:
            raise ValueError("short HGAR member")
        if flags >> 31:
            payload = assets.PackedFile(payload).members[0].data
        members.append(assets.Member(b"", payload, bool(flags >> 31), f"#{i}"))
    return members


def linear(data, start, w, h, bits, clut):
    palette = list(struct.iter_unpack("<4B", data[clut : clut + 4 * (1 << bits)]))
    ix = np.frombuffer(data, np.uint8, count=(w * h * bits + 7) // 8, offset=start)
    if bits == 8:
        palette = [palette[assets._csm1(i)] for i in range(256)]
    else:
        ix = np.stack((ix & 15, ix >> 4), axis=1).ravel()[: w * h]
    return indexed(ix.reshape(h, w), palette), bits, palette, "linear indexed"


def read_image(data):
    """Decode the additional direct, linear and mipmapped HGPT layouts for review."""
    if data[:4] == b"HGPT":
        (info,) = struct.unpack_from("<H", data, 4)
        psm, w, h, mip = struct.unpack_from("<4H", data, info + 2)
        pos = info + 16
        magic, pw, ph = struct.unpack_from("<4sHH", data, pos)
        if psm in (0x2000, 0x5E00) and magic == b"PPD\0" and (pw, ph) == (w, h):
            image = Image.frombytes("RGBA", (w, h), data[pos + 8 :])
            image.putalpha(image.getchannel("A").point(assets.ps2_to_png_alpha))
            return image, 32, [], "direct RGBA"
        if psm in (assets.PSMT8, assets.PSMT4):
            bits = 8 if psm == assets.PSMT8 else 4
            length = (w * h * bits + 7) // 8
            # Old HGPT has the same linear pixel and CLUT layout as HGMT.
            if len(data) == info + 8 + length + 4 * (1 << bits):
                start = info + 8
                return linear(data, start, w, h, bits, start + length)
            if magic == b"PPD\x13" and (pw, ph) == (w, h) and bits == 8:
                end = pos + 8 + length
                if data[end : end + 8] != b"PPD\0\x10\0\x10\0":
                    raise ValueError("missing linear palette")
                return linear(data, pos + 8, w, h, bits, end + 8)
        if mip and psm in (assets.PSMT8, assets.PSMT4) and pw * 2 < w:
            # The transfer puts consecutive pages (including lower levels)
            # in a single vertical strip. Reinterpret just level zero.
            bits = 8 if psm == assets.PSMT8 else 4
            end = pos + 8 + pw * ph * 4
            memory = np.zeros(pw * ph * 4, dtype=np.uint8)
            src = np.frombuffer(data, np.uint8, count=pw * ph * 4, offset=pos + 8)
            for y in range(ph):
                for x in range(pw):
                    a = assets._addr32(pw, x, y)
                    n = (y * pw + x) * 4
                    memory[a : a + 4] = src[n : n + 4]
            address = assets._addr8 if bits == 8 else assets._addr4
            at = np.fromiter((address(w, x, y) for y in range(h) for x in range(w)), np.int32).reshape(h, w)
            ix = memory[at] if bits == 8 else (memory[at >> 1] >> ((at & 1) * 4)) & 15
            palette = list(struct.iter_unpack("<4B", data[end + 8 : end + 8 + 4 * (1 << bits)]))
            if bits == 8:
                palette = [palette[assets._csm1(i)] for i in range(256)]
            return indexed(ix, palette), bits, palette, "mip level zero"
    t = assets.Texture(data)
    return decode(t), t.bits, t.palette() if t.colors else [], "standard"


def inspect(data, out):
    row = {"kind": data[:4].decode(), "source": digest(data)}
    try:
        image, bits, palette, layout = read_image(data)
        row.update(size=list(image.size), bits=bits, cells=cells(data), layout=layout)
        key = digest(image.tobytes())
        row["rgba"] = key
        row["palette"] = palette
        row["alpha"] = image.getextrema()[3]
        file = out / "original" / f"{key}-{image.width}.png"
        if not file.exists():
            image.save(file, compress_level=2)
    except (ValueError, IndexError, struct.error) as e:
        row["error"] = str(e)
    return row


def apply_history(ref, finding, audit):
    # Registrations survive redraws. A withdrawal applies to a particular file.
    ref["history"] = "Earlier revision · " + finding["verdict"] + " · " + finding["action"]
    if not finding.get("withdrawn_path"):
        return
    root = audit.resolve().parent.parent
    relative = Path(finding["withdrawn_path"]).parts
    if relative[:2] != ("out", "hd-textures"):
        return
    withdrawn = root.joinpath(*relative[2:]).resolve()
    if not withdrawn.is_relative_to(root) or not withdrawn.is_file():
        return
    if digest(withdrawn.read_bytes()) == ref["art"]:
        ref["issue"] = "withdrawn artwork"
    else:
        ref["history"] = "Earlier artwork withdrawn · current file differs. Review separately."


def build(disc, english, pack, out, audit):
    findings = {f["registration"]: f for f in json.loads(audit.read_text())} if audit else {}
    for folder in ("art", "original"):
        (out / folder).mkdir(parents=True, exist_ok=True)
    if not disc.is_dir():
        raise ValueError(f"missing disc tree: {disc}")
    if english and not english.is_dir():
        raise ValueError(f"missing English tree: {english}")
    refs = candidates(pack, out)
    rows, gaps, cache = [], [], {}
    for path in sorted(disc.rglob("*")):
        if path.suffix.lower() not in (".har", ".zpt"):
            continue
        archive = path.relative_to(disc).as_posix()
        override = english / archive if english else None
        versions = [("base", path)]
        if override and override.is_file():
            versions.append(("en", override))
        for lang, file in versions:
            try:
                members = members_of(file.read_bytes())
            except (ValueError, struct.error, zlib.error) as e:
                gaps.append([lang, archive, str(e)])
                continue
            for i, m in enumerate(members):
                if m.data[:4] not in (b"HGPT", b"HGMT"):
                    continue
                source = digest(m.data)
                if source not in cache:
                    cache[source] = inspect(m.data, out)
                row = dict(cache[source], archive=archive, index=i, member=m.name, lang=lang)
                for language in [lang] if len(versions) > 1 or not english else ["base", "en"]:
                    ref = refs.pop((language, archive, i), None)
                    if ref:
                        if ref["reg"] in findings:
                            apply_history(ref, findings[ref["reg"]], audit)
                        if (ref["expected"], ref["member"], ref["size"]) != (
                            row.get("rgba"),
                            m.name,
                            row.get("size"),
                        ):
                            ref["issue"] = "native reference differs"
                        row.setdefault("refs", {})[language] = ref
                rows.append(row)
    gaps.extend([lang, archive, f"{i} unmatched {ref['reg']}"] for (lang, archive, i), ref in refs.items())
    base = [r for r in rows if r["lang"] == "base"]
    counts = Counter((r["rgba"], tuple(r["size"])) for r in base if "rgba" in r)
    for r in rows:
        if "rgba" in r:
            r["copies"] = counts[r["rgba"], tuple(r["size"])]
    summary = {
        "originals": len(base),
        "decoded_unique": len(counts),
        "english_rows": len(rows) - len(base),
        "errors": sum("error" in r for r in rows),
        "cells": sum(len(r.get("cells", [])) for r in rows if r["lang"] == "base"),
        "references": sum(len(r.get("refs", {})) for r in rows),
        "verified": sum(not ref["issue"] for r in rows for ref in r.get("refs", {}).values()),
    }
    print(summary, "gaps", len(gaps))
    palettes = {}
    for row in rows:
        if "palette" in row:
            values = tuple(row["palette"])
            row["palette"] = palettes.setdefault(values, len(palettes))
    result = {"summary": summary, "gaps": gaps, "palettes": list(palettes), "rows": rows}
    (out / "catalog.js").write_text("const library=" + json.dumps(result, separators=(",", ":")) + ";\n")
    if not (out / "masters.js").exists():
        (out / "masters.js").write_text("const masters={};\n")
    (out / "index.html").write_bytes((HERE / "index.html").read_bytes())


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--disc", type=Path, default=Path("disc"))
    parser.add_argument("--english", type=Path)
    parser.add_argument("--audit", type=Path, help="optional prior findings.json")
    parser.add_argument("--pack", type=Path)
    parser.add_argument("--out", type=Path, default=Path("build/native/hd"))
    args = parser.parse_args()
    build(**vars(args))
