#!/usr/bin/env python3
"""Match status of every function defined in C in one source file.

usage: batch_match.py src/FILE.c [--cc CC]   (default: the unit's compiler, as match.py)
"""
import argparse, os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ap = argparse.ArgumentParser(); ap.add_argument("src"); ap.add_argument("--cc", default=None)
a = ap.parse_args()
src = open(a.src, encoding="utf-8").read()
names = []
# The parameter list may span lines but not cross a brace, or a definition after an empty
# function body would be swallowed; an empty body may close the definition line.
for m in re.finditer(r"^[A-Za-z_][^;\n{]*?\b(\w+)\s*\([^;{}]*(\{\s*\}[ \t]*)?$", src, re.M):
    n = m.group(1)
    if re.search(r"_[0-9A-F]{8}$", n) or re.match(r"(hh|hh_|func_)", n):
        if n not in names:
            names.append(n)
counts = {}
for n in names:
    r = subprocess.run([sys.executable, f"{ROOT}/tools/match.py", a.src, n]
                       + (["--cc", a.cc] if a.cc else []),
                       capture_output=True, text=True)
    line = next((l for l in r.stdout.splitlines() if l.startswith(("MATCH", "SHAPE", "DIFF"))), "")
    st = line.split()[0] if line else "ERROR"
    counts[st] = counts.get(st, 0) + 1
    m = re.search(r"diff=(\d+)", line)
    print(f"{st:13} {n:36} {('diff=' + m.group(1)) if m and st != 'MATCH' else ''}")
print("summary:", counts)
