#!/usr/bin/env python3
"""Make a .zip archive of a mod's folder for the desktop game (notes/MODS.md).

Texture packs, movies and sound are stored as they are: the game reads them from the middle of the
archive, and they are compressed already."""
import argparse
import json
from pathlib import Path
import zipfile

STORED = {".hd", ".pss", ".png", ".zip"}
KNOWN = {"mod.json", "textures.hd", "eva2.elf.patch", "eva2.strings", "eva2.runtime"}
LARGEST = 256 << 20         # a packed file is unpacked in memory as a whole


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("folder", type=Path)
    parser.add_argument("archive", type=Path, nargs="?", help="ID-VERSION.zip beside the folder without it")
    args = parser.parse_args()
    try:
        info = json.loads((args.folder / "mod.json").read_text(encoding="utf-8-sig"))
        name = f"{info['id']}-{info['version']}.zip"
    except (OSError, KeyError, ValueError) as error:
        raise SystemExit(f"mod.json: {error}: it needs at least format, id, name and version")
    archive = args.archive or args.folder.resolve().parent / name
    files = sorted(p for p in args.folder.rglob("*") if p.is_file() and not p.name.startswith("."))
    draft = archive.with_name(archive.name + ".part")
    with zipfile.ZipFile(draft, "w", compresslevel=6) as z:
        for path in files:
            inside = path.relative_to(args.folder).as_posix()
            if inside.lower() not in KNOWN and not inside.lower().startswith("disc/") and path.suffix.lower() not in (".md", ".txt"):
                print(f"the game will not use {inside}")
            stored = path.suffix.lower() in STORED or path.stat().st_size > LARGEST
            z.write(path, inside, zipfile.ZIP_STORED if stored else zipfile.ZIP_DEFLATED)
    draft.replace(archive)
    print(f"{archive}: {len(files)} files, {archive.stat().st_size / 1e6:.1f} MB")


if __name__ == "__main__":
    main()
