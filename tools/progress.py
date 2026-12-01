#!/usr/bin/env python3
"""Decompilation progress: functions and bytes compiled from matching C (game code vs SDK/libs).

All functions and sizes come from the all-asm scan (build/scan_asm, refreshed by
`tools/split.py --rescan`). A function counts as C when a src/ file defines it and no
INCLUDE_ASM for it remains (NON_MATCHING functions keep an INCLUDE_ASM fallback, so they
count as asm).
"""
import glob, re, subprocess, sys
ROOT = __file__.rsplit("/tools/", 1)[0]
GAME_END = 0x189998          # Sony HiG library and SDK libraries start here
scan = f"{ROOT}/build/scan_asm/scan_text.s"
try:
    text = open(scan, encoding="utf-8").read()
except FileNotFoundError:
    subprocess.run([sys.executable, f"{ROOT}/tools/split.py", "--rescan"], check=True, stdout=subprocess.DEVNULL)
    text = open(scan, encoding="utf-8").read()
funcs = {}
for m in re.finditer(r"^nonmatching (\S+), 0x([0-9A-F]+)\n\n(?:glabel|.*\n)*?\s*/\* [0-9A-F]+ ([0-9A-F]{8})",
                     text, re.M):
    funcs[m.group(1)] = (int(m.group(3), 16), int(m.group(2), 16))

defined, still_asm = set(), set()
for c in glob.glob(f"{ROOT}/src/**/*.c", recursive=True):
    if "/game/" in c or c.endswith("_spike.c"):
        continue          # spike scratch files are not part of the build
    src = open(c, encoding="utf-8").read()
    still_asm |= set(re.findall(r'INCLUDE_ASM\("[^"]+", (\w+)\);', src))
    for m in re.finditer(r"^[A-Za-z_][^;\n{]*?\b(\w+)\s*\([^;]*$", src, re.M):
        defined.add(m.group(1))
c_funcs = {n for n in defined - still_asm if n in funcs}

for label, lo, hi in (("game", 0, GAME_END), ("libs", GAME_END, 1 << 32)):
    sel = {n: v for n, v in funcs.items() if lo <= v[0] < hi}
    cf = [n for n in sel if n in c_funcs]
    tb, cb = sum(v[1] for v in sel.values()), sum(sel[n][1] for n in cf)
    print(f"{label:4} {len(cf):5}/{len(sel)} functions in C ({100*len(cf)/len(sel):.2f}%), "
          f"{cb}/{tb} bytes ({100*cb/tb:.2f}%)")
if "-v" in sys.argv:
    for n in sorted(c_funcs, key=lambda n: funcs[n][0]):
        print(f"  {funcs[n][0]:08x} {n}")
