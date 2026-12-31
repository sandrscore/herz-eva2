#!/usr/bin/env python3
"""Build the English translation as a mod for the desktop game. Its repository, herz-translation-en, has to be at or linked from
mods/translation-en.

It reads the game files from disc/ and eva2.elf, none of which end up in the mod, and writes the folder mods/translation-en next to the
game, which uses it from then on. Run it again after changing the translation. tools/pack_mod.py makes
an archive of it."""
import json
from pathlib import Path
import shutil
import sys

ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT / "mods/translation-en"
sys.path.insert(0, str(ROOT / "tools/translation"))
import disc_patch  # noqa: E402
import eva2_mod  # noqa: E402


def write(built, target):
    """The builder's folder as a mod (notes/MODS.md): only what it changes in the disc's files, which go into disc/."""
    shutil.rmtree(target, ignore_errors=True)
    target.mkdir(parents=True)
    for path in built.iterdir():
        if path.is_dir():
            for file in path.iterdir():
                name = f"{path.name}/{file.name}"
                patch = target / "disc" / f"{name}.patch"
                patch.parent.mkdir(parents=True, exist_ok=True)
                patch.write_bytes(disc_patch.checked(disc_patch.original(ROOT / "disc", name).read_bytes(), file.read_bytes()))
        elif path.suffix != ".json":
            shutil.copy2(path, target)
    source = json.loads((SOURCE / "mod.json").read_text())
    info = {key: source[key] for key in ("format", "id", "name", "version", "author", "description")}
    (target / "mod.json").write_text(json.dumps({**info, "format": 2, "translation": True}, indent=2) + "\n")


def main():
    if not (SOURCE / "mod.json").exists():
        raise SystemExit("mods/translation-en is missing, see notes/MODS.md")
    built = eva2_mod.build([eva2_mod.Mod(SOURCE)], log=lambda text: print(text, file=sys.stderr))
    for program in "build/native/herz/herz", "build/windows/herz/herz.exe":
        if (ROOT / program).exists():
            target = (ROOT / program).parent / "mods/translation-en"
            write(built, target)
            print(target)


if __name__ == "__main__":
    try:
        main()
    except eva2_mod.ModError as error:
        raise SystemExit(f"error: {error}")
