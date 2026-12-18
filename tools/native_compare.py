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
LIBRARY = 0x18A000
COLUMNS = "guest name signature cases equal unusable returned assert system fault hang missing wild error first".split()


def corrected_functions(port):
    """Write correct copies of the generated functions that PS2Recomp translates wrongly:
    LWU zero-extends, and branches on a sign test all 64 bits. The second breaks the SDK's
    double subtraction, and with it pow()."""
    home = re.search(r"^CMAKE_HOME_DIRECTORY:\w+=(.*)$", (port / "CMakeCache.txt").read_text(), re.M)[1]
    lwu = r"// 0x[\da-f]+: 0x[\da-f]+  lwu "
    out, table = [], []
    for path in sorted((Path(home) / "ps2xRuntime/src/runner").glob("*.cpp")):
        if path.name.startswith("eva2_") or "_0x" not in path.name:
            continue
        text = path.read_text()
        uses = len(re.findall(lwu, text))
        text, loads = re.subn(rf"({lwu}[^\n]*\n[^\n]*\n\s*)SET_GPR_U32\(ctx, (\d+), (.*)\);",
                              r"\1SET_GPR_U64(ctx, \2, uint64_t{static_cast<uint32_t>(\3)});", text)
        if loads != uses:
            sys.exit(f"unexpected LWU translation in {path}")
        branches = 0
        if int(path.stem.rsplit("_", 1)[1], 16) >= LIBRARY:     # the game itself only tests 32-bit values
            text, branches = re.subn(r"(branch_taken_\w+ = \()GPR_S32(\(ctx, \d+\) [<>]=? 0\))", r"\1GPR_S64\2", text)
        if loads or branches:
            out.append(re.sub(r"\b%s\b" % path.stem, "corrected_" + path.stem, text))
            table.append(f"    {{{path.stem.rsplit('_', 1)[1]}, {path.stem}, corrected_{path.stem}}},")
    print(f"{len(table)} recompiled functions corrected")
    text = "\n".join(out) + """
struct Corrected { uint32_t address; void (*original)(uint8_t *, R5900Context *, PS2Runtime *), (*function)(uint8_t *, R5900Context *, PS2Runtime *); };
extern const Corrected kCorrected[] = {
""" + "\n".join(table) + "\n    {0, nullptr, nullptr}};\n"
    if not (OUT / "corrected.cpp").exists() or (OUT / "corrected.cpp").read_text() != text:
        (OUT / "corrected.cpp").write_text(text)


def build(port):
    corrected_functions(port)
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
                "build/native/corrected.cpp",
                "native/runtime/switch.S"):
        obj = OUT / "obj" / (Path(src).stem + ".host.o")
        if src == "build/native/corrected.cpp" and obj.exists() and obj.stat().st_mtime > (ROOT / src).stat().st_mtime:
            own.append(str(obj))        # slow to compile
            continue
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
    ap.add_argument("--all", action="store_true", help="also print equal cases to the worker logs")
    ap.add_argument("--bisect", action="store_true", help="name the native function behind each difference")
    ap.add_argument("--no-build", action="store_true")
    args = ap.parse_args()
    if not args.no_build:
        build(args.port_build.resolve())
    ram = args.ram.resolve()
    if ram.suffix == ".gz":
        data = gzip.decompress(ram.read_bytes())
        ram = OUT / "ram.bin"
        ram.write_bytes(data)
    work = OUT / "work"
    work.mkdir(exist_ok=True)
    jobs = 1 if args.functions else args.jobs
    procs = []
    for n in range(jobs):
        (work / f"{n}.tsv").unlink(missing_ok=True)
        log = open(work / f"{n}.log", "w")
        procs.append(subprocess.Popen(
            [str(OUT / "compare"), "--ram", str(ram), "--elf", str(OUT / "game.elf"), "--table", str(OUT / "game.tsv"),
             "--report", str(work / f"{n}.tsv"), "--cases", args.cases, "--show", args.show, *(["--all", "1"] if args.all else []), *(["--native", args.native] if args.native else []), *(["--bisect", "1"] if args.bisect else []), "--shard", f"{n}/{jobs}",
             *(["--functions", args.functions] if args.functions else [])], cwd=work, stdout=log, stderr=log))
    bad = [n for n, p in enumerate(procs) if p.wait()]
    rows = [line.split("\t") for n in range(jobs) for line in (work / f"{n}.tsv").read_text().splitlines()]
    rows = [r for r in rows if len(r) == len(COLUMNS)]
    rows.sort(key=lambda r: int(r[0], 16))
    with open(OUT / "compare.tsv", "w") as f:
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
    return bool(bad)


if __name__ == "__main__":
    sys.exit(main())
