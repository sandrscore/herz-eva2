#!/usr/bin/env python3
"""Write store-order variants of a function for tools/tryv.py.

usage: movegen.py OUTDIR src/FILE.c FUNC "first line of block" N
Takes N lines of FUNC starting at the line whose stripped text is the given one and writes
OUTDIR/old.txt (the function) and OUTDIR/v.txt (every distinct one- and two-move permutation
of the block, separated by "\\n====\\n"). Then: tools/tryv.py src/FILE.c FUNC OUTDIR/old.txt
OUTDIR/v.txt, and apply the variant whose index matches.
"""
import re, sys


def span(t, name):
    m = re.search(r'^[^\n;]*\b' + name + r'\([^;{]*\)\n\{', t, re.M)
    a = m.start()
    return a, t.index('\n}\n', a) + 3


out, src, func, first, n = sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4], int(sys.argv[5])
t = open(src, encoding="utf-8").read()
a, b = span(t, func)
old = t[a:b]
lines = old.split('\n')
i = [k for k, l in enumerate(lines) if l.strip() == first][0]
blk = lines[i:i + n]
V = set()
for x in range(n):
    for y in range(n):
        for x2 in range(n):
            for y2 in range(n):
                l = blk[:]
                l.insert(y, l.pop(x))
                l.insert(y2, l.pop(x2))
                if l != blk:
                    V.add(tuple(l))
V = sorted(V)
open(out + '/old.txt', 'w', encoding="utf-8").write(old)
open(out + '/v.txt', 'w', encoding="utf-8").write(
    '\n====\n'.join('\n'.join(lines[:i] + list(v) + lines[i + n:]) for v in V))
print(len(V))
