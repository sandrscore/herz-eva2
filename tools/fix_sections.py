#!/usr/bin/env python3
"""gcc 2.96 only emits a section directive when its *believed* section changes. INCLUDE_ASM /
INCLUDE_RODATA blocks switch the real section behind its back, so literals or code emitted right
after one can land in the wrong section. Blocks are delimited by EVA2-ASM-BEGIN/END markers
(include/eva2_asm.h); after each block, re-issue the section gcc believes it is in (its own last
section directive outside any block).

gcc marks each volatile memory access with "#.set volatile" / "#.set novolatile" (commented out
for GNU as). The original assembler never moved such an access into a branch delay slot (a
timer read before "jr; nop", a register store before "jal; nop"). Emulate it by emitting the
access in a noreorder region, which keeps our old gas from swapping it into the next slot. The same holds
for the last instruction of a multi-instruction macro (la, absolute-address loads and stores,
and the mflo/mfhi after a division)."""
import re, sys
# Multi-instruction macros the original assembler never split across a delay slot: la with a
# symbol, loads/stores at a constant address too large for one instruction or at a symbol
# indexed by a register (sym($4)), and the unaligned
# load/store macros (uld/usd etc., from packed fields). gcc writes the mflo/mfhi that ends a
# division macro as its own instruction; the original never has one in a delay slot.
MACRO = re.compile(r"^\s*(la\s+\$\w+,\s*[A-Za-z_.$]|(lb|lbu|lh|lhu|lw|lwu|ld|sb|sh|sw|sd|l\.s|s\.s)\s+\$\w+,\s*-?\d{5,}\s*$|(lb|lbu|lh|lhu|lw|lwu|ld|sb|sh|sw|sd|l\.s|s\.s)\s+\$\w+,\s*[A-Za-z_.$][\w.$+-]*\(\$\w+\)|(uld|usd|ulw|usw|ulh|ulhu|ush)\s|(mflo|mfhi)1?\s)")
# A load or store whose offset from a base register does not fit in 16 bits is also a macro
# (lui $at; addu $at,base; op): gcc writes these for fields far into a large struct.
BIGOFF = re.compile(r"^\s*(lb|lbu|lh|lhu|lw|lwu|ld|sb|sh|sw|sd|lq|sq|l\.s|s\.s)\s+\$\w+,\s*(-?\d+)\(\$\w+\)\s*$")
def is_macro(line):
    if MACRO.match(line):
        return True
    m = BIGOFF.match(line)
    return bool(m) and not -0x8000 <= int(m.group(2)) <= 0x7FFF
noreorder = False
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
    elif s in (".set\tnoreorder", ".set noreorder"):
        noreorder = True
    elif s in (".set\treorder", ".set reorder"):
        noreorder = False
    elif not in_block and not noreorder and is_macro(line):
        out.append("\t.set\tnoreorder\n")
        out.append(line)
        out.append("\t.set\treorder\n")
        continue
    elif not in_block:
        m = SEC.match(line)
        if m:
            believed = m.group(1)
    out.append(line)
# A register move (gas expands "move" as a macro) right before a branch or jump: the original
# assembler left the slot empty (soft-double helper calls in unk_20c8b0 and cpget). Only
# moves directly before a branch are wrapped, so the rest of the file assembles as before.
BRANCH = re.compile(r"^\s*(j|jal|jalr|b|beq|bne|beql|bnel|blez|bgtz|bltz|bgez|beqz|bnez|bc1t|bc1f)\s")
MOVE = re.compile(r"^\s*move\s")
# A coprocessor-1 conversion or move right before a branch or jump: no cvt/trunc/mtc1/mfc1
# sits in any delay slot of the original binary, so its assembler never moved one there
# (pad func_001060C0: "cvt.s.w $f13; jal atan2f; nop"). Nor does the dsra32 that ends a
# sign extension (FREE.BIN free_debug_print_entry: "dsll32; dsra32; jal; nop").
FPMOVE = re.compile(r"^\s*(dsra\s+\$\w+,\s*\$\w+,\s*32\b|cvt\.\w+\.\w+|trunc\.\w+\.\w+|mtc1\s|mfc1\s|ctc1\s|cfc1\s)")
# An instruction that follows an unaligned store (the sdl/sdr of a struct copy) and comes
# right before a branch: the original assembler left the branch's slot empty
# (gmbattle func_0015D880, unk_20fa10 func_0017B448: "sdr; sw; jr; nop").
USTORE = re.compile(r"^\s*(sdl|sdr|swl|swr)\s")
# The same for the store that ends gcc's float-to-int-in-memory pair ("cvt.w.s $f0,$f1; s.s
# $f0,mem"): four such stores precede a branch in the original binaries and all four have an
# empty slot (FREE.BIN func_free_01F5F4B8, BATTLE.BIN 0x1F12D30, 0x1F4AD7C and 0x1F4B1C8).
CVTW = re.compile(r"^\s*(?:cvt\.w\.s|trunc\.w\.s)\s+(\$f\d+),")
FSTORE = re.compile(r"^\s*(?:s\.s|swc1)\s+(\$f\d+),")
INSN = re.compile(r"^\s*[a-z]")


def ends_pair(prev, line):
    """line is the last part of an instruction pair the assembler kept out of delay slots"""
    if USTORE.match(prev):
        return True
    cvt, store = CVTW.match(prev), FSTORE.match(line)
    return bool(cvt and store and cvt[1] == store[1])


final, nore = [], False
for i, line in enumerate(out):
    s = line.strip()
    if s in (".set\tnoreorder", ".set noreorder"):
        nore = True
    elif s in (".set\treorder", ".set reorder"):
        nore = False
    elif not nore and (MOVE.match(line) or FPMOVE.match(line)):
        j = i + 1
        while j < len(out) and (not out[j].strip() or out[j].strip().startswith("#")):
            j += 1
        if j < len(out) and BRANCH.match(out[j]):
            final += ["\t.set\tnoreorder\n", line, "\t.set\treorder\n"]
            continue
    elif not nore and INSN.match(line) and not BRANCH.match(line):
        j = i + 1
        while j < len(out) and (not out[j].strip() or out[j].strip().startswith("#")):
            j += 1
        k = i - 1
        while k >= 0 and (not out[k].strip() or out[k].strip().startswith("#")):
            k -= 1
        if j < len(out) and BRANCH.match(out[j]) and k >= 0 and ends_pair(out[k], line):
            final += ["\t.set\tnoreorder\n", line, "\t.set\treorder\n"]
            continue
    final.append(line)
open(sys.argv[2], "w", encoding="latin-1").writelines(final)
