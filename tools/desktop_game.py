#!/usr/bin/env python3
"""Build the desktop game: the engine and overlays from src/, with PC parts from native/desktop.

Run in the build container for Linux, or with --windows and the settings of
tools/desktop_windows.py for Windows. The game's data tables are not in the
program. They come from the player's SLPS_252.99 at start-up, into a block with
the PS2's memory layout. This script points the source's D_ symbols into it."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import re
import shutil
import subprocess

import desktop_windows
import gamecc
import vu_blocks

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "build/native/herz"
VERSION = (ROOT / "native/release/VERSION").read_text().strip()
# The old C has many harmless warnings. gnu89 matches how ee-gcc read it.
FLAGS = ["-w", "-std=gnu89", "-fpermissive", "-DEVA2_GAME"]
# Assertion failures stop the program instead of showing the game's own screen.
EXTRA = {"src/debug.c": ["-Dfunc_001051D0=game_error_screen"],
         "src/hahig/hhdrawlk.c": ["-Dfunc_00134B58=game_assert_screen"]}
SKIP = {"src/crt0.c", "src/hahig/hhtask.c"}         # tasks.c includes hhtask.c
# What clang rejects and gcc -fpermissive accepts
CLANG = ["-w", "-std=gnu89", "-DEVA2_GAME", *(f"-Wno-{w}" for w in """int-conversion incompatible-pointer-types return-type implicit-int
         incompatible-function-pointer-types implicit-function-declaration return-mismatch""".split())]
OVERLAYS = ["title", "free", "battle", "ending", "mini"]
GAME = ["gamelib", "libc", "kernel", "vector", "hig", "tasks", "backdrop", "walk", "title_items", "cheats", "notice"]
PC = ["platform", "game", "motion", "input", "disc", "change", "card", "render", "vu", "gs", "hd", "sound", "movie", "math", "mods", "places", "menu_entry", "http", "json", "sha", "discover", "update", "unpack", "archive", "inflate", "patches", "command", "keep", "options", "overlay", "settings", "extras", "achievements", "presence", "fast", "ui", "pointer", "prompts", "symbols", "gpu", "light", "stills"]


def symbols(nm, objects):
    defined, wanted = set(), set()
    for line in subprocess.run([nm, *objects], capture_output=True, text=True, check=True).stdout.splitlines():
        if (f := line.split()) and len(f) >= 2 and not line.endswith(":"):
            (wanted if f[-2] == "U" else defined if f[-2].isupper() else set()).add(f[-1])
    return defined, wanted


def image_source(missing, functions, windows):
    """Assembly for the memory block, its symbols, the pointer list, and stubs
    that stop with their name for whatever the game still lacks."""
    alias = {}
    for name in ["config/symbol_addrs.txt", "config/undefined_syms.txt", *(f"config/prog/{o}_syms.txt" for o in OVERLAYS)]:
        alias.update(re.findall(r"^(\w+)\s*=\s*0x(\w+);", (ROOT / name).read_text(), re.M))
    for o in OVERLAYS:                                  # gamecc.py puts the overlay's name before these
        names = "".join(p.read_text() for p in sorted((ROOT / "config/prog").glob(f"{o}_*.txt")))
        alias.update((f"{o}_{n}", a) for n, a in re.findall(r"^(viewer_\w+)\s*=\s*0x(\w+);", names, re.M))
    at = {int(a, 16): n for n, a in alias.items() if n in functions}
    at.update({int(n[5:], 16): n for n in functions if re.fullmatch("func_[0-9A-F]{8}", n)})
    data = [".bss", ".balign 0x1000", ".globl desktop_ram", "desktop_ram: .zero 0x2000000"]
    stubs, table = [".text"], [".data", ".balign 4"]
    named, labels = set(), {"desktop_ram"}
    for name in ["image", *OVERLAYS]:                   # where the data tables hold pointers
        listing = ROOT / f"native/desktop/{name}_map.txt"
        rows = [r.split() for r in listing.read_text().splitlines()] if listing.exists() else []
        named |= {r[1] for r in rows if len(r) > 1}
        labels |= {f"{name}_functions", f"{name}_pointers"}
        table += [f".globl {name}_functions, {name}_pointers", f"{name}_functions:"]
        table += [f".long 0x{r[0]}, {r[1]}" for r in rows if len(r) > 1] + [".long 0, 0", f"{name}_pointers:"]
        table += [f".long 0x{r[0]}" for r in rows if len(r) == 1] + [".long 0"]
    for name in sorted((missing | (named - functions)) - labels):
        m = re.fullmatch(r"(?:D_(?:[a-z]+_)?|FUN_)([0-9A-Fa-f]{6,8})", name)
        address = int(m[1] if m else alias.get(name, "0"), 16)
        if address in at:                               # another name for a function
            stubs.append(f".globl {name}\n{name}: jmp {at[address]}")
        elif address and (m or address >= 0x1D2780) and not name.startswith("FUN_"):
            data.append(f".globl {name}\n.set {name}, desktop_ram + {address:#x}")
        else:
            stubs.append(f'.globl {name}\n{name}: leaq 9f(%rip), %rdi\nsubq $8, %rsp\ncall desktop_missing\n9: .asciz "{name}"')
    for name in [*OVERLAYS, "main", "texts"] if windows else []:            # Linux linkers make these symbols
        for part, kind in ("data", "dw"), ("bss", "bw"):
            for symbol, order in ("start", "a"), ("stop", "z"):
                table += [f'.section {name}_{part[0]}${order},"{kind}"', ".balign 16", f".globl __{symbol}_{name}_{part}",
                          f"__{symbol}_{name}_{part}:", ".zero 16"]
    for name in [] if windows else [*OVERLAYS, "main"]: # some have no variables in C
        table += [f'.section {name}_data,"aw",@progbits', ".balign 8", ".long 0", f'.section {name}_bss,"aw",@nobits', ".balign 8", ".zero 8"]
    if not windows:
        table.append('.section .note.GNU-stack,"",@progbits')
    return "\n".join(data + stubs + table) + "\n", sum("9f" in s for s in stubs)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cc", default=os.getenv("CC", "gcc"))
    parser.add_argument("--list", action="store_true", help="list what the game calls that is still missing")
    parser.add_argument("--check", action="store_true", help="build build/native/herz-check/herz, which reports reads and writes past local arrays")
    parser.add_argument("--windows", action="store_true", help="build build/windows/herz/herz.exe")
    parser.add_argument("--out", type=Path, help="folder for the program and its objects, for tools/release.py")
    parser.add_argument("flags", nargs="*", help="extra compiler flags, after --")
    args = parser.parse_args()
    os.chdir(ROOT)
    global OUT, PC
    checks, windows = [], args.windows
    if windows:
        cc = shutil.which(os.getenv("MINGW_CC", "x86_64-w64-mingw32-clang"))
        if not cc or not os.getenv("SDL3_DIR") or not os.getenv("MINIZ_DIR"):
            parser.error("set MINGW_CC, SDL3_DIR and MINIZ_DIR")
        if args.check:
            parser.error("--check is for Linux")
        sdl, miniz = (Path(os.environ[d]).resolve() for d in ("SDL3_DIR", "MINIZ_DIR"))
        args.cc, clang, OUT = cc, Path(cc).with_name("clang"), ROOT / "build/windows/herz"
    if args.check:
        OUT, PC = ROOT / "build/native/herz-check", [*PC, "check"]
        checks = ["-fsanitize=kernel-address", "-fasan-shadow-offset=0x20000000", "--param=asan-stack=1", "--param=asan-globals=0",
                  "--param=asan-instrumentation-with-call-threshold=0"]
    OUT = args.out.resolve() if args.out else OUT
    (OUT / "game").mkdir(parents=True, exist_ok=True)
    pool = ThreadPoolExecutor(os.cpu_count())
    shared = [p for d in ["include", "src", "native/desktop"] for p in Path(d).rglob("*") if p.suffix in (".h", ".inc") or ".inc." in p.name]
    shared = max(p.stat().st_mtime for p in [*shared, Path("src/hahig/hhtask.c"), Path("tools/gamecc.py"), Path("tools/desktop_game.py"), Path("native/release/VERSION")])
    options = OUT / "options.txt"                       # objects from other options are not reused
    if not options.exists() or options.read_text() != repr((args.cc, args.flags)):
        shared = float("inf")
        options.unlink(missing_ok=True)

    def current(obj, src):
        return obj.exists() and obj.stat().st_mtime > max(shared, Path(src).stat().st_mtime)

    def game(src):
        overlay = src.split("/")[2] if src.startswith("src/prog/") else None
        name = src[:-2].replace("src/", "").replace("native/desktop/", "pc/").replace("/", "_")
        old = CLANG if windows else FLAGS
        flags = old + EXTRA.get(src, []) if src.startswith("src/") else ["-Wall", "-Wno-unused", "-DEVA2_GAME"]
        if src.endswith("tasks.c"):
            flags = old
        obj = OUT / "game" / (name + ".o")
        return obj if current(obj, src) else gamecc.compile_unit(
            clang if windows else args.cc, src, obj, flags + args.flags, windows, overlay=overlay, checks=checks, part=overlay or "main",
            texts=f"{overlay or 'elf'}/{Path(src).stem}" if src.startswith("src/") else None)

    def shaders():              # as numbers for gpu.c
        glslc = shutil.which("glslc") or parser.error("glslc is missing (the shaderc package)")
        made = False
        folder = Path("native/desktop/shaders")
        common = max(p.stat().st_mtime for p in folder.glob("*.glsl"))      # what others include
        for src in (p for p in folder.glob("*") if p.suffix != ".glsl"):
            inc = OUT / f"{src.name}.inc"
            if not current(inc, src) or inc.stat().st_mtime < common:
                subprocess.run([glslc, "-O", "-mfmt=num", src, "-o", inc], check=True)
                made = True
        if made:
            [(OUT / o).unlink(missing_ok=True) for o in ("gpu.o", "light.o")]

    def vertex_programs():      # as C for vu.c
        inc = OUT / "vu_made.inc"
        if not inc.exists() or inc.stat().st_mtime < max(vu_blocks.LIST.stat().st_mtime, Path(vu_blocks.__file__).stat().st_mtime):
            inc.write_text(vu_blocks.source())
            (OUT / "vu.o").unlink(missing_ok=True)

    def pc(name):
        obj = OUT / (name + ".o")
        if current(obj, f"native/desktop/{name}.c"):
            return obj
        command = [args.cc, "-std=gnu11", "-O2", "-g", "-Wall", "-Wextra", "-Wno-unused-parameter", "-Werror",
                   "-Iinclude", "-Inative/desktop", "-I", OUT, "-DEVA2_DESKTOP", "-DEVA2_GAME", f'-DHERZ_VERSION="{VERSION}"', *args.flags,
                   *(["-DEVA2_MINIZ", "-I", sdl / "include", "-I", miniz] if windows else ["-fno-pie"]), f"native/desktop/{name}.c", "-o"]
        if windows:
            subprocess.run([*command, obj.with_suffix(".ll"), "-S", "-emit-llvm"], check=True)
        subprocess.run([*command, obj, "-c"], check=True)
        return obj
    sources = [str(p) for d in ["src", "src/hahig", *(f"src/prog/{o}" for o in OVERLAYS)] for p in sorted(Path(d).glob("*.c"))]
    sources = [s for s in sources if s not in SKIP] + [f"native/desktop/{n}.c" for n in GAME]
    shaders()
    vertex_programs()
    pcs = [pool.submit(pc, n) for n in PC]
    objects = list(pool.map(game, sources))
    pcs = [p.result() for p in pcs]
    options.write_text(repr((args.cc, args.flags)))
    nm = Path(cc).with_name("llvm-nm") if windows else "nm"
    defined, wanted = symbols(nm, objects)
    host, _ = symbols(nm, pcs)
    if windows:
        for name in PC:
            desktop_windows.check_crossings((OUT / f"{name}.ll").read_text(encoding="utf-8"), name, defined, wanted)
    text, stubs = image_source(wanted - defined - host, defined | host, windows)
    listing = OUT / "image.s"
    listing.write_text(text)
    if args.list:
        print(" ".join(re.findall(r"^(\w+): leaq", text, re.M)))
    subprocess.run([args.cc, "-c", listing, "-o", listing.with_suffix(".o")], check=True)
    if windows:
        inflate = OUT / "miniz_tinfl.o"
        subprocess.run([cc, "-O2", "-w", "-I", miniz, "-c", miniz / "miniz_tinfl.c", "-o", inflate], check=True)
        icon = OUT / "icon.o"
        (OUT / "version.h").write_text(f'#define HERZ_VERSION "{VERSION}"\n#define HERZ_NUMBERS {VERSION.replace(".", ",")},0\n')
        subprocess.run([Path(cc).with_name("x86_64-w64-mingw32-windres"), "-I", "native/desktop/icon", "-I", OUT,
                        "native/desktop/icon/herz.rc", icon], check=True)
        pcs += [inflate, icon]
        # below the PS2 device registers at 0x10000000, like the Linux program
        subprocess.run([cc, *args.flags, *pcs, *objects, listing.with_suffix(".o"), "-L", sdl / "lib", "-lSDL3", "-lshell32", "-lwinhttp", "-mwindows",
                        "-Wl,--image-base=0x400000,--disable-dynamicbase", "-o", OUT / "herz.exe"], check=True)
        found = re.search(r"^(\w+) \w platform_hardware_space$", subprocess.run([nm, OUT / "herz.exe"], capture_output=True, text=True, check=True).stdout, re.M)
        space = int(found[1], 16)
        if not (space <= 0x10000000 and space + 0x5000000 >= 0x12010000):       # see platform.c
            raise SystemExit(f"the device registers are not in the program's own space, which begins at {space:#x}")
        shutil.copy2(sdl / "bin/SDL3.dll", OUT)
        print(f"{OUT / 'herz.exe'} ({len(objects)} game files, {stubs} functions missing)")
        return
    libs = subprocess.run(["pkg-config", "--libs", "sdl3"], capture_output=True, text=True, check=True).stdout.split()
    subprocess.run([args.cc, "-no-pie", *args.flags, *pcs, *objects, listing.with_suffix(".o"), *libs, "-lz", "-lm",
                    "-o", OUT / "herz"], check=True)
    print(f"{OUT / 'herz'} ({len(objects)} game files, {stubs} functions missing)")


if __name__ == "__main__":
    try:
        main()
    except subprocess.CalledProcessError as error:
        raise SystemExit(f"{error.cmd[0]} failed")
