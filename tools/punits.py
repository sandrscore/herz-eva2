#!/usr/bin/env python3
"""List an overlay's rodata blocks (one per unit): size, header kind, functions that use them.

usage: punits.py NAME [FROM-TO]      block numbers
hdr: W warning string only, M with hhmodel.h strings, T with the IM opcode trace strings too.
"""
import bisect, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pasm
from prog_split import BASE, MARKER, Layout

name, lay = sys.argv[1], Layout(sys.argv[1])
lo, _, hi = (sys.argv[2] if len(sys.argv) > 2 else "0-9999").partition("-")
blocks, at = [], lay.rodata - BASE
while (at := lay.raw.find(MARKER, at)) >= 0:
    blocks.append(BASE + at)
    at += 1
span = {}
for a, (sym, text) in pasm.functions(name).items():
    for r in re.findall(rf"%lo\((?:D|jtbl)_{name}_([0-9A-F]{{8}})", text):
        r = int(r, 16)
        if lay.rodata <= r < lay.bss:
            span.setdefault(bisect.bisect(blocks, r) - 1, set()).add(a)
for i, b in enumerate(blocks):
    if int(lo) <= i <= int(hi or lo):
        e = blocks[i + 1] if i + 1 < len(blocks) else BASE + len(lay.raw)
        raw = lay.raw[b - BASE:e - BASE]
        kind = ("M" if b"hhmodel.h" in raw else "W") + ("T" if b"\0%s(\0" in raw else "")
        strings = [s for s in re.split(rb"\0+", raw) if s][{"W": 1, "M": 5, "MT": 7, "WT": 3}[kind]:]
        text = " ".join(repr(s.decode("shift_jis", "replace"))[:34] for s in strings[:3])
        u = sorted(span.get(i, []))
        print(f"{i:3} {b:x} {e - b:4x} {kind:2} " + (f"{u[0]:x}-{u[-1]:x}" if u else "-").ljust(16), text)
