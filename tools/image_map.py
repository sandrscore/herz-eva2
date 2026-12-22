#!/usr/bin/env python3
"""List the pointers stored in the game's data tables (native/desktop/image_map.txt).

The desktop build loads the data tables from the player's own game executable.
They hold PS2 addresses, so the loader needs to know where. Each line is the
address of one pointer, then the function it names, if it is not data. Rerun
this only when the PS2 build's data changes. Needs build/eva2.elf's inputs."""
from pathlib import Path
import re
import subprocess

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


def main():
    ninja = (ROOT / "build.ninja").read_text()
    command = re.search(r"rule ld\n\s*command = (.*?)\n\s*description", ninja, re.S)[1].replace("$\n", " ")
    inputs = re.search(r"^build build/eva2\.elf: ld (.*?)(?=^\S)", ninja, re.S | re.M)[1].replace("$\n", " ")
    out = ROOT / "build/eva2.relocs.elf"
    command = command.replace("@$out.rsp", inputs.split("|")[0]).replace("$out", str(out))
    command = command.replace("build/eva2.map", "build/eva2.relocs.map").split()
    subprocess.run(command + ["--emit-relocs"], cwd=ROOT, check=True)
    functions = {}
    for line in subprocess.run([NM, out], capture_output=True, text=True, check=True).stdout.splitlines():
        address, kind, name = line.rsplit(maxsplit=2)
        if kind in "tT" and int(address, 16) < TEXT_END and not re.search(r"\.NON_MATCHING$|^\.?L|^jtbl_", name):
            functions.setdefault(int(address, 16), name)
    image = (ROOT / "eva2.elf").read_bytes()
    rows = {}
    for line in subprocess.run([READELF, "-rW", out], capture_output=True, text=True, check=True).stdout.splitlines():
        m = re.match(r"([0-9a-f]{8})\s+\S+\s+R_MIPS_32\s", line)
        if m and (at := int(m[1], 16)) >= TEXT_END:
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
    text = "".join(f"{at:06x}{name}\n" for at, name in sorted(rows.items()))
    (ROOT / "native/desktop/image_map.txt").write_text(text)
    print(len(rows), "pointers,", sum(map(bool, rows.values())), "to functions")


if __name__ == "__main__":
    main()
