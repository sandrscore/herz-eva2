#!/usr/bin/env python3
"""Compute per-translation-unit .text and .rodata subsegments and write them into eva2.yaml.

Evidence, in order of strength:
  1. Common-header inline string block = start of a TU's .rodata (tools/tumap.py).
  2. A span holding several __FILE__ names is sub-split at each later name's first referenced
     string, except known single TUs (shared literals prove one TU).
  3. .text follows .rodata link order: a function belongs to the TU whose .rodata it references;
     functions without .rodata references stay with the preceding TU.
Unnamed TUs are called unk_<rodata start>.  Writes notes/tu_split.tsv and updates eva2.yaml
between the '# BEGIN TU' / '# END TU' markers.
"""
import bisect, collections, glob, re, subprocess, sys

ROOT = __file__.rsplit("/tools/", 1)[0]
TEXT_END_GAME = 0x190000          # SDK/libraries start (approximate)
SDK_RO = 0x2132A0
SINGLE_TU = {0x00206830, 0x00206CD0}   # cp* unity build; debug name table

subprocess.run([sys.executable, f"{ROOT}/tools/tumap.py"], check=True, stdout=subprocess.DEVNULL)
spans = []
for l in open(f"{ROOT}/notes/tu_rodata.tsv"):
    s, e, name, names = l.rstrip("\n").split("\t")
    spans.append([int(s, 16), int(e, 16), name, [n for n in names.split(",") if n]])

# --- function list and .rodata references --------------------------------------------------
# Scanned once from an all-assembly split (C files have no asm) and cached in notes/func_refs.tsv.
# Regenerate with: tools/split.py --rescan   (temporarily splits everything as asm)
CACHE = f"{ROOT}/notes/func_refs.tsv"

def scan_asm():
    funcs, refs, cur = [], collections.defaultdict(set), None
    paths = sorted(p for p in glob.glob(f"{ROOT}/asm/**/*.s", recursive=True)
                   if "/data/" not in p and "/nonmatchings/" not in p)
    for path in paths:
        for line in open(path, encoding="utf-8"):
            if line.startswith("glabel "):
                cur = None
                continue
            m = re.match(r"\s*/\* [0-9A-F]+ ([0-9A-F]{8}) ", line)
            if not m:
                continue
            a = int(m.group(1), 16)
            if cur is None:
                cur = a
                funcs.append(a)
            for s in re.findall(r"%(?:hi|lo)\((?:jtbl|D)_([0-9A-F]{8})", line):
                v = int(s, 16)
                if 0x1F6300 <= v < 0x215780:
                    refs[cur].add(v)
    with open(CACHE, "w") as o:
        for f in sorted(funcs):
            o.write(f"{f:08x}\t{' '.join('%08x' % v for v in sorted(refs[f]))}\n")

if "--rescan" in sys.argv:
    import shutil
    y = open(f"{ROOT}/eva2.yaml").read()
    # Start at _start. crt0 owns the eight bytes of image-base padding before it.
    tmp = re.sub(r"      # BEGIN TU text.*?# END TU text\n",
                 "      - [0x000008, asm, scan_text]\n", y, flags=re.S)
    tmp = re.sub(r"      # BEGIN TU rodata.*?# END TU rodata\n",
                 "      - [0x0F6300, rodata, scan_rodata]\n", tmp, flags=re.S)
    # A scan only needs the disassembly. Leave the EE assembler headers intact.
    tmp = tmp.replace("options:\n", "options:\n  generate_asm_macros_files: False\n", 1)
    for a, b in (("asm_path: asm", "asm_path: build/scan_asm"), ("base_path: .", "base_path: .."),
                 ("ld_script_path: build/eva2.ld", "ld_script_path: build/scan.ld"),
                 ("build/undefined_funcs_auto.txt", "build/scan_undef_funcs.txt"),
                 ("build/undefined_syms_auto.txt", "build/scan_undef_syms.txt"),
                 ("src_path: src", "src_path: build/scan_src")):
        tmp = tmp.replace(a, b)
    open(f"{ROOT}/build/scan.yaml", "w").write(tmp)
    shutil.rmtree(f"{ROOT}/build/scan_asm", ignore_errors=True)
    subprocess.run([sys.executable, "-m", "splat", "split", f"{ROOT}/build/scan.yaml"], check=True,
                   stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, cwd=ROOT)
    real_glob = glob.glob
    glob.glob = lambda pat, recursive=False: real_glob(pat.replace(f"{ROOT}/asm", f"{ROOT}/build/scan_asm"), recursive=recursive)
    scan_asm()
    glob.glob = real_glob

funcs, refs = [], collections.defaultdict(set)
for l in open(CACHE):
    a, rs = l.rstrip("\n").split("\t")
    funcs.append(int(a, 16))
    refs[int(a, 16)] = {int(x, 16) for x in rs.split()}
funcs.sort()

# --- sub-split multi-name spans at each later file's first referenced string -----------------
def file_string_addr(name, lo, hi):
    rom = open(f"{ROOT}/build/eva2.rom", "rb").read()
    raw = name.replace("hahig/", "../hahig/").encode() + b"\0"
    i = rom.find(raw, lo - 0x100000, hi - 0x100000)
    return None if i < 0 else i + 0x100000

ro = []   # (start, name)
for s, e, name, names in spans:
    ro.append((s, names[0] if names else None))
    if s in SINGLE_TU or len(names) < 2:
        continue
    for n in names[1:]:
        fa = file_string_addr(n, s, e)
        # TU starts at the lowest string referenced together with its file string
        users = [f for f in funcs if fa in refs[f]] if fa else []
        lo = min((min(refs[f]) for f in users), default=fa)
        if lo and lo > ro[-1][0]:
            ro.append((lo & ~7, n))
