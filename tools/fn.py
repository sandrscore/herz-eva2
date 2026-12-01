#!/usr/bin/env python3
"""Print one EVA2 function with resolved %hi/%lo addresses, strings and callers.

usage: fn.py ADDR            (hex, e.g. 1234a8)
       fn.py --refs ADDR     list functions that reference ADDR
       fn.py --strings       dump "function -> referenced strings" index
"""
import bisect, os, re, struct, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
from match import Game  # noqa: E402

DIS = os.path.join(ROOT, "build", "text.dis")
FUNCS = os.path.join(ROOT, "build", "funcs.txt")
LINE = re.compile(r"^\s*([0-9a-f]+):\s+([0-9a-f]{8})\s+(\S+)\s*(.*)$")


def load():
    ins = []
    for l in open(DIS):
        m = LINE.match(l)
        if m:
            ins.append((int(m.group(1), 16), int(m.group(2), 16), m.group(3), m.group(4)))
    starts = sorted(int(x, 16) for x in open(FUNCS))
    return ins, starts


def sext(v):
    return v - 0x10000 if v & 0x8000 else v


def resolve_pairs(ins):
    """Map instruction index -> absolute address built by a lui + lo16 pair."""
    out, hi = {}, {}
    for i, (a, w, op, args) in enumerate(ins):
        rs, rt = (w >> 21) & 31, (w >> 16) & 31
        opc = w >> 26
        if opc == 0x0F:  # lui
            hi[rt] = ((w & 0xFFFF) << 16, i)
            continue
        if opc in (0x09, 0x0D) or opc in (0x20, 0x21, 0x23, 0x24, 0x25, 0x27, 0x28, 0x29, 0x2B,
                                          0x31, 0x37, 0x39, 0x3F, 0x1E, 0x1F, 0x37):
            if rs in hi:
                base, hi_i = hi[rs]
                v = base | (w & 0xFFFF) if opc == 0x0D else (base + sext(w & 0xFFFF)) & 0xFFFFFFFF
                out[i] = v
                out.setdefault(hi_i, v)
        if op in ("jr", "j") or (opc == 0 and (w & 63) in (8, 9)):
            pass
        # invalidate destination regs conservatively
        if opc == 0 and ((w >> 11) & 31) in hi:
            hi.pop((w >> 11) & 31)
        elif opc not in (0x0F, 0x2B, 0x29, 0x28, 0x3F, 0x1F, 0x39, 0x31) and opc != 0 and rt in hi \
                and opc not in (0x04, 0x05, 0x14, 0x15):
            hi.pop(rt)
        if a % 0x1000 == 0:
            pass
    return out


def cstring(game, addr):
    try:
        b = game.read(addr, 96)
    except ValueError:
        return None
    end = b.find(b"\0")
    if end < 2:
        return None
    s = b[:end]
    try:
        t = s.decode("shift_jis")
    except UnicodeDecodeError:
        return None
    if all(c.isprintable() or c in "\n\t" for c in t):
        return t
    return None


def main():
    ins, starts = load()
    idx = {a: i for i, (a, *_ ) in enumerate(ins)}
    pairs = resolve_pairs(ins)
    game = Game()
    if sys.argv[1] == "--refs":
        tgt = int(sys.argv[2], 16)
        hits = set()
        for i, v in pairs.items():
            if v == tgt:
                hits.add(starts[bisect.bisect_right(starts, ins[i][0]) - 1])
        for i, (a, w, op, args) in enumerate(ins):
            if w >> 26 == 3 and ((w & 0x3FFFFFF) << 2) == tgt:
                hits.add(starts[bisect.bisect_right(starts, a) - 1])
        print(" ".join(f"{h:x}" for h in sorted(hits)))
        return
    if sys.argv[1] == "--strings":
        by = {}
        for i, v in sorted(pairs.items()):
            s = cstring(game, v) if 0x1d2780 <= v < 0x215780 else None
            if s:
                f = starts[bisect.bisect_right(starts, ins[i][0]) - 1]
                by.setdefault(f, [])
                if s not in by[f]:
                    by[f].append(s)
        for f in sorted(by):
            print(f"{f:x}\t" + " | ".join(x.replace("\n", "\\n") for x in by[f]))
        return
    a0 = int(sys.argv[1], 16)
    k = bisect.bisect_right(starts, a0) - 1
    end = starts[k + 1] if k + 1 < len(starts) else 0x1c4ab8
    i = idx[starts[k]]
    print(f"func {starts[k]:x}..{end:x}")
    while i < len(ins) and ins[i][0] < end:
        a, w, op, args = ins[i]
        note = ""
        if i in pairs:
            v = pairs[i]
            s = cstring(game, v) if 0x1d2780 <= v < 0x215780 else None
            note = f"; {v:#x}" + (f' "{s}"' if s else "")
        print(f"  {a:06x}: {op:8} {args:28}{note}")
        i += 1


if __name__ == "__main__":
    main()
