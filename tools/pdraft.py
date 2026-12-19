#!/usr/bin/env python3
"""Compact m2c drafts of overlay functions: prototypes, strings and EABI arguments resolved.

usage: pdraft.py NAME ADDR|START-END ... [-c]     e.g. pdraft.py free 1f001b8-1f00688
Symbols print without the overlay's name (func_02078, D_B6008); tools/pexpand.py puts it back.
-c adds casts. Functions m2c cannot do are printed as compact assembly. The draft is a reference:
check it against tools/pasm.py where a call's arguments or a type look wrong.
"""
import glob, os, re, subprocess, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pasm
from prog_split import ROOT, Layout

BUILTIN = "void char short int long float double signed unsigned const struct union enum volatile".split()


def context(protos, names):
    """C declarations m2c understands for the callees; unknown types become opaque."""
    out, types = [], set()
    for n in names:
        p = protos.get(n)
        if not p:
            continue
        p = re.sub(r"\s*(//|/\*).*", "", p)
        p = re.sub(r"\b(static|__?inline(__)?|extern)\b", "", p).strip()
        if not re.match(rf"[A-Za-z_][\w\s*]*\b{n}\s*\(", p):
            p = "int " + p
        if re.search(r"\(\s*\)$", p):
            continue            # unprototyped: leave the arguments to m2c
        for w in re.findall(r"\b([A-Za-z_]\w*)\b(?=\s*\*|\s+\w+\s*[,)\[(])", p):
            if w not in BUILTIN and w != n:
                types.add(w)
        out.append(p + ";")
    head = ["typedef float sceVu0FVECTOR[4]; typedef float sceVu0FMATRIX[4][4]; typedef unsigned int size_t;",
            "typedef struct HHObject HHObject;", "struct HHObject { " + HHOBJECT + " };"]
    head += [f"typedef struct {t} {t};" for t in sorted(types - {"HHObject"})]
    return "\n".join(head + out) + "\n"


def hhobject_fields():
    text = open(f"{ROOT}/include/hahig/hhobject.h", encoding="utf-8").read()
    body = re.search(r"typedef struct HHObject \{(.*?)\n\} HHObject;", text, re.S)
    if not body:
        return "int pad;"
    body = re.sub(r"/\*.*?\*/", "", body[1], flags=re.S)
    return " ".join(body.split())


HHOBJECT = hhobject_fields()
EABI = {f"$t{i}": f"$a{i + 4}" for i in range(4)}


def with_tables(name, text, rodata):
    """Append the jump tables a function uses, which the scan keeps in its rodata file."""
    out = re.sub(r"\$t[0-3]\b", lambda m: EABI[m[0]], text)
    for t in dict.fromkeys(re.findall(rf"jtbl_{name}_[0-9A-F]+", text)):
        m = re.search(rf"^dlabel {t}\n(?:.*\n)*?enddlabel {t}", rodata, re.M)
        if m:
            out = ".section .rodata\n" + m[0] + "\n\n.section .text\n" + out
    return out


def main():
    casts = "-c" in sys.argv
    args = [a for a in sys.argv[1:] if not a.startswith("-")]
    name, lay = args[0], Layout(args[0])
    funcs = pasm.functions(name)
    rodata = "".join(open(p, encoding="utf-8").read()
                     for p in sorted(glob.glob(f"{ROOT}/build/prog/scan/{name}/data/*.rodata.s")))
    picked = []
    for a in args[1:]:
        lo, _, hi = a.partition("-")
        lo, hi = int(lo, 16), int(hi or "0", 16)
        picked += [f for f in funcs if (lo <= f < hi if hi else f == lo)]
    protos = pasm.prototypes()
    calls, refs = [], set()
    short = lambda s: re.sub(rf"\b(func|D|jtbl)_{name}_01F", r"\1_", s)
    for a in picked:
        sym, text = funcs[a]
        n = len(re.findall(r"\*/  ", text))
        callees = list(dict.fromkeys(re.findall(r"(?:jal|j)\s+(\w+)", text)))
        calls += callees
        with tempfile.TemporaryDirectory() as d:
            open(f"{d}/f.s", "w", encoding="utf-8").write(with_tables(name, text, rodata))
            open(f"{d}/ctx.c", "w", encoding="utf-8").write(context(protos, callees + [sym]))
            cmd = [sys.executable, f"{ROOT}/tools/m2c/m2c.py", "-t", "mipsee-gcc-c", "--globals", "none", "--knr",
                   "--comment-style", "none", "--no-cache", "--context", f"{d}/ctx.c"] + ([] if casts else ["--no-casts"])
            r = subprocess.run(cmd + [f"{d}/f.s"], capture_output=True, text=True)
        out = r.stdout
        bad = "M2C_ERROR" in out or r.returncode
        out = re.sub(r"^\? .*;\n|^extern .*;\n|^static .*;\n", "", out, flags=re.M)
        for s in set(re.findall(rf"&?\bD_{name}_([0-9A-F]{{8}})\b", out)):
            v = int(s, 16)
            lit = pasm.literal(lay.raw, v) if v < lay.bss else ""
            if lit.startswith('"'):
                out = re.sub(rf"&D_{name}_{s}\b", lambda m: lit, out)
            elif v < lay.bss:
                refs.add(v)
        out = re.sub(r"\*0x([0-9A-F]{6})\b", lambda m: f"D_00{m[1]}", out)
        out = re.sub(r"^    ", "  ", short(out), flags=re.M)
        out = re.sub(r"^( +)", lambda m: m[1] if len(m[1]) < 4 else " " * (len(m[1]) // 2 + 1), out, flags=re.M)
        out = re.sub(r"(^ +M2C_ERROR\(/\* unknown instruction: [ls]d[lr].*\n)+", "    /* struct copy */\n", out, flags=re.M)
        # scalar temporaries are named after their type and register: drop their declarations
        out = re.sub(r"^  [\w ]+ \**(?:temp|var|phi)_\w+;\n", "", out, flags=re.M)
        out = re.sub(r"^\n", "", out, flags=re.M)
        print(f"// {a:x} {n} insns" + (" (m2c failed)" if bad else ""))
        print(out.strip() if not r.returncode else pasm.compact(name, text, lay, refs) + "\n" + (r.stdout + r.stderr)[:200])
    print("// data")
    for r in sorted(refs):
        print(f"//  {short(f'D_{name}_{r:08X}')} {pasm.literal(lay.raw, r)}")
    print("// callees")
    log = f"{ROOT}/build/prog/pdraft_{name}.seen"    # callees already listed once (delete to reset)
    if os.path.exists(log):
        SEEN.update(open(log).read().split())
    open(log, "a").write("\n".join(set(calls) - SEEN) + "\n")
    for c in dict.fromkeys(calls):
        if (c in protos or name not in c) and c not in SEEN:
            print("//  " + short(protos.get(c, c + " ?")))


SEEN = set()
if __name__ == "__main__":
    main()