manual = {}
text_only = []            # (text start, name): units with no .rodata (rodata_start "-")
for l in open(f"{ROOT}/config/manual_tus.txt"):
    parts = l.split("#")[0].split()
    if parts and parts[1] == "-":
        text_only.append((int(parts[2], 16), parts[0]))
        continue
    if parts:
        name, rs, ts = parts[0], int(parts[1], 16), int(parts[2], 16)
        existing = [i for i, (a, n) in enumerate(ro) if a == rs]
        if existing:                       # known TU: only override its text start
            ro[existing[0]] = (rs, name + ".c")
        else:
            ro.append((rs, name + ".c"))
        manual[name + ".c"] = ts
ro.append((SDK_RO, "sdk"))
ro.sort()
ro_starts = [a for a, _ in ro]

def tu_of_ref(v):
    return bisect.bisect_right(ro_starts, v) - 1

# --- text: candidate TU per function (majority of refs), then longest non-decreasing --------
# subsequence over address order; functions off that sequence reference other TUs' const data.
cands = []
for f in funcs:
    if f >= TEXT_END_GAME:
        cands.append((f, len(ro) - 1))
    elif refs[f]:
        cnt = collections.Counter(tu_of_ref(v) for v in refs[f])
        cands.append((f, cnt.most_common(1)[0][0]))
# patience-sort LNDS
tails, tails_i, prev = [], [], [None] * len(cands)
for i, (_, k) in enumerate(cands):
    j = bisect.bisect_right(tails, k)
    if j == len(tails):
        tails.append(k); tails_i.append(i)
    else:
        tails[j] = k; tails_i[j] = i
    prev[i] = tails_i[j - 1] if j else None
keep, i = [], tails_i[-1]
while i is not None:
    keep.append(cands[i]); i = prev[i]
keep.reverse()
print(f"functions with .rodata refs: {len(cands)}, consistent with link order: {len(keep)}")
tu_text = {}            # tu index -> first function
for f, k in keep:
    tu_text.setdefault(k, f)
for k, (a, n) in enumerate(ro):
    if n in manual:
        tu_text[k] = manual[n]
# a TU's text starts right after the previous TU's last kept function
last_of = {}
for f, k in keep:
    last_of[k] = f
fstarts = funcs
for k in sorted(tu_text):
    pk = max((p for p in tu_text if p < k), default=None)
    if pk is None or pk not in last_of:   # a manual TU with no rodata users
        continue
    after = bisect.bisect_right(fstarts, last_of[pk])
    if after < len(fstarts) and fstarts[after] < tu_text[k]:
        # unreferenced functions between two TUs: keep them with the earlier TU (unknown)
        pass

def label(k):
    a, n = ro[k]
    if n is None:
        return f"unk_{a:06x}"
    return n[:-2] if n.endswith(".c") else n

used, rows = collections.Counter(), []
for k in range(len(ro)):
    name = label(k)
    used[name] += 1
    if used[name] > 1:
        name = f"{name}_{used[name]}"
    rows.append((k, name, tu_text.get(k), ro[k][0]))

c_files, c_text_only = set(), set()
for l in open(f"{ROOT}/config/c_files.txt"):
    parts = l.split("#")[0].split()
    if parts:
        (c_text_only if parts[1:] == ["text"] else c_files).add(parts[0])
text_lines, ro_lines = [], []
for k, name, t, r in rows:
    is_c = name in c_files
    if t is not None:
        text_c = is_c or name in c_text_only
        text_lines.append(f"      - [0x{t - 0x100000:06X}, {'c' if text_c else 'asm'}, {name}]")
    ro_lines.append(f"      - [0x{r - 0x100000:06X}, {'.rodata' if (is_c or name in c_text_only) else 'rodata'}, {name}]")
for t, name in text_only:
    text_c = name in c_files or name in c_text_only
    text_lines.append(f"      - [0x{t - 0x100000:06X}, {'c' if text_c else 'asm'}, {name}]")
text_lines.sort(key=lambda l: int(l.split("[")[1].split(",")[0], 16))
if rows[0][2] != 0x100000:   # code before the first TU with rodata refs
    kind = "c" if "crt0" in c_files or "crt0" in c_text_only else "asm"
    text_lines.insert(0, f"      - [0x000000, {kind}, crt0]")

with open(f"{ROOT}/notes/tu_split.tsv", "w") as o:
    for k, name, t, r in rows:
        o.write(f"{name}\t{'%08x' % t if t else '-'}\t{r:08x}\n")
    for t, name in text_only:
        o.write(f"{name}\t{t:08x}\t-\n")

y = open(f"{ROOT}/eva2.yaml").read()
block = ("      # BEGIN TU text (tools/split.py)\n" + "\n".join(text_lines) + "\n      # END TU text\n")
y = re.sub(r"      # BEGIN TU text.*?# END TU text\n", lambda m: block, y, flags=re.S)
block = ("      # BEGIN TU rodata (tools/split.py)\n" + "\n".join(ro_lines) + "\n      # END TU rodata\n")
y = re.sub(r"      # BEGIN TU rodata.*?# END TU rodata\n", lambda m: block, y, flags=re.S)
open(f"{ROOT}/eva2.yaml", "w").write(y)
print(f"TUs: {len(rows)} rodata subsegments, {len(text_lines)} text subsegments, "
      f"{sum(1 for r in rows if r[2] is None)} TUs with no text found")
