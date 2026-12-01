#!/usr/bin/env python3
"""Decompilation progress: functions and bytes in C vs still assembly (game code vs SDK/libs)."""
import glob, re
ROOT = __file__.rsplit("/tools/", 1)[0]
GAME_END = 0x190000
sizes = {}
for p in glob.glob(f"{ROOT}/asm/**/*.s", recursive=True):
    if "/data/" in p:
        continue
    for m in re.finditer(r"^nonmatching (\S+), 0x([0-9A-F]+)\n\nglabel \S+\n\s*/\* [0-9A-F]+ ([0-9A-F]{8})",
                         open(p, encoding="utf-8").read(), re.M):
        sizes[int(m.group(3), 16)] = (int(m.group(2), 16), "/nonmatchings/" in p, m.group(1), p)
asm_in_c = set()
for c in glob.glob(f"{ROOT}/src/**/*.c", recursive=True):
    asm_in_c |= set(re.findall(r'INCLUDE_ASM\("[^"]+", (\w+)\);', open(c, encoding="utf-8").read()))
tot = {"game": [0, 0, 0, 0], "sdk": [0, 0, 0, 0]}   # funcs, bytes, c_funcs, c_bytes
for a, (n, nonm, name, p) in sizes.items():
    k = "game" if a < GAME_END else "sdk"
    t = tot[k]
    t[0] += 1; t[1] += n
    if nonm and name not in asm_in_c:
        t[2] += 1; t[3] += n
for k, (f, b, cf, cb) in tot.items():
    print(f"{k:5} {cf:5}/{f} functions in C ({100*cf/f:.2f}%), {cb}/{b} bytes ({100*cb/b:.2f}%)")
