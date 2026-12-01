#!/usr/bin/env python3
"""gcc 2.96 only emits a section directive when its *believed* section changes. INCLUDE_ASM /
INCLUDE_RODATA blocks switch the real section behind its back, so literals or code emitted right
after one can land in the wrong section. Blocks are delimited by EVA2-ASM-BEGIN/END markers
(include/eva2_asm.h); after each block, re-issue the section gcc believes it is in (its own last
section directive outside any block)."""
import re, sys
SEC = re.compile(r"^\s*(\.text|\.data|\.rdata|\.sdata|\.sbss|\.bss|\.section\s+\S+.*?)\s*$")
out, believed, in_block = [], ".text", False
for line in open(sys.argv[1], encoding="latin-1"):
    s = line.strip()
    if s == "# EVA2-ASM-BEGIN":
        in_block = True
    elif s == "# EVA2-ASM-END":
        in_block = False
        out.append(line)
        out.append(f"\t{believed}\n")
        continue
    elif not in_block:
        m = SEC.match(line)
        if m:
            believed = m.group(1)
    out.append(line)
open(sys.argv[2], "w", encoding="latin-1").writelines(out)
