#!/usr/bin/env python3
"""Overlay functions as compact assembly, with strings, data words and callee prototypes resolved.

usage: pasm.py NAME ADDR|START-END ... [-d] [-n]     e.g. pasm.py title 1f001e0 1f00440-1f00600
-d adds an m2c draft, -n leaves the prototypes out. Needs tools/prog_split.py NAME.
"""
import glob, os, re, struct, subprocess, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from prog_split import BASE, ROOT, Layout


def functions(name):
    """address -> (symbol, text of its .s block without rodata), in address order"""
    out = {}
    for path in glob.glob(f"{ROOT}/build/prog/scan/{name}/**/*.s", recursive=True):
        if "/data/" in path:
            continue
        for part in re.split(r"^(?=glabel )", open(path, encoding="utf-8").read(), flags=re.M)[1:]:
            part = re.split(r"^(?:nonmatching|\.section|dlabel) ", part, flags=re.M)[0]
            m = re.search(r"^\s*/\* [0-9A-F]+ ([0-9A-F]{8}) ", part, re.M)
            if m:
                out[int(m[1], 16)] = (part.split()[1], part)
    return dict(sorted(out.items()))


def prototypes():
    """name -> one-line signature, definitions first, then extern declarations"""
    defs, decls = {}, {}
    for path in glob.glob(f"{ROOT}/src/**/*.c", recursive=True) + glob.glob(f"{ROOT}/include/**/*.h", recursive=True):
        text = open(path, encoding="utf-8").read()
        where = os.path.relpath(path, ROOT).replace("src/", "")
        for m in re.finditer(r"^((?:[A-Za-z_][^\n;{}()=]*[\s*])?(\w+)\s*\([^;{}]*\))\s*\{", text, re.M):
            defs.setdefault(m[2], " ".join(m[1].split()) + f"  // {where}")
        for m in re.finditer(r"^extern ([^\n;{}()=]*?\b(\w+)\([^;{}]*\));[ \t]*(/\*.*?\*/)?", text, re.M):
            decls.setdefault(m[2], " ".join(m[1].split()) + ("  " + m[3] if m[3] else ""))
    return {**decls, **defs}


def literal(raw, addr):
    off = addr - BASE
    end = raw.find(b"\0", off)
    end = len(raw) if end < 0 else end
    if end - off >= 2:
        try:
            s = raw[off:end].decode("shift_jis")
            if all(c.isprintable() or c in "\n\t\u3000" for c in s):
                return '"' + s.replace("\n", "\\n") + '"'
        except UnicodeDecodeError:
            pass
    words = struct.unpack("<4I", raw[off:off + 16].ljust(16, b"\0"))
    return "[" + " ".join(f"{w:x}" for w in words) + "]"


REGS = ("zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra").split()
SAVE = re.compile(r"(addiu sp,sp,|s[dq] (?:s\d|fp|ra),\w+\(sp\)|l[dq] (?:s\d|fp|ra),\w+\(sp\)|[sl]wc1 f[23]\d,\w+\(sp\))")


def compact(name, text, lay, refs):
    lines, saved = [], set()
    for line in text.splitlines():
        m = re.match(r"\s*/\* \w+ (\w+) \w+ \*/ {1,2}( ?)(\S+)\s*(.*)", line)
        if m:
            args = re.sub(r"\s*/\*.*", "", m[4]).replace(f"_{name}_01F", "_").replace(" ", "")
            args = re.sub(r"\$(\d+)", lambda r: REGS[int(r[1])], args).replace("$", "")
            args = re.sub(rf"\.L{name}_01F", "L", args)
            args = re.sub(r"\((0x\w+)>>16\)", r"%hi(\1)", args)
            args = re.sub(r"\((0x\w+)&0xFFFF\)", r"%lo(\1)", args)
            if SAVE.match(f"{m[3]} {args}"):
                saved.add(re.split(r"[ ,]", args)[0])
                continue
            if m[3] == "nop":
                continue
            lines.append(f"  {m[1][3:]}{' +' if m[2] else '  '}{m[3]} {args}".rstrip())
            for a in re.findall(rf"D_{name}_([0-9A-F]{{8}})|jtbl_{name}_([0-9A-F]{{8}})", line):
                refs.add(int(a[0] or a[1], 16))
        elif re.match(r"\s*\.L\w+:", line):
            lines.append(line.strip().replace(f".L{name}_01F", "L"))
    frame = re.search(r"addiu +\$(?:sp|29), \$(?:sp|29), -(0x\w+)", text)
    saved = " ".join(sorted(saved - {"sp"}))
    return "\n".join(([f"  frame {frame[1]} saves {saved}"] if frame else []) + lines)


def main():
    flags = {a for a in sys.argv[1:] if a.startswith("-")}
    args = [a for a in sys.argv[1:] if not a.startswith("-")]
    name, lay = args[0], Layout(args[0])
    funcs = functions(name)
    picked = []
    for a in args[1:]:
        lo, _, hi = a.partition("-")
        lo, hi = int(lo, 16), int(hi or "0", 16)
        picked += [f for f in funcs if (lo <= f < hi if hi else f == lo)]
    protos, refs, calls = prototypes(), set(), []
    for a in picked:
        sym, text = funcs[a]
        print(f"== {sym} ({text.count('*/  ')} insns)")
        print(compact(name, text, lay, refs))
        calls += re.findall(r"(?:jal|j)\s+(\w+)", text) + re.findall(r"%lo\((func_\w+)\)", text)
        if "-d" in flags:
            with tempfile.NamedTemporaryFile("w", suffix=".s", encoding="utf-8") as f:
                f.write(text)
                f.flush()
                r = subprocess.run([sys.executable, f"{ROOT}/tools/m2c/m2c.py", "-t", "mipsee-gcc-c", f.name],
                                   capture_output=True, text=True)
                print("-- m2c\n" + r.stdout)
    print("-- data")
    for r in sorted(refs):
        print(f"{r:x}" + (f" {literal(lay.raw, r)}" if r < lay.bss else " bss"))
    if "-n" not in flags:
        print("-- callees")
        for c in dict.fromkeys(calls):
            if c in protos or name not in c:
                print(protos.get(c, c + " ?"))


if __name__ == "__main__":
    main()
