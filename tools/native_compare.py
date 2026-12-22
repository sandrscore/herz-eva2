#!/usr/bin/env python3
"""Compare native game functions with their recompiled versions on a captured RAM image.

Run inside the ps2dev container after tools/native_build.py:
    python3 tools/native_compare.py --ram RDRAM.bin [--functions NAME,...] [--cases 12]

Links native/tests/compare.cpp with the generated code and runtime of an existing PS2Recomp
build, which is only read. Writes build/native/compare.tsv and prints a summary.
"""
import argparse
import collections
import gzip
import os
from pathlib import Path
import re
import shlex
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "build/native"
COLUMNS = "guest name signature cases equal unusable returned assert system fault hang missing wild error first".split()


def build(port):
    lib = port / "ps2xRuntime"
    flags = (lib / "CMakeFiles/ps2EntryRunner.dir/flags.make").read_text()
    take = lambda key: shlex.split(re.search(rf"^{key} = ?(.*)$", flags, re.M)[1])
    compile_flags = take("CXX_DEFINES") + take("CXX_INCLUDES") + take("CXX_FLAGS")
    link = shlex.split((lib / "CMakeFiles/ps2EntryRunner.dir/link.txt").read_text())
    objects = [a for a in link if a.endswith(".o")]
    main = next(o for o in reversed(objects) if re.search(
        r" T main$", subprocess.run(["nm", "-g", o], cwd=lib, capture_output=True, text=True).stdout, re.M))
    runner = OUT / "obj/runner_without_main.o"
    subprocess.run(["objcopy", "--redefine-sym", "main=unused_runner_main", str(lib / main), str(runner)], check=True)
    own = []
    for src in ("native/tests/compare.cpp", "native/runtime/bridge.cpp", "native/runtime/arithmetic.cpp",
                "native/runtime/switch.S"):
        obj = OUT / "obj" / (Path(src).stem + ".host.o")
        extra = compile_flags + ["-Wno-unused-variable"] if src.endswith(".cpp") else []
        done = subprocess.run(["c++", "-Wall", *extra, "-c", str(ROOT / src), "-o", str(obj)], cwd=lib)
        if done.returncode:
            sys.exit(f"cannot compile {src}")
        own.append(str(obj))
    args = [str(runner) if a == main else a for a in link]
    args[args.index("-o") + 1] = str(OUT / "compare")
    # The recorded command also writes a dependency file into the PS2Recomp build.
    args = [a for a in args if "--dependency-file" not in a]
    for i, a in enumerate(args):    # a library updated since that build
        if re.search(r"\.so\.[\d.]+$", a) and not os.path.exists(a):
            args[i] = re.sub(r"\.so\..*", ".so", a)
    first = args.index(next(a for a in args if a.endswith(".o")))
    if subprocess.run(args[:first] + own + args[first:], cwd=lib).returncode:
        sys.exit("link failed")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--port-build", type=Path, default=ROOT.parent / "PS2Recomp/out/claude-vulkan-01")
    ap.add_argument("--ram", type=Path, required=True, help="32 MB guest RAM image, optionally .gz")
    ap.add_argument("--functions", default="")
    ap.add_argument("--cases", default="12")
    ap.add_argument("--jobs", type=int, default=os.cpu_count())
    ap.add_argument("--show", default="12", help="changed bytes to list per function")
    ap.add_argument("--native", help="comma-separated functions to run natively (default: all)")
    ap.add_argument("--packets", action="store_true",
                    help="compare DMA, model and particle writers on fixed packet fixtures")
    ap.add_argument("--archive-ids", action="store_true",
                    help="test texture and object lookup using IDs from mounted archives in the RAM image")
    ap.add_argument("--extreme", action="store_true", help="generate floats with exponent 255 too, which x86 calls NaN or infinity")
    ap.add_argument("--all", action="store_true", help="also print equal cases to the worker logs")
    ap.add_argument("--bisect", action="store_true", help="name the native function behind each difference")
    ap.add_argument("--overlay", help="test this mode overlay's functions (title); the RAM image must have it loaded")
    ap.add_argument("--module", type=Path, default=OUT, help="directory with the modules to test (default: %(default)s)")
    ap.add_argument("--tag", default="", help="suffix for the output files, so that runs can share a build and run in parallel")
    ap.add_argument("--no-build", action="store_true")
    args = ap.parse_args()
    if args.packets:
        if args.functions or args.extreme or args.archive_ids or args.native:
            ap.error("--packets selects its own functions, native set and arguments")
        args.functions = ("func_001099D8,hh_model_mesh_block_packet_create,hh_model_mesh_packet_create,"
                          "func_00139280,hh_particle_line_packet_create,hh_particle_mesh_packet_create")
    if args.archive_ids:
        if args.functions or args.extreme:
            ap.error("--archive-ids selects its own functions and arguments")
        args.functions = "func_00130A98,hhObjectGetByID"
    if not args.no_build:
        build(args.port_build.resolve())
    ram = args.ram.resolve()
    if ram.suffix == ".gz":
        data = gzip.decompress(ram.read_bytes())
        ram = OUT / f"ram{args.tag}.bin"
        ram.write_bytes(data)
    work = OUT / f"work{args.tag}"
    module = args.module.resolve()
    work.mkdir(exist_ok=True)
    jobs = 1 if args.functions else args.jobs
    procs = []
    for n in range(jobs):
        (work / f"{n}.tsv").unlink(missing_ok=True)
        log = open(work / f"{n}.log", "w")
        procs.append(subprocess.Popen(
            [str(OUT / "compare"), "--ram", str(ram), "--elf", str(module / "game.elf"), "--table", str(module / "game.tsv"),
             *(["--overlay", str(module / f"{args.overlay}.elf"), "--overlay-table", str(module / f"{args.overlay}.tsv")] if args.overlay else []),
             *(["--packets", "1"] if args.packets else []),
             *(["--archive-ids", "1"] if args.archive_ids else []),
             "--report", str(work / f"{n}.tsv"), "--cases", args.cases, "--show", args.show, *(["--all", "1"] if args.all else []), *(["--extreme", "1"] if args.extreme else []), *(["--native", args.native] if args.native else []), *(["--bisect", "1"] if args.bisect else []), "--shard", f"{n}/{jobs}",
             *(["--functions", args.functions] if args.functions else [])], cwd=work, stdout=log, stderr=log))
    bad = [n for n, p in enumerate(procs) if p.wait()]
    rows = [line.split("\t") for n in range(jobs) for line in (work / f"{n}.tsv").read_text().splitlines()]
    rows = [r for r in rows if len(r) == len(COLUMNS)]
    rows.sort(key=lambda r: int(r[0], 16))
    with open(OUT / ("compare" + (f"-{args.overlay}" if args.overlay else "") + args.tag + ".tsv"), "w") as f:
        print(*COLUMNS, sep="\t", file=f)
        for r in rows:
            print(*r, sep="\t", file=f)
    total = collections.Counter()
    for r in rows:
        for key, value in zip(COLUMNS[3:14], r[3:14]):
            total[key] += int(value)
        tested = int(r[3]) - int(r[5])
        total["functions"] += 1
        total["functions equal"] += bool(tested) and int(r[4]) == tested
        total["functions that returned"] += int(r[6]) > 0
        total["functions equal that returned"] += int(r[6]) > 0 and int(r[4]) == tested
        if args.functions:
            print(*r, sep="\t")
    print(dict(total))
    for n in bad:
        print(f"worker {n} failed with {procs[n].returncode}:", (work / f"{n}.log").read_text()[-500:])
    if args.archive_ids and (len(rows) != 2 or any(int(r[3]) == 0 for r in rows)):
        sys.exit("missing object or texture cases, check the RAM image and worker logs")
    if args.packets:
        expected = {name: 6 for name in args.functions.split(",")}
        expected["func_001099D8"] = 1
        if ({r[1]: int(r[3]) for r in rows} != expected
                or any(r[3] != r[4] or r[3] != r[6] for r in rows)):
            sys.exit("missing, unequal or non-returning packet cases")
    return bool(bad)


if __name__ == "__main__":
    sys.exit(main())
