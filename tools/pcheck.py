#!/usr/bin/env python3
"""Show where a built overlay first differs from the original, by function or data symbol.

usage: pcheck.py NAME
"""
import bisect, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from prog_split import BASE, ROOT, Layout

name = sys.argv[1]
raw = Layout(name).raw
built = open(f"{ROOT}/build/prog/{name}.bin", "rb").read()
syms = sorted((int(m[1], 16), m[2]) for m in re.finditer(
    r"^\s+0x0*(1f[0-9a-f]{5})\s+([A-Za-z_]\w*)\s*$", open(f"{ROOT}/build/prog/{name}.map").read(), re.M))
addrs = [a for a, _ in syms]
seen = {}
for i in range(0, min(len(raw), len(built)), 4):
    if raw[i:i + 4] != built[i:i + 4]:
        k = bisect.bisect(addrs, BASE + i) - 1
        seen.setdefault(syms[k][1] if k >= 0 else "?", []).append(BASE + i)
for s, at in list(seen.items())[:25]:
    a = at[0] - BASE
    print(f"{at[0]:x} {s:32} {len(at):5} words  {raw[a:a+4][::-1].hex()} {built[a:a+4][::-1].hex()}")
print(len(seen), "symbols differ")
