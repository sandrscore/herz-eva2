#!/usr/bin/env python3
"""List the pointers stored in the game's data tables (native/desktop/*_map.txt).

The desktop build loads the data tables from the player's own game executable.
They hold PS2 addresses, so the loader needs to know where. Each line is the
address of one pointer, then the function it names, if it is not data. Rerun
this only when the PS2 build's data changes. Needs the PS2 build's objects.

usage: image_map.py [OVERLAY ...]     with no names, the main executable"""
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
LD, READELF, NM = (ROOT / f"tools/bin/mips-ps2-decompals-{t}" for t in ("ld", "readelf", "nm"))
TEXT_END, STRINGS, STRINGS_END = 0x1D2780, 0x1F62DC, 0x215784

# Plain numbers that the split labelled as addresses: text, sound settings,
# room and event numbers, and the map cells between the two table addresses.
NUMBERS = {0x1D3B70, 0x1D3B7C, 0x1D3B88, 0x1D7D60, 0x1D7D6C, 0x1D81F4, 0x1D8278, 0x1D82EC,
           0x1DAA8C, 0x1DABF4, 0x1DB098, 0x1DB44C, 0x1DC38C, 0x1DC3CC, 0x1DC3EC, 0x1DC40C,
           0x1DC56C, 0x1DC7CC, 0x1DCB80, 0x1F16B4}
CELLS = range(0x1DE700, 0x1F1000)
CELL_POINTERS = {0x1E6004, 0x1E600C, 0x1E6014, 0x1E601C}
SPU_SIZES = range(0x1F3C60, 0x1F3E00)


def link(command, out):
    """Link again, keeping the relocations. Returns {address: function} and the places of pointers."""
    subprocess.run(command + ["--emit-relocs"], cwd=ROOT, check=True)
    functions = {}
    for line in subprocess.run([NM, out], capture_output=True, text=True, check=True).stdout.splitlines():
        address, kind, name = line.rsplit(maxsplit=2)
        if kind in "tT" and not re.search(r"\.NON_MATCHING$|^\.?L|^jtbl_", name):
            functions.setdefault(int(address, 16), name)
    relocs = subprocess.run([READELF, "-rW", out], capture_output=True, text=True, check=True).stdout
    return functions, [int(a, 16) for a in re.findall(r"^([0-9a-f]{8})\s+\S+\s+R_MIPS_32\s", relocs, re.M)]


def write(name, rows):
    text = "".join(f"{at:06x}{function}\n" for at, function in sorted(rows.items()))
    (ROOT / f"native/desktop/{name}_map.txt").write_text(text)
    print(name, len(rows), "pointers,", sum(map(bool, rows.values())), "to functions")


def overlay(name):
    """Only the tables that no C file defines: the C files' own data is compiled."""
    base, out = 0x1F00000, f"build/prog/{name}.relocs.elf"
    ninja = (ROOT / "build.ninja").read_text()
    inputs = re.search(rf"^build build/prog/{name}\.elf: ldprog (.*?)(?=^\S)", ninja, re.S | re.M)[1]
    command = re.search(r"rule ldprog\n\s*command = (.*?)\n\s*description", ninja, re.S)[1].replace("$\n", " ")
    command = command.replace("${name}", name).replace("$name", name).replace(f"{name}.map", f"{name}.relocs.map")
    command = command.replace("$out", out).replace("$in", inputs.replace("$\n", " ").split("|")[0]).split()
    functions, relocs = link(command, out)
    main = subprocess.run([NM, "build/eva2.elf"], cwd=ROOT, capture_output=True, text=True, check=True).stdout
    functions.update((int(a, 16), n) for a, n in re.findall(r"^(\w+) [tT] (\w+)$", main, re.M) if not n.startswith("jtbl_"))
    parts = re.findall(r"\[0x([0-9A-F]+), (\.?\w+), (\w+)\]", (ROOT / f"build/prog/{name}.yaml").read_text())
    text_end = min(int(at, 16) for at, kind, _ in parts if "data" in kind)
    image = (ROOT / f"build/prog/{name}.img").read_bytes()
    rows = {}
    for (start, kind, label), (end, _, _) in zip(parts, parts[1:]):
        for at in range(int(start, 16), int(end, 16), 4) if kind == "data" and label != "reginfo" else ():
            value = int.from_bytes(image[at:at + 4], "little")
            code = value < TEXT_END or base <= value < base + text_end
            if base + at in relocs and not code:
                rows[base + at] = ""
            elif base + at in relocs or (code and value in functions and value & 0xFFF):
                rows[base + at] = " " + functions[value]
    write(name, rows)


def main():
    ninja = (ROOT / "build.ninja").read_text()
    command = re.search(r"rule ld\n\s*command = (.*?)\n\s*description", ninja, re.S)[1].replace("$\n", " ")
    inputs = re.search(r"^build build/eva2\.elf: ld (.*?)(?=^\S)", ninja, re.S | re.M)[1].replace("$\n", " ")
    out = ROOT / "build/eva2.relocs.elf"
    command = command.replace("@$out.rsp", inputs.split("|")[0]).replace("$out", str(out))
    command = command.replace("build/eva2.map", "build/eva2.relocs.map").split()
    functions, relocs = link(command, out)
    functions = {at: name for at, name in functions.items() if at < TEXT_END}
    image = (ROOT / "eva2.elf").read_bytes()
    rows = {}
    for at in relocs:
        if at >= TEXT_END:
            # Both loaded segments sit at the same distance from their address.
            value = int.from_bytes(image[at - TEXT_END + 0xD3780:][:4], "little")
            string = STRINGS <= value < STRINGS_END and image[value - TEXT_END + 0xD3780 - 1] == 0
            number = at in NUMBERS or (at in CELLS and at not in CELL_POINTERS) or at in SPU_SIZES
            if value >= TEXT_END:
                if string or not number:
                    rows[at] = ""
            elif value in functions and not number:
                rows[at] = " " + functions[value]
    # Tables the split left as plain numbers: words that lead to the start of a string.
    word = lambda at: int.from_bytes(image[at - TEXT_END + 0xD3780:][:4], "little")
    for at in range(TEXT_END, STRINGS, 4):
        value = word(at)
        if at not in rows and STRINGS <= value < STRINGS_END and value % 8 == 0:
            before, first = image[value - TEXT_END + 0xD3780 - 1:][:2]
            if before == 0 and first:
                rows[at] = ""
    write("image", rows)


if __name__ == "__main__":
    for name in sys.argv[1:]:
        overlay(name)
    if not sys.argv[1:]:
        main()
