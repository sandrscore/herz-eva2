#!/usr/bin/env python3
"""Make a .zip archive of a mod's folder for the desktop game (notes/MODS.md).

Texture packs, movies and sound are stored as they are: the game reads them from the middle of the
archive, and they are compressed already.

Nobody may share the game's files. With --disc, a folder with those of the disc, whole files in disc/ are
packed as NAME.patch, which only has what is different (tools/disc_patch.py)."""
import argparse
import hashlib
import json
from pathlib import Path
import zipfile

import disc_patch

STORED = {".hd", ".pss", ".png", ".zip"}
KNOWN = {"mod.json", "textures.hd", "eva2.elf.patch", "eva2.strings", "eva2.runtime"}
PART = 2000 << 20          # a file of a GitHub release has to stay below 2 GiB
LARGEST = 256 << 20         # a packed file is unpacked in memory as a whole


def cut(archive):
    """The archive as files of at most PART bytes, NAME.1 and so on. Only if it is larger"""
    size = archive.stat().st_size
    if size <= PART:
        return [archive]
    parts = []
    with archive.open("rb") as f:
        while f.tell() < size:
            parts.append(archive.with_name(f"{archive.name}.{len(parts) + 1}"))
            with parts[-1].open("wb") as part:
                left = PART
                while left and (block := f.read(min(left, 16 << 20))):
                    part.write(block)
                    left -= len(block)
    return parts


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("folder", type=Path)
    parser.add_argument("archive", type=Path, nargs="?", help="ID-VERSION.zip beside the folder without it")
    parser.add_argument("--disc", type=Path, help="folder with the disc's files")
    parser.add_argument("--parts", action="store_true", help=f"cut an archive of more than {PART >> 20} MiB into files for a GitHub release")
    args = parser.parse_args()
    try:
        info = json.loads((args.folder / "mod.json").read_text(encoding="utf-8-sig"))
        name = f"{info['id']}-{info['version']}.zip"
    except (OSError, KeyError, ValueError) as error:
        raise SystemExit(f"mod.json: {error}: it needs at least format, id, name and version")
    archive = args.archive or args.folder.resolve().parent / name
    files = sorted(p for p in args.folder.rglob("*") if p.is_file() and not p.name.startswith("."))
    draft = archive.with_name(archive.name + ".part")
    whole = 0
    with zipfile.ZipFile(draft, "w", compresslevel=6) as z:
        for path in files:
            inside = path.relative_to(args.folder).as_posix()
            if inside.lower() not in KNOWN and not inside.lower().startswith("disc/") and path.suffix.lower() not in (".md", ".txt"):
                print(f"the game will not use {inside}")
            if inside.lower().startswith("disc/") and path.suffix.lower() != ".patch":
                old = disc_patch.original(args.disc, inside[5:]) if args.disc else None
                if old:
                    z.writestr(inside + ".patch", disc_patch.checked(old.read_bytes(), path.read_bytes()), zipfile.ZIP_DEFLATED)
                    continue
                whole += 1
            stored = path.suffix.lower() in STORED or path.stat().st_size > LARGEST
            z.write(path, inside, zipfile.ZIP_STORED if stored else zipfile.ZIP_DEFLATED)
    draft.replace(archive)
    print(f"{archive}: {len(files)} files, {archive.stat().st_size / 1e6:.1f} MB")
    if whole:
        print(f"{whole} whole files for disc/. If they are the game's with changes, use --disc before you share the mod")
    if args.parts:
        with archive.open("rb") as f:
            print("SHA-256", hashlib.file_digest(f, "sha256").hexdigest())
        print(*cut(archive), sep="\n")


if __name__ == "__main__":
    main()
