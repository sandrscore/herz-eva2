#!/usr/bin/env python3
"""Translation-unit map from the common-header inline string block.

Every TU that includes the common header starts its .rodata with the strings of two unused
static inline functions (callback warning + hhModelUseTexWaitSet). Those blocks mark TU starts.
Writes notes/tu_rodata.tsv: start  end  name  [all .c names seen]
"""
import re
ROOT = __file__.rsplit("/tools/", 1)[0]
rom = open(f"{ROOT}/build/eva2.rom", "rb").read()
RO0, RO1 = 0x1F6300, 0x215780
SDK_RO = 0x2132A0
marker = "[警告] イベント処理コールバックを上書きします。\n".encode("shift_jis")
starts, i = [], RO0 - 0x100000
while True:
    i = rom.find(marker, i, SDK_RO - 0x100000)
    if i < 0:
        break
    starts.append(i + 0x100000)
    i += 1
assert starts[0] == RO0, hex(starts[0])
ends = starts[1:] + [SDK_RO]
rows = []
for s, e in zip(starts, ends):
    names = []
    for m in re.finditer(rb"[\x20-\x7e]+\.c\x00", rom[s - 0x100000:e - 0x100000]):
        n = m.group()[:-1].decode()
        n = n.replace("../hahig/", "hahig/").replace("../game/", "").replace("../ez/", "ez/")
        if n not in names:
            names.append(n)
    rows.append((s, e, names))
with open(f"{ROOT}/notes/tu_rodata.tsv", "w") as o:
    for s, e, names in rows:
        o.write(f"{s:08x}\t{e:08x}\t{names[0] if names else '-'}\t{','.join(names)}\n")
multi = [r for r in rows if len(r[2]) > 1]
print("TUs:", len(rows), " named:", sum(1 for r in rows if r[2]), " multi-name:", len(multi))
for s, e, n in multi:
    print(f"  {s:08x} {n}")
