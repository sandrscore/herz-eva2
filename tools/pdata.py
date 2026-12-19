#!/usr/bin/env python3
"""Dump an overlay's data words, pointers resolved to strings or functions.

usage: pdata.py NAME START-END [-f|-h|-b]     words by default; -f floats, -h halfwords, -b bytes
"""
import os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pasm
from prog_split import BASE, Layout
fmt = {"-f": ("f", 4), "-h": ("h", 2), "-b": ("B", 1)}.get(sys.argv[-1], ("I", 4))
lay = Layout(sys.argv[1])
lo, hi = (int(x, 16) for x in sys.argv[2].split("-"))
out, last = [], lo
for a in range(lo, hi, fmt[1]):
    if a + fmt[1] > BASE + len(lay.raw):
        break
    v = struct.unpack_from("<" + fmt[0], lay.raw, a - BASE)[0]
    if fmt[0] == "I" and lay.rodata <= v < lay.bss:
        s = pasm.literal(lay.raw, v)
    elif fmt[0] == "I" and BASE <= v < lay.reginfo:
        s = f"func_{v & 0xFFFFF:05X}"
    elif fmt[0] == "f":
        s = f"{v:.7g}"
    else:
        s = f"{v:x}" if v > 9 or v < 0 and fmt[0] == "I" else str(v)
    out.append(s)
    if len(out) == (4 if fmt[1] == 4 else 8 if fmt[1] == 2 else 16) or a + fmt[1] >= hi:
        print(f"{last:x}: " + ", ".join(out))
        out, last = [], a + fmt[1]
