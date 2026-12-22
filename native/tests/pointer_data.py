#!/usr/bin/env python3
"""Write the game's main data file as x86 assembly for the pointer test.

References that leave the file go to stand-ins which hold or return their PS2
address. check_table lists every stored pointer and where it led on the PS2.
Needs the local game image and split assembly. The output is game data."""
from pathlib import Path
import re
import struct

ROOT = Path(__file__).resolve().parents[2]
START, END, IMAGE_END = 0x1D2780, 0x1F62DC, 0x39ADE0
WORD, CODE, DATA, INSIDE = range(4)


def main():
    elf = (ROOT / "eva2.elf").read_bytes()
    header = struct.unpack_from("<HHIIIIIHHHHHH", elf, 16)
    segments = [struct.unpack_from("<8I", elf, header[4] + i * header[8]) for i in range(header[9])]
    offset = next(s[1] for s in segments if s[0] == 1 and s[2] == START)
    out, labels, pointers, at = [], set(), [], START

    def fill(to):
        nonlocal at
        assert to >= at, hex(to)
        if to > at:
            out.append(".byte " + ",".join(map(str, elf[offset + at - START:offset + to - START])))
        at = to

    for line in (ROOT / "asm/data/cod/data.data.s").open(encoding="utf-8"):
        if m := re.match(r"dlabel (D_([0-9A-F]{8}))$", line.strip()):
            fill(int(m[2], 16))
            labels.add(m[1])
            out.append(m[1] + ":")
        elif m := re.match(r"\s*/\* \w+ ([0-9A-F]{8}) ([0-9A-F]{8}) \*/\s*\.word\s+(([A-Za-z_]\w*).*)", line):
            fill(int(m[1], 16))
            out.append(".long " + m[3])
            at += 4
            pointers.append((at - 4 - START, m[4], int.from_bytes(bytes.fromhex(m[2]), "little")))
    fill(END)
    kinds, standins = {}, []
    for name in sorted({p[1] for p in pointers} - labels):
        address = int((re.search(r"_([0-9A-F]+)$", name) or ["", "100000"])[1], 16)
        if not 0x100000 <= address < IMAGE_END:     # a plain number that looked like a symbol
            kinds[name] = WORD
            standins.append(f".set {name}, {address:#x}")
        elif name.startswith("func_"):
            kinds[name] = CODE
            standins.append(f".text\n{name}: movl ${address:#x}, %eax\nret")
        else:
            kinds[name] = DATA
            standins.append(f".data\n{name}: .long {address:#x}")
    rows = []
    for place, name, value in pointers:
        base = re.search(r"_([0-9A-F]+)$", name)
        rows.append(f".long {place}, {kinds.get(name, INSIDE)}, {value:#x}, {value - int(base[1], 16) if base else 0}")
    print("\n".join([".data", ".p2align 4", ".globl game_data", "game_data:", *out, ".p2align 4",
                     ".globl check_table", "check_table:", *rows, ".globl check_count",
                     f"check_count: .long {len(rows)}", *standins]))


if __name__ == "__main__":
    main()
