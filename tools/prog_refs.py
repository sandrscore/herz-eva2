#!/usr/bin/env python3
"""List an overlay's functions with the data they use, to find unit boundaries.

usage: prog_refs.py NAME [START [END]]     needs tools/prog_split.py NAME first

Columns: address, instructions, internal callees, then .data, .rodata and .bss references.
A dashed line marks the first use of a later header string block (one per unit).
"""
import glob, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from prog_split import BASE, MARKER, ROOT, Layout

os.chdir(ROOT)
lay = Layout(sys.argv[1])
lo, hi = (int(x, 16) for x in (sys.argv[2:] + ["1f00000", "2000000"][len(sys.argv) - 2:]))
blocks, at = [], lay.rodata - BASE
while (at := lay.raw.find(MARKER, at)) >= 0:
    blocks.append(BASE + at)
    at += 1
funcs = {}
for path in glob.glob(f"build/prog/scan/{lay.name}/**/*.s", recursive=True):
    if "/data/" in path:
        continue
    text = open(path, encoding="utf-8").read()
    for part in re.split(r"^glabel ", text, flags=re.M)[1:]:
        addrs = re.findall(r"^\s*/\* [0-9A-F]+ ([0-9A-F]{8}) ", part, re.M)
        if addrs:
            funcs[int(addrs[0], 16)] = (part.split()[0], len(addrs), part)
last = 0
for a in sorted(funcs):
    name, n, part = funcs[a]
    refs = sorted({int(x, 16) for x in re.findall(r"%(?:hi|lo)\((?:jtbl|D)_(?:\w+?_)?(01[EF][0-9A-F]{5})", part)})
    calls = sorted(set(re.findall(rf"jal\s+func_{lay.name}_01F(\w+)", part)))
    ptrs = sorted(set(re.findall(rf"%lo\(func_{lay.name}_01F(\w+)", part)))
    data = [r for r in refs if lay.data <= r < lay.rodata]
    ro = [r for r in refs if lay.rodata <= r < lay.bss]
    bss = [r for r in refs if r >= lay.bss]
    unit = max((i for i, b in enumerate(blocks) for r in ro if b <= r), default=0)
    if unit > last:
        print(f"---- rodata {blocks[unit]:x}")
        last = unit
    if lo <= a < hi:
        f = lambda t, l: f" {t}:" + ",".join(f"{x - BASE:x}" for x in l) if l else ""
        print(f"{a:x} {n:4}{f('d', data)}{f('ro', ro)}{f('bss', bss)}" + (" calls:" + ",".join(calls) if calls else "")
              + (" ptr:" + ",".join(ptrs) if ptrs else ""))
