#!/usr/bin/env python3
"""Assign every .text function to a source file.

Known functions come from assert strings (notes/func_files.tsv). Each known file gets
data/rodata/bss address ranges from what its known functions reference; gap functions
are assigned by majority of their references, else to the previous file.
Writes notes/file_split.tsv: start_addr  file  [evidence]
"""
import bisect, collections, re, sys
ROOT = __file__.rsplit("/tools/", 1)[0]

funcs, refs, cur = [], collections.defaultdict(set), None
for line in open(f"{ROOT}/asm/cod/text.s", encoding="utf-8"):
    m = re.match(r"glabel (\S+)", line)
    if m:
        cur = None
        continue
    m = re.match(r"\s*/\* [0-9A-F]+ ([0-9A-F]{8}) ", line)
    if m:
        a = int(m.group(1), 16)
        if cur is None:
            cur = a
            funcs.append(a)
        for s in re.findall(r"%(?:hi|lo)\(([A-Za-z_][\w.]*?)(?:\s*\+\s*0x[0-9A-Fa-f]+)?\)", line):
            mm = re.search(r"_([0-9A-F]{8})$", s)
            if mm and 0x1F6300 <= int(mm.group(1), 16) < 0x215780:   # .rodata only: file-private
                refs[cur].add(int(mm.group(1), 16))
    if line.startswith("endlabel") or line.startswith(".size"):
        cur = None

def fix_name(f):
    return (f.replace("../hahig/ps2/", "hahig/ps2/").replace("../hahig/", "hahig/")
             .replace("../game/", "").replace("../ez/", "ez/"))

known = {}
for l in open(f"{ROOT}/notes/func_files.tsv"):
    a, f = l.split("\t")
    f = fix_name(f.strip())
    if f.endswith(".h"):
        continue
    a = int(a, 16)
    i = bisect.bisect_right(funcs, a) - 1      # containing spimdisasm function
    if i >= 0:
        known[funcs[i]] = f

order = []
for a in sorted(known):
    if not order or order[-1] != known[a]:
        order.append(known[a])

# per-file data address sets
fileaddrs = collections.defaultdict(list)
for a, f in known.items():
    fileaddrs[f].extend(refs[a])
ranges = {f: (min(v), max(v)) for f, v in fileaddrs.items() if v}

def owner(addr):
    hits = [f for f, (lo, hi) in ranges.items() if lo <= addr <= hi]
    return hits[0] if len(hits) == 1 else None

out, prev = [], "crt0"
for a in funcs:
    if a >= 0x190000:
        f, why = "sdk", "sdk"
    elif a in known:
        f, why = known[a], "assert"
    else:
        votes = collections.Counter(o for o in map(owner, refs[a]) if o)
        if votes:
            f, why = votes.most_common(1)[0][0], "data"
            # never move backwards past a later file in link order
            if order.index(f) < order.index(prev) if prev in order and f in order else False:
                f, why = prev, "prev(data-conflict)"
        else:
            f, why = prev, "prev"
    out.append((a, f, why))
    prev = f

with open(f"{ROOT}/notes/file_split.tsv", "w") as o:
    for a, f, why in out:
        o.write(f"{a:08x}\t{f}\t{why}\n")
c = collections.Counter(w for _, _, w in out)
print("functions", len(funcs), dict(c))
# report non-monotonic assignments
seen, bad = [], 0
for a, f, w in out:
    if not seen or seen[-1] != f:
        if f in seen:
            bad += 1
            print(f"  interleave: {a:08x} {f} after {seen[-1]}")
        seen.append(f)
print("file runs", len(seen), "interleaves", bad)
