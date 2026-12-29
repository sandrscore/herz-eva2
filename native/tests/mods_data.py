#!/usr/bin/env python3
"""Mods for native/tests/mods.c and overlay.c, good and bad ones, in build/native/test-mods."""
import json
from pathlib import Path
import shutil
import struct
import zipfile

OUT = Path("build/native/test-mods")
LARGE = b"".join(struct.pack("<I", i * 2654435761 & 0xFFFFFFFF if i % 3 else i) for i in range(50000))


def info(name, **more):
    return json.dumps({"format": 1, "id": name, "name": name.title(), "version": "1.0", "author": "A \u00e9 \U0001f600 B",
                       "nested": {"id": "not this", "list": [1, {"x": "]}"}, None]}, **more}, indent=1)


def archive(name, files, folder="", **options):
    with zipfile.ZipFile(OUT / name, "w", zipfile.ZIP_DEFLATED, **options) as z:
        for path, data, method in files:
            z.writestr(folder + path, data, method)


def main():
    shutil.rmtree(OUT, ignore_errors=True)
    PLAIN, PACKED = zipfile.ZIP_STORED, zipfile.ZIP_DEFLATED
    (OUT / "folder/disc/EVENT").mkdir(parents=True)
    (OUT / "folder/mod.json").write_text("\ufeff" + info("folder", description="A folder. " * 30), encoding="utf-8")
    (OUT / "folder/disc/EVENT/f042.har").write_bytes(b"from the folder")
    archive("archive.zip", [("mod.json", info("archive", translation=True), PACKED), ("disc/EVENT/F042.HAR", LARGE, PACKED),
                            ("disc/GAME/PLAIN.BIN", LARGE, PLAIN), ("disc/GAME/EMPTY.BIN", b"", PACKED), ("textures.hd", b"no pack", PLAIN)])
    archive("Deeper.ZIP", [("mod.json", info("deeper"), PLAIN), ("disc/GAME/PLAIN.BIN", b"deeper", PACKED)], "deeper-1.2/")
    with zipfile.ZipFile(OUT / "far.zip", "w") as z:            # 64-bit numbers, as in archives above 4 GB
        z.writestr("mod.json", info("far"))
        with z.open("disc/GAME/FAR.BIN", "w", force_zip64=True) as f:
            f.write(LARGE)
    data = bytearray((OUT / "far.zip").read_bytes())            # and the same for the list, which zipfile only writes when needed
    end = data.rindex(b"PK\5\6")
    count, size, start = struct.unpack("<HII", data[end + 10:end + 20])
    data[end:] = (struct.pack("<IQHHIIQQQQ", 0x06064B50, 44, 45, 45, 0, 0, count, count, size, start) + struct.pack("<IIQI", 0x07064B50, 0, end, 1) +
                  struct.pack("<IHHHHIIH", 0x06054B50, 0, 0, 0xFFFF, 0xFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0))
    (OUT / "far.zip").write_bytes(data)
    archive("no-info.zip", [("readme.txt", "nothing", PLAIN)])
    archive("newer.zip", [("mod.json", info("newer").replace('"format": 1', '"format": 99'), PLAIN)])
    archive("json.zip", [("mod.json", info("json")[:-5], PLAIN)])
    (OUT / "not-a.zip").write_bytes(b"PK nothing of the kind" * 9)
    (OUT / "twin").mkdir()
    (OUT / "twin/mod.json").write_text(info("folder"))
    (OUT / "notes.txt").write_text("not a mod")
    broken = bytearray((OUT / "archive.zip").read_bytes())
    broken = broken.replace(b'"archive"', b'"brokens"') if b'"archive"' in broken else broken
    (OUT.parent / "test-archive.zip").write_bytes(broken)       # mods.c damages it in many places


if __name__ == "__main__":
    main()
