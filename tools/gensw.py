#!/usr/bin/env python3
"""C for a jump-table switch whose cases each return a string (gmdebug's name functions).

usage: tools/gensw.py TU FUNC - ARG     (prints the function; ARG names its parameter)
Case bodies are written in code order, which is also the order gcc emits their strings in.
Cases that jump to the default body are left to the final return.
"""
import os, re, sys
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
tu, func, name, arg = sys.argv[1:5]
s = open(f'{R}/asm/nonmatchings/{tu}/{func}.s').read()
ro = open(f'{R}/asm/data/{tu}.rodata.s').read()
strs = {}
cur = None
for l in ro.splitlines():
    m = re.match(r'\s*dlabel (\w+)', l)
    if m: cur = m.group(1); continue
    m = re.search(r'\.asciz "(.*)"\s*$', l)
    if m and cur and cur not in strs:
        strs[cur] = m.group(1)
# jump table: in the function file or a separate jtbl file
jt = re.findall(r'\.word \.(L[0-9A-F]+)', s)
m = re.search(r'%hi\((jtbl_\w+)\)', s)
if not jt and m:
    jt = re.findall(r'\.word \.(L[0-9A-F]+)', open(f'{R}/asm/nonmatchings/{tu}/{m.group(1)}.s').read())
# bodies: label -> symbol
body = {}
lines = s.splitlines()
for i, l in enumerate(lines):
    m = re.match(r'\s*\.(L[0-9A-F]+):', l)
    if m:
        for k in range(i + 1, min(i + 4, len(lines))):
            mm = re.search(r'%hi\((\w+)\)', lines[k])
            if mm: body[m.group(1)] = mm.group(1); break
# default: the symbol loaded in the delay slot of the range check
dm = re.search(r'beqz\s+\$\w+,\s*\.(L[0-9A-F]+)\n[^\n]*%hi\((\w+)\)', s)
dlabel_, dsym = dm.group(1), dm.group(2)
order = sorted(set(jt), key=lambda x: int(x[1:], 16))
out = [f'const char *{func}(int {arg})', '{', f'    switch ({arg}) {{']
for lab in order:
    cases = [i for i, x in enumerate(jt) if x == lab]
    if lab not in body or body[lab] == dsym:
        continue
    for c in cases:
        out.append(f'    case {c}:')
    out.append(f'        return "{strs[body[lab]]}";')
out.append('    }')
out.append(f'    return "{strs[dsym]}";')
out.append('}')
print('\n'.join(out))
