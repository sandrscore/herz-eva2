#!/usr/bin/env python3
"""gcc 2.96 only emits a section directive when its *believed* section changes. INCLUDE_ASM /
INCLUDE_RODATA blocks switch the real section behind its back, so literals or code emitted right
after one can land in the wrong section. Blocks are delimited by EVA2-ASM-BEGIN/END markers
(include/eva2_asm.h); after each block, re-issue the section gcc believes it is in (its own last
section directive outside any block).

gcc marks each volatile memory access with "#.set volatile" / "#.set novolatile" (commented out
for GNU as). The original assembler never moved such an access into a branch delay slot (a
timer read before "jr; nop", a register store before "jal; nop"). Emulate it by emitting the
access in a noreorder region, which keeps our old gas from swapping it into the next slot."""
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
    elif s == "#.set\tvolatile" or s == "#.set volatile":
        out.append("\t.set\tnoreorder\n")
        continue
    elif s == "#.set\tnovolatile" or s == "#.set novolatile":
        out.append("\t.set\treorder\n")
        continue
    elif not in_block:
        m = SEC.match(line)
        if m:
            believed = m.group(1)
    out.append(line)
open(sys.argv[2], "w", encoding="latin-1").writelines(out)
