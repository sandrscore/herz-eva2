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
# Older cached scans treated the zero padding before the entry point as a function.
text = text[text.index("nonmatching _start,"):]
funcs = {}
for m in re.finditer(r"^nonmatching (\S+), 0x([0-9A-F]+)\n\n(?:glabel|.*\n)*?\s*/\* [0-9A-F]+ ([0-9A-F]{8})",
                     text, re.M):
    if text.startswith("jlabel", m.end(2) + 2):
        continue          # a switch case the scan split off (memfind), part of the C function before it
    funcs[m.group(1)] = (int(m.group(3), 16), int(m.group(2), 16))

defined, still_asm = set(), set()
for c in glob.glob(f"{ROOT}/src/**/*.c", recursive=True):
    if "/game/" in c or c.endswith("_spike.c"):
        continue          # spike scratch files are not part of the build
    src = open(c, encoding="utf-8").read()
    still_asm |= set(re.findall(r'INCLUDE_ASM\("[^"]+", (\w+)\);', src))
    # a body in braces, or a body given by a macro call on the next line (hhcamera's tracks)
    for m in re.finditer(r"^(?:[A-Za-z_][^;\n{(]*?(?:\(\*)?\b)?(\w+)\s*\((?=[^;{]*\{|[^;{()]*\)[ \t]*\n[A-Z][A-Z0-9_]*\()",
                         src, re.M):
        defined.add(m.group(1))
    # hand-written routines written out in a top-level __asm__ (hhpartic's context switch)
    defined |= set(re.findall(r'^\s*"\s*\.globl (\w+)\\n"', src, re.M))
# The scan names functions func_XXXXXXXX; sources use the names in config/symbol_addrs.txt.
by_addr = {v[0]: n for n, v in funcs.items()}
alias = {}
for m in re.finditer(r"^(\w+) = 0x([0-9A-Fa-f]+);", open(f"{ROOT}/config/symbol_addrs.txt").read(), re.M):
    a = int(m.group(2), 16)
    if a in by_addr and m.group(1) not in funcs:
        alias[m.group(1)] = by_addr[a]
defined = {alias.get(n, n) for n in defined}
still_asm = {alias.get(n, n) for n in still_asm}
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

# Static helpers that a unit emits from a header have no name of their own in C.
STATIC_HELPERS = {"func_free_01F1F3E0"}    # im_trace (im_trace.h), emitted in fn.c

# The mode overlays (PROG/*.BIN), from the scan that tools/prog_split.py writes.
for path in sorted(glob.glob(f"{ROOT}/config/prog/*_syms.txt")):
    name = path.rsplit("/", 1)[1][:-len("_syms.txt")]
    sizes = {}
    for s in glob.glob(f"{ROOT}/build/prog/scan/{name}/*.s"):
        sizes.update((n, int(z, 16)) for n, z in re.findall(r"^nonmatching (\S+), 0x([0-9A-F]+)\n\n+glabel", open(s, encoding="utf-8").read(), re.M))
    if not sizes:
        continue
    units = {m[1] for m in re.finditer(r"^unit\s+(\w+)\s+\S+\s+\S+\s+c\b", open(f"{ROOT}/config/prog/{name}.txt", encoding="utf-8").read(), re.M)}
    done = set()
    for u in units:
        src = open(f"{ROOT}/src/prog/{name}/{u}.c", encoding="utf-8").read()
        for inc in re.findall(r'^#include "(\S+\.inc\.c)"', src, re.M):
            src += open(f"{ROOT}/src/prog/{name}/{inc}", encoding="utf-8").read()
        asm_left = set(re.findall(r'INCLUDE_ASM\("[^"]+", (\w+)\);', src))
        done |= {n for n in re.findall(r"^(?:[A-Za-z_][^;\n{(]*?\b)?(\w+)\s*\((?=[^;{]*\{)", src, re.M) if n in sizes} - asm_left
    done |= STATIC_HELPERS & set(sizes)
    tb, cb = sum(sizes.values()), sum(sizes[n] for n in done)
    print(f"{name:7} {len(done):4}/{len(sizes)} functions in C ({100*len(done)/len(sizes):.2f}%), {cb}/{tb} bytes ({100*cb/tb:.2f}%)")
