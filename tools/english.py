#!/usr/bin/env python3
"""Build the English translation (mods/translation-en) for the desktop game.

It reads the game files from disc/ and eva2.elf and writes a folder "english" next to the
game, which uses it from then on. Run it again after changing the translation."""
from pathlib import Path
import shutil
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools/translation"))
import eva2_mod  # noqa: E402


def main():
    mod = eva2_mod.Mod(ROOT / "mods/translation-en")
    built = eva2_mod.build([mod], log=lambda text: print(text, file=sys.stderr))
    for program in "build/native/eva2/eva2", "build/windows/eva2/eva2.exe":
        if (ROOT / program).exists():
            target = (ROOT / program).with_name("english")
            shutil.rmtree(target, ignore_errors=True)
            shutil.copytree(built, target)
            print(target)


if __name__ == "__main__":
    try:
        main()
    except eva2_mod.ModError as error:
        raise SystemExit(f"error: {error}")
