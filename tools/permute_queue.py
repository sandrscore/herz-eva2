#!/usr/bin/env python3
"""Set up and run decomp-permuter for many functions; write a summary.

usage: permute_queue.py [--minutes 20] [--jobs 2] [--parallel 5] SRC.c:FUNC ...
Runs `parallel` permuters at once (each with `jobs` threads), each capped at `minutes`.
Summary: build/permuter/queue_summary.txt (base score, best score, best output dir).
"""
import argparse, concurrent.futures as cf, glob, os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ap = argparse.ArgumentParser()
ap.add_argument("--minutes", type=int, default=20); ap.add_argument("--jobs", type=int, default=2)
ap.add_argument("--parallel", type=int, default=5); ap.add_argument("items", nargs="+")
a = ap.parse_args()

def run(item):
    src, fn = item.rsplit(":", 1)
    subprocess.run([sys.executable, f"{ROOT}/tools/permute_setup.py", src, fn], check=True,
                   capture_output=True)
    log = f"{ROOT}/build/permuter/{fn}.log"
    with open(log, "w") as f:
        subprocess.run(["timeout", str(a.minutes * 60), f"{ROOT}/tools/permute.sh", fn,
                        "--stop-on-zero", f"-j{a.jobs}"], stdout=f, stderr=subprocess.STDOUT)
    text = open(log).read()
    base = re.search(r"base score = (\d+)", text)
    bests = [int(x) for x in re.findall(r"new best score! \((\d+)", text)]
    outs = sorted(glob.glob(f"{ROOT}/build/permuter/{fn}/output-*"), key=lambda p: int(p.split("-")[-2]))
    return fn, base.group(1) if base else "?", min(bests) if bests else None, outs[0] if outs else ""

with cf.ThreadPoolExecutor(a.parallel) as ex:
    results = list(ex.map(run, a.items))
with open(f"{ROOT}/build/permuter/queue_summary.txt", "w") as f:
    for fn, base, best, out in results:
        line = f"{fn:24} base={base:>6} best={best if best is not None else '-':>6} {os.path.relpath(out, ROOT) if out else ''}"
        print(line); f.write(line + "\n")
