#!/usr/bin/env python3
"""Greedy compiler-flag search: add -fno-X / -mno-X flags that reduce total diff.

usage: flagsearch.py --cc ee-gcc3.2-030926 --base "-O2 -G0" FILE:FUNC [FILE:FUNC ...]
"""
import argparse, os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

CANDIDATES = """-fno-cprop-registers -fno-defer-pop -fno-optimize-sibling-calls -fno-cse-follow-jumps
-fno-cse-skip-blocks -fno-expensive-optimizations -fno-thread-jumps -fno-strength-reduce -fno-peephole
-fno-force-mem -fno-function-cse -fno-caller-saves -fno-gcse -fno-gcse-lm -fno-gcse-sm
-fno-rerun-cse-after-loop -fno-rerun-loop-opt -fno-delete-null-pointer-checks -fno-schedule-insns
-fno-schedule-insns2 -fno-sched-interblock -fno-sched-spec -fno-branch-count-reg -fno-reorder-blocks
-fno-regmove -fno-optimize-register-move -fno-strict-aliasing -fno-merge-constants -fno-peephole2
-fno-guess-branch-probability -fno-live-range -fno-delay-postincrement -mno-split-addresses
-fno-gcse-libcall -fno-if-conversion -fno-if-conversion2 -fno-crossjumping -fno-loop-optimize
-fno-delayed-branch -fforce-addr -fno-align-functions -fno-align-jumps -fno-align-loops""".split()


def score(cc, flags, targets):
    tot = 0
    for t in targets:
        src, fn = t.rsplit(":", 1)
        r = subprocess.run([sys.executable, os.path.join(ROOT, "tools/match.py"), src, fn,
                            "--cc", cc, "--flags", flags], capture_output=True, text=True)
        m = re.search(r"diff=(\d+)", r.stdout)
        if not m:
            return None
        tot += int(m.group(1))
        sz = re.search(r"\((\d+) insns\)", r.stdout)
    return tot


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--cc", required=True)
    ap.add_argument("--base", default="-O2 -G0")
    ap.add_argument("targets", nargs="+")
    a = ap.parse_args()
    cur = a.base
    best = score(a.cc, cur, a.targets)
    print(f"base {best}: {cur}", flush=True)
    improved = True
    while improved and best:
        improved = False
        results = []
        for c in CANDIDATES:
            if c in cur:
                continue
            s = score(a.cc, f"{cur} {c}", a.targets)
            if s is not None:
                results.append((s, c))
        results.sort()
        if results and results[0][0] < best:
            best, flag = results[0]
            cur = f"{cur} {flag}"
            improved = True
            print(f"  -> {best}: {cur}   (runners-up: {results[1:4]})", flush=True)
    print(f"final {best}: {cur}")


if __name__ == "__main__":
    main()
