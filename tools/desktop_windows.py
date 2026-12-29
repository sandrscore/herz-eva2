#!/usr/bin/env python3
"""Build the 64-bit Windows programs with LLVM-MinGW, SDL3 and miniz.

See native/desktop/platform.h for the two sides of the program."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import re
import shutil
import subprocess

import gamecc

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "build/windows"
QUIET = ["-Wno-unused", "-Wno-implicit-int", "-Wno-return-type", "-Wno-int-to-pointer-cast"]
NO_ASM = ["-D__asm__(...)="]
BROWSER = ["-DEVA2_BROWSER"]    # the save browser's stand-ins for the main loop and the mode loop
# Game files with their flags and the functions other files need. The rest is
# dropped, because much of it touches PS2 hardware (gamecc.keep_only).
GAME = {
    "native/desktop/gamelib.c": ([], None),
    "native/desktop/tasks.c": (QUIET, None),
    "native/desktop/menu.c": (QUIET, "desktop_menu_open desktop_menu_row desktop_menu_label desktop_menu_reset desktop_choose_slot"),
    "native/desktop/clock.c": (QUIET, "func_0015ABE8 func_0015AC18 func_0015AA50 func_0015AAD0 func_0015AAF0 func_0015ABA0 func_0015B198 func_0015B208"),
    "src/cpmoney.c": (QUIET, None),
    "src/pad.c": (QUIET, None),
    "src/gmmain.c": (QUIET + BROWSER, "func_0015C348 func_0015C5D0 func_0015C590 func_0015C5A0 func_0015C8A0 func_0015CAD8 func_0015CAE8 func_0015CAF8"),
    "src/saveload.c": (QUIET + BROWSER + NO_ASM, "func_0017E950 func_0017F688 func_0017C780 func_0017C800"),
    "src/cdfile.c": (QUIET + BROWSER + NO_ASM, "func_00106950 func_00106BD0"),
    "src/debug.c": (QUIET + ["-Dfunc_001051D0=game_error_screen"], "func_00105868 func_00105C28"),
    "src/hahig/hhdprint.c": (QUIET, "func_00113A60 func_001139F8"),
    "src/hahig/hhlight.c": (QUIET, "func_001187D0 func_00118870 func_00118930"),
    "native/tests/pointer_game.c": (QUIET + ["-Wno-format", "-Wno-tautological-compare", "-Wno-pointer-sign", "-Wno-pointer-bool-conversion"],
                                    "heap_layout heap_compaction data_pointers hhTaskTrans func_00119E48"),
}
# The scheduler test needs only the controller wait from gmmain.c.
PAD_WAIT = "func_0015C5D0"


def run(*cmd):
    subprocess.run([str(c) for c in cmd], cwd=ROOT, check=True)


def symbols(nm, obj):
    defined, wanted = set(), set()
    for line in subprocess.run([nm, obj], capture_output=True, text=True, check=True).stdout.splitlines():
        kind, name = line.split()[-2:]
        (wanted if kind == "U" else defined if kind.isupper() else set()).add(name)
    return defined, wanted


def check_crossings(listing, src, defined, wanted):
    """A function called from the other side without CROSS would corrupt memory."""
    bad = []
    for line in listing.splitlines():
        m = re.match(r"(define|declare) .*?@([\w.$]+)\(", line)
        if m and m[2] in (wanted if m[1] == "define" else defined) and "x86_64_sysvcc" not in line:
            bad.append(m[2])
    if bad:
        raise SystemExit(f"{src}: mark CROSS (platform.h): {', '.join(sorted(bad))}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cc", default=os.getenv("MINGW_CC", "x86_64-w64-mingw32-clang"))
    parser.add_argument("--sdl", type=Path, default=os.getenv("SDL3_DIR"))
    parser.add_argument("--miniz", type=Path, default=os.getenv("MINIZ_DIR"))
    args = parser.parse_args()
    if not args.sdl or not args.miniz:
        parser.error("provide --sdl and --miniz or set SDL3_DIR and MINIZ_DIR")
    os.chdir(ROOT)
    cc = shutil.which(args.cc)
    if not cc:
        parser.error(f"compiler not found: {args.cc}")
    clang, nm = Path(cc).with_name("clang"), Path(cc).with_name("llvm-nm")
    sdl, mini = args.sdl.resolve(), args.miniz.resolve()
    (OUT / "game").mkdir(parents=True, exist_ok=True)
    pool = ThreadPoolExecutor(8)

    def game(src, flags, exports, name=None):
        return gamecc.compile_unit(clang, src, OUT / "game" / ((name or Path(src).stem) + ".o"),
                                   ["-Wall", "-Werror", *flags], True, exports and exports.split())
    jobs = {Path(src).stem: pool.submit(game, src, flags, names) for src, (flags, names) in GAME.items()}
    jobs["pad_wait"] = pool.submit(game, "src/gmmain.c", QUIET + BROWSER, PAD_WAIT, "pad_wait")
    game_objects = {name: job.result() for name, job in jobs.items()}
    tables = [symbols(nm, obj) for obj in game_objects.values()]
    defined, wanted = (set().union(*(t[i] for t in tables)) for i in (0, 1))

    flags = ["-std=gnu11", "-O2", "-g", "-Wall", "-Wextra", "-Wno-unused-parameter", "-Werror",
             "-Iinclude", "-Inative/desktop", "-DEVA2_DESKTOP", "-DEVA2_MINIZ", "-I", sdl / "include", "-I", mini]

    def pc(src):
        obj = OUT / (Path(src).stem + ("_test.o" if "tests" in str(src) else ".o"))
        listing = obj.with_suffix(".ll")
        run(cc, *flags, "-S", "-emit-llvm", src, "-o", listing)
        check_crossings(listing.read_text(encoding="utf-8"), src, defined, wanted)
        run(cc, *flags, "-c", src, "-o", obj)
        return obj

    def tinfl():
        run(cc, "-O2", "-w", "-I", mini, "-c", mini / "miniz_tinfl.c", "-o", OUT / "miniz_tinfl.o")
        return OUT / "miniz_tinfl.o"
    sources = ["platform", "keep", "input", "options", "pointer", "prompts", "symbols", "session", "archive", "inflate", "main", "monitor", "card"]
    tests = ["cpmoney", "tasks", "input", "session", "archive", "pointers", "card"]
    pcs = {n: pool.submit(pc, f"native/desktop/{n}.c") for n in sources}
    checks = {n: pool.submit(pc, f"native/tests/{n}.c") for n in tests}
    inflate = pool.submit(tinfl)

    def link(name, main_object, units, *others):
        # Game code holds the program's own addresses in 4 bytes.
        game = [game_objects[u] for u in ["gamelib", *units.split()]]
        objects = [main_object.result(), pcs["platform"].result(), pcs["keep"].result(), *game, *others]
        # Game code must not reach a library: it has no CROSS and 8-byte pointers.
        missing = set().union(*(symbols(nm, o)[1] for o in game)) - set().union(*(symbols(nm, o)[0] for o in objects))
        if missing:
            raise SystemExit(f"{name}: game code needs {', '.join(sorted(missing))}")
        run(cc, *objects, "-L", sdl / "lib", "-lSDL3", "-Wl,--image-base=0x10000000,--disable-dynamicbase",
            "-o", OUT / f"{name}.exe")
    pad = "tasks menu pad debug"
    session = pad + " gmmain cdfile clock saveload"
    archive = [pcs["archive"].result(), pcs["inflate"].result(), inflate.result()]
    keys = [pcs[n].result() for n in ("input", "options", "pointer", "prompts", "symbols")]
    links = [
        ("test-money", checks["cpmoney"], "cpmoney"),
        ("test-tasks", checks["tasks"], "tasks pad_wait"),
        ("test-input", checks["input"], pad + " pad_wait", *keys),
        ("test-session", checks["session"], session, *keys, pcs["session"].result()),
        ("test-archive", checks["archive"], "hhdprint", *archive),
        ("test-card", checks["card"], "", pcs["card"].result()),
        ("input-monitor", pcs["monitor"], pad + " pad_wait", *keys),
        ("eva2-desktop", pcs["main"], session + " hhdprint", *keys, pcs["session"].result(), *archive),
    ]
    # Needs the local game image and the split assembly.
    if (ROOT / "asm/data/cod/data.data.s").exists():
        data = OUT / "pointer_data.s"
        with data.open("w") as f:
            subprocess.run(["python3", "native/tests/pointer_data.py"], stdout=f, check=True)
        run(cc, "-c", data, "-o", data.with_suffix(".o"))
        links.append(("test-pointers", checks["pointers"], "pointer_game hhlight", data.with_suffix(".o")))
    for job in [pool.submit(link, *entry) for entry in links]:
        job.result()
    shutil.copy2(sdl / "bin/SDL3.dll", OUT)
    print(OUT / "eva2-desktop.exe")


if __name__ == "__main__":
    main()
