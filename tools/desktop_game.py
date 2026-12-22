#!/usr/bin/env python3
"""Build the desktop game: the engine and TITLE from src/, with PC parts from native/desktop.

Run in the build container for Linux. The game's data tables are not in the
program. They come from the player's SLPS_252.99 at start-up, into a block with
the PS2's memory layout. This script points the source's D_ symbols into it."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import re
import subprocess

import gamecc

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "build/native/eva2"
# The old C has many harmless warnings. gnu89 matches how ee-gcc read it.
FLAGS = ["-w", "-std=gnu89", "-fpermissive", "-DEVA2_GAME"]
# Assertion failures stop the program instead of showing the game's own screen.
EXTRA = {"src/debug.c": ["-Dfunc_001051D0=game_error_screen"],
         "src/hahig/hhdrawlk.c": ["-Dfunc_00134B58=game_assert_screen"]}
SKIP = {"src/crt0.c", "src/hahig/hhtask.c"}         # tasks.c includes hhtask.c
OVERLAYS = ["title"]
GAME = ["gamelib", "libc", "kernel", "vector", "hig", "tasks"]
PC = ["platform", "game", "input", "disc", "card", "render", "vu", "gs", "sound"]


def symbols(nm, objects):
    defined, wanted = set(), set()
    for line in subprocess.run([nm, *objects], capture_output=True, text=True, check=True).stdout.splitlines():
        if (f := line.split()) and len(f) >= 2 and not line.endswith(":"):
            (wanted if f[-2] == "U" else defined if f[-2].isupper() else set()).add(f[-1])
    return defined, wanted


def image_source(missing, functions):
    """Assembly for the memory block, its symbols, the pointer list, and stubs
    that stop with their name for whatever the game still lacks."""
    alias = {}
    for name in ["config/symbol_addrs.txt", "config/undefined_syms.txt", *(f"config/prog/{o}_syms.txt" for o in OVERLAYS)]:
        alias.update(re.findall(r"^(\w+)\s*=\s*0x(\w+);", (ROOT / name).read_text(), re.M))
    at = {int(a, 16): n for n, a in alias.items() if n in functions}
    at.update({int(n[5:], 16): n for n in functions if re.fullmatch("func_[0-9A-F]{8}", n)})
    data = [".bss", ".balign 0x100000", ".globl desktop_ram", "desktop_ram: .zero 0x2000000"]
    stubs, table = [".text"], [".data", ".balign 4", ".globl desktop_functions, desktop_pointers", "desktop_functions:"]
    rows = [r.split() for r in (ROOT / "native/desktop/image_map.txt").read_text().splitlines()]
    named = {r[1] for r in rows if len(r) > 1}
    for row in rows:
        if len(row) > 1:
            table.append(f".long 0x{row[0]}, {row[1]}")
    table += [".long 0, 0", "desktop_pointers:"]
    table += [".long " + ", ".join("0x" + r[0] for r in rows if len(r) == 1), ".long 0"]
    for name in sorted((missing | (named - functions)) - {"desktop_ram", "desktop_functions", "desktop_pointers"}):
        m = re.fullmatch(r"(?:D_(?:[a-z]+_)?|FUN_)([0-9A-Fa-f]{6,8})", name)
        address = int(m[1] if m else alias.get(name, "0"), 16)
        if address in at:                               # another name for a function
            stubs.append(f".globl {name}\n{name}: jmp {at[address]}")
        elif address and (m or address >= 0x1D2780) and not name.startswith("FUN_"):
            data.append(f".globl {name}\n.set {name}, desktop_ram + {address:#x}")
        else:
            stubs.append(f'.globl {name}\n{name}: leaq 9f(%rip), %rdi\nsubq $8, %rsp\ncall desktop_missing\n9: .asciz "{name}"')
    return "\n".join(data + stubs + table) + "\n", sum("9f" in s for s in stubs)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cc", default=os.getenv("CC", "gcc"))
    parser.add_argument("--list", action="store_true", help="list what the game calls that is still missing")
    parser.add_argument("flags", nargs="*", help="extra compiler flags, after --")
    args = parser.parse_args()
    os.chdir(ROOT)
    (OUT / "game").mkdir(parents=True, exist_ok=True)
    pool = ThreadPoolExecutor(os.cpu_count())

    def game(src):
        overlay = src.split("/")[2] if src.startswith("src/prog/") else None
        name = src[:-2].replace("src/", "").replace("native/desktop/", "pc/").replace("/", "_")
        flags = FLAGS + EXTRA.get(src, []) if src.startswith("src/") else ["-Wall", "-Wno-unused", "-DEVA2_GAME"]
        if src.endswith("tasks.c"):
            flags = FLAGS
        return gamecc.compile_unit(args.cc, src, OUT / "game" / (name + ".o"), flags + args.flags, overlay=overlay)

    def pc(name):
        obj = OUT / (name + ".o")
        subprocess.run([args.cc, "-std=gnu11", "-O2", "-g", "-fno-pie", "-Wall", "-Wextra", "-Wno-unused-parameter", "-Werror",
                        "-Iinclude", "-Inative/desktop", "-DEVA2_DESKTOP", "-DEVA2_GAME", *args.flags,
                        "-c", f"native/desktop/{name}.c", "-o", obj], check=True)
        return obj
    sources = [str(p) for d in ["src", "src/hahig", *(f"src/prog/{o}" for o in OVERLAYS)] for p in sorted(Path(d).glob("*.c"))]
    sources = [s for s in sources if s not in SKIP] + [f"native/desktop/{n}.c" for n in GAME]
    pcs = [pool.submit(pc, n) for n in PC]
    objects = list(pool.map(game, sources))
    pcs = [p.result() for p in pcs]
    nm = "nm"
    defined, wanted = symbols(nm, objects)
    host, _ = symbols(nm, pcs)
    text, stubs = image_source(wanted - defined - host, defined | host)
    listing = OUT / "image.s"
    listing.write_text(text)
    if args.list:
        print(" ".join(re.findall(r"^(\w+): leaq", text, re.M)))
    subprocess.run([args.cc, "-c", listing, "-o", listing.with_suffix(".o")], check=True)
    libs = subprocess.run(["pkg-config", "--libs", "sdl3"], capture_output=True, text=True, check=True).stdout.split()
    subprocess.run([args.cc, "-no-pie", *args.flags, *pcs, *objects, listing.with_suffix(".o"), *libs, "-lm",
                    "-o", OUT / "eva2"], check=True)
    print(f"{OUT / 'eva2'} ({len(objects)} game files, {stubs} functions missing)")


if __name__ == "__main__":
    try:
        main()
    except subprocess.CalledProcessError as error:
        raise SystemExit(f"{error.cmd[0]} failed")
