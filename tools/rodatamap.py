#!/usr/bin/env python3
"""Per-file .rodata starts from the lowest .rodata address each file's functions reference."""
import collections, glob, os, re
ROOT = __file__.rsplit("/tools/", 1)[0]
split = [l.rstrip("\n").split("\t") for l in open(f"{ROOT}/notes/file_split.tsv")]
fileof = {int(a, 16): f for a, f, _ in split}
starts = sorted(fileof)
import bisect
minref = collections.defaultdict(lambda: 1 << 32)
for path in glob.glob(f"{ROOT}/asm/**/*.s", recursive=True):
    if "/data/" in path:
        continue
    for line in open(path, encoding="utf-8"):
        m = re.match(r"\s*/\* [0-9A-F]+ ([0-9A-F]{8}) ", line)
        if not m:
            continue
        a = int(m.group(1), 16)
        f = fileof[starts[bisect.bisect_right(starts, a) - 1]]
        for s in re.findall(r"%(?:hi|lo)\((?:jtbl|D)_([0-9A-F]{8})", line):
            v = int(s, 16)
            if 0x1F6300 <= v < 0x215780:
                minref[f] = min(minref[f], v)
order = []
for a in starts:
    if not order or order[-1] != fileof[a]:
        order.append(fileof[a])
prev, bad = 0, 0
rows = []
for f in order:
    if f in minref:
        v = minref[f]
        flag = "" if v >= prev else "  <-- out of order"
        bad += bool(flag)
        rows.append((f, v))
        print(f"{f:22} {v:08x}{flag}")
        prev = max(prev, v)
    else:
        print(f"{f:22} (no rodata refs)")
print("out of order:", bad)

# ---- emit rodata subsegments --------------------------------------------------
UNIT = ["cpget.c", "cpparams.c", "cprel.c", "cpdesire.c", "cpconst.c", "gmchara.c"]  # one TU
sdk_min = 1 << 32
for path in glob.glob(f"{ROOT}/asm/sdk.s"):
    for line in open(path, encoding="utf-8"):
        for s in re.findall(r"%(?:hi|lo)\((?:jtbl|D)_([0-9A-F]{8})", line):
            v = int(s, 16)
            if minref["chara.c"] < v < 0x215780:
                sdk_min = min(sdk_min, v)
starts_out, last = [], 0
for f in order:
    if f == "sdk":
        v = sdk_min
    elif f in UNIT and f != UNIT[0]:
        continue
    elif f == "crt0":
        v = 0x1F6300
    elif f in minref:
        v = minref[f]
    else:
        continue
    v &= ~7                       # object .rodata is at least 8-aligned
    if v <= last and starts_out:
        continue
    name = f[:-2] if f.endswith(".c") else f
    starts_out.append((v, name))
    last = v
with open(f"{ROOT}/notes/rodata_split.tsv", "w") as o:
    for v, name in starts_out:
        o.write(f"{v:08x}\t{name}\n")
print("rodata subsegments:", len(starts_out), "sdk starts at", hex(sdk_min))
