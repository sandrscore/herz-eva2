#!/usr/bin/env python3
"""Compare each guarded draft's calls with the original's.

usage: .venv/bin/python tools/audit_calls.py [src/FILE.c ...]

For every `#ifdef NON_MATCHING` draft (all files by default) the draft is compiled with
-DNON_MATCHING and its calls are read from the object; the original's come from
asm/nonmatchings. Reports
  calls:  the sequence of call targets differs (resolved to addresses through build/eva2.map,
          config/undefined_syms.txt and config/symbol_addrs.txt, so libc names and their
          func_ aliases compare equal; run the full build first so the map is current);
  arg:    a call's argument register a0-a3 is set to a different constant on each side.
A missing or extra call is usually a draft bug (a call the original makes in each arm, or a
sum whose calls gcc reorders); a moved call is block placement. Constant-argument reports can
be false positives where a0-a3 serve as temporaries.
"""
import collections, difflib, glob, os, re, struct, sys
import concurrent.futures as cf

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
sys.path.insert(0, os.path.join(ROOT, "tools"))
import match as M  # noqa: E402
from elftools.elf.elffile import ELFFile  # noqa: E402
from elftools.elf.relocation import RelocationSection  # noqa: E402

GUARD = re.compile(r'#ifdef NON_MATCHING[^\n]*\n(?:(?!#else).)*?#else\s*\n'
                   r'(?:INCLUDE_RODATA[^\n]*\n)*INCLUDE_ASM\("([^"]+)", (\w+)\);', re.S)

addr = {}
if os.path.exists("build/eva2.map"):
    for l in open("build/eva2.map"):
        m = re.match(r"\s+0x0*([0-9a-f]+)\s+(\w+)\s*$", l)
        if m:
            addr.setdefault(m.group(2), int(m.group(1), 16))
for l in open("config/undefined_syms.txt"):
    m = re.match(r"(\w+) = (0x[0-9A-Fa-f]+|\w+);", l)
    if m:
        v = m.group(2)
        addr[m.group(1)] = int(v, 16) if v.startswith("0x") else addr.get(v, v)
for l in open("config/symbol_addrs.txt"):
    m = re.match(r"(\w+) = (0x[0-9A-Fa-f]+);", l)
    if m:
        addr.setdefault(m.group(1), int(m.group(2), 16))


def norm(n):
    if re.fullmatch(r"func_[0-9A-F]{8}", n):
        return int(n[5:], 16)
    return addr.get(n, n)


def show(x):
    return hex(x) if isinstance(x, int) else str(x)


def arg_consts(ws, k, start):
    """Constants in a0-a3 at the call at index k (its delay slot included)."""
    args = {}
    for j in range(start, min(k + 2, len(ws))):
        x = ws[j]
        o, rs, rt, rd = x >> 26, (x >> 21) & 31, (x >> 16) & 31, (x >> 11) & 31
        imm = x & 0xFFFF
        simm = imm - 0x10000 if imm & 0x8000 else imm
        if o in (1, 2, 3, 4, 5, 6, 7, 20, 21, 22, 23, 31, 40, 41, 43, 57, 63):
            continue                     # branches, jumps, stores
        dst = rd if o == 0 else rt
        val = "?"
        if o == 9 and rs == 0:
            val = simm
        elif o == 13 and rs == 0:
            val = imm
        elif o == 0 and (x & 0x3F) in (0x21, 0x25, 0x2D) and rs == 0 and rt == 0:
            val = 0
        if 4 <= dst <= 7:
            args[dst - 4] = val
    return args


def calls(ws, name_at):
    out, start = [], 0
    for k, w in enumerate(ws):
        if w >> 26 == 3 or (w >> 26 == 0 and (w & 0x3F) == 9):
            out.append((name_at(k, w), arg_consts(ws, k, start)))
            start = k + 2
    return out


def orig(path):
    ws, names = [], {}
    for l in open(path, encoding="utf-8"):
        m = re.match(r"\s*/\* [0-9A-F]+ [0-9A-F]{8} ([0-9A-F]{8}) \*/\s+(\w+)\s*(\S*)", l)
        if m:
            if m.group(2) == "jal":
                names[len(ws)] = m.group(3).rstrip(",")
            ws.append(int.from_bytes(bytes.fromhex(m.group(1)), "little"))
    return calls(ws, lambda k, w: norm(names.get(k, "?")) if w >> 26 == 3 else "jalr")


def ours(src, funcs):
    os.makedirs("build/tmp", exist_ok=True)
    obj = "build/tmp/audit_%s.o" % os.path.basename(src)
    M.compile_c(src, M.unit_cc(src), "-O2 -G0", obj)
    res = {}
    with open(obj, "rb") as fo:
        e = ELFFile(fo)
        d = e.get_section_by_name(".text").data()
        st = e.get_section_by_name(".symtab")
        rel = {}
        for sec in e.iter_sections():
            if isinstance(sec, RelocationSection) and sec.name in (".rel.text", ".rela.text"):
                for r in sec.iter_relocations():
                    if r["r_info_type"] == 4:            # R_MIPS_26
                        rel[r["r_offset"]] = st.get_symbol(r["r_info_sym"]).name
        loc = {x["st_value"]: x.name for x in st.iter_symbols() if x["st_info"]["type"] == "STT_FUNC"}
        for s in st.iter_symbols():
            if s.name in funcs:
                o, n = s["st_value"], s["st_size"]
                ws = list(struct.unpack("<%dI" % (n // 4), d[o:o + n]))

                def name_at(k, w, o=o):
                    if w >> 26 != 3:
                        return "jalr"
                    nm = rel.get(o + 4 * k, "?")
                    if nm == "":                          # local call: section-relative target
                        nm = loc.get((w & 0x3FFFFFF) << 2, "?")
                    return norm(nm)
                res[s.name] = calls(ws, name_at)
    return res


def job(f, guards):
    try:
        mine = ours(f, {fn for _, fn in guards})
    except SystemExit:
        return [f"{f}: compile failed"]
    out = []
    for d, fn in guards:
        a = orig(f"{d}/{fn}.s")
        b = mine.get(fn, [])
        ta, tb = [t for t, _ in a], [t for t, _ in b]
        if ta != tb:
            sm = difflib.SequenceMatcher(None, ta, tb, autojunk=False)
            ops = [f"{op} {','.join(map(show, ta[i1:i2]))} -> {','.join(map(show, tb[j1:j2]))}"
                   for op, i1, i2, j1, j2 in sm.get_opcodes() if op != "equal"]
            out.append(f"{f} {fn}: calls {len(ta)} vs {len(tb)}: " + " | ".join(ops))
            continue
        for i, ((t, x), (_, y)) in enumerate(zip(a, b)):
            for r in range(4):
                vx, vy = x.get(r), y.get(r)
                if isinstance(vx, int) and isinstance(vy, int) and vx != vy:
                    out.append(f"{f} {fn}: arg call #{i} ({show(t)}) a{r} original {vx} ours {vy}")
    return out


def main():
    files = sys.argv[1:] or sorted(glob.glob("src/*.c") + glob.glob("src/hahig/*.c"))
    work = collections.OrderedDict()
    for f in files:
        g = GUARD.findall(open(f, encoding="utf-8").read())
        if g:
            work[f] = g
    with cf.ThreadPoolExecutor(6) as ex:
        for lines in ex.map(lambda f: job(f, work[f]), work):
            for l in lines:
                print(l, flush=True)


if __name__ == "__main__":
    main()
