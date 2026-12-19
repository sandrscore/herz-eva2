#!/usr/bin/env python3
"""Build standalone x64 Windows programs with LLVM-MinGW, SDL3 and miniz."""
import argparse
import os
from pathlib import Path
import re
import shutil
import subprocess

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "build/windows"
# lld-link resolves external references before discarding unused COFF
# sections. Limit exports in these mixed game/SDK units so Clang can remove
# unreachable EE code first. A missing live dependency still fails the link.
EXPORTS = {
    "src/gmmain.c": "func_0015C348 func_0015C5D0 func_0015C590 func_0015C5A0 func_0015C8A0 func_0015CAD8 func_0015CAE8 func_0015CAF8",
    "native/desktop/clock.c": "func_0015ABE8 func_0015AC18 func_0015AA50 func_0015AAD0 func_0015AAF0 func_0015ABA0 func_0015B198 func_0015B208",
    "src/saveload.c": "func_0017E950 func_0017F688 func_0017C780 func_0017C800",
    "src/cdfile.c": "func_00106950 func_00106BD0",
    "src/debug.c": "func_00105868 func_00105C28",
    "src/hahig/hhdprint.c": "func_00113A60 func_001139F8",
    "native/desktop/menu.c": "desktop_menu_open desktop_menu_row desktop_menu_label desktop_menu_reset desktop_choose_slot",
}


def run(*cmd):
    subprocess.run(cmd, cwd=ROOT, check=True)


def compile_unit(cc, flags, src, exports):
    ir = OUT / (Path(src).stem + ".ll")
    obj = ir.with_suffix(".o")
    run(cc, *flags, "-S", "-emit-llvm", src, "-o", ir)
    lines = ir.read_text().splitlines(keepends=True)
    missing = set(exports.split())
    for i, line in enumerate(lines):
        if line.startswith("define "):
            name = re.search(r"@([A-Za-z0-9_]+)\(", line)[1]
            if name in missing:
                missing.remove(name)
            else:
                lines[i] = line.replace("define dso_local ", "define internal ", 1)
    if missing:
        raise RuntimeError(f"{src} lacks {sorted(missing)}")
    ir.write_text("".join(lines))
    run(cc, "-O2", "-c", ir, "-o", obj)
    return obj


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cc", default=os.getenv("MINGW_CC", "x86_64-w64-mingw32-clang"))
    parser.add_argument("--sdl", type=Path, default=os.getenv("SDL3_DIR"))
    parser.add_argument("--miniz", type=Path, default=os.getenv("MINIZ_DIR"))
    args = parser.parse_args()
    if not args.sdl or not args.miniz:
        parser.error("provide --sdl and --miniz or set SDL3_DIR and MINIZ_DIR")
    sdl, mini = args.sdl.resolve(), args.miniz.resolve()
    OUT.mkdir(parents=True, exist_ok=True)
    flags = ["-std=gnu11", "-O2", "-Wall", "-Werror", "-Wno-unused-function",
             "-DM2CTX", "-Iinclude", "-Inative/desktop", "-I", sdl / "include"]
    pad = compile_unit(args.cc, flags, "src/gmmain.c", "func_0015C5D0")
    run(args.cc, *flags, "native/desktop/tasks.c", "native/tests/tasks.c", pad,
        "-o", OUT / "test-tasks.exe")
    pad = pad.replace(OUT / "gmmain-pad.o")
    objects = {}
    for src, exports in EXPORTS.items():
        extra = ["-DEVA2_DESKTOP"]
        if src in ("src/cdfile.c", "native/desktop/clock.c"):
            extra += ["-Wno-implicit-int", "-Wno-return-type", "-Wno-unused-variable"]
        if src in ("src/cdfile.c", "src/saveload.c"):
            extra += ["-D__asm__(...)="]
        if src in ("src/debug.c", "src/hahig/hhdprint.c"):
            extra += ["-D__builtin_stdarg_start=__builtin_va_start", "-Wno-int-to-pointer-cast"]
        objects[src] = compile_unit(args.cc, flags + extra, src, exports)
    inputs = ["native/desktop/input.c", "native/desktop/tasks.c", "src/pad.c"]
    libs = ["-L", sdl / "lib", "-lSDL3"]
    run(args.cc, *flags, *inputs, "native/tests/input.c", pad, objects["src/debug.c"],
        objects["native/desktop/menu.c"], *libs, "-o", OUT / "test-input.exe")
    archive = objects.pop("src/hahig/hhdprint.c")
    run(args.cc, *flags, *inputs, "native/tests/session.c", "native/desktop/session.c",
        *objects.values(), *libs, "-o", OUT / "test-session.exe")
    textures = ["-DEVA2_MINIZ", "-I", mini, mini / "miniz_tinfl.c", "native/desktop/archive.c", archive]
    run(args.cc, *flags, *textures, "native/tests/archive.c", *libs, "-o", OUT / "test-archive.exe")
    run(args.cc, *flags, *textures, "native/desktop/main.c", "native/desktop/session.c",
        *inputs, *objects.values(), *libs, "-o", OUT / "eva2-desktop.exe")
    shutil.copy2(sdl / "bin/SDL3.dll", OUT)
    print(OUT / "eva2-desktop.exe")


if __name__ == "__main__":
    main()
