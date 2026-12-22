#!/usr/bin/env python3
"""Prepare an overlay's sources: expand short symbol names and regenerate protos.h.

usage: pgen.py NAME [OLD=NEW ...]     e.g. pgen.py free func_001B8=imInit

In src/prog/NAME, func_001B8 and D_B6000 (five digits) become func_NAME_01F001B8 and
D_NAME_01FB6000. OLD=NEW renames a symbol in the sources and records it in config/prog/NAME_syms.txt.
protos.h then declares every main ELF function the overlay calls and every function the
overlay's own C files define, so units share one set of signatures. Structures named there are
declared as opaque typedefs: a unit that needs the fields writes `struct X { ... };`.
"""
import glob, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pasm
from pdraft import BUILTIN
from prog_split import ROOT

SKIP = {"HHObject", "sceVu0FVECTOR", "sceVu0FMATRIX", "size_t", "hh_va_list", "u_long"}


def write(path, text):
    if not os.path.exists(path) or open(path, encoding="utf-8").read() != text:
        open(path, "w", encoding="utf-8").write(text)


def value_used(funcs):
    """Functions whose $v0 some caller reads: those return a value whatever the guess says."""
    used = set()
    for _, (sym, text) in funcs.items():
        code = re.findall(r"^\s*(?:/\* \w+ \w+ \w+ \*/ +(.*)|(\.L\w+):)", text, re.M)
        for i, (ins, label) in enumerate(code):
            m = re.match(r"jal\s+(\w+)", ins)
            if not m:
                continue
            for nxt, lab in code[i + 2:i + 14]:
                if lab:
                    continue
                op, _, args = nxt.partition(" ")
                args = [a.strip() for a in args.split(",")]
                store = op[0] == "s" and op in ("sw", "sh", "sb", "sd", "sdl", "sdr", "swl", "swr", "swc1") or op[0] == "b" or op in ("mtc1", "mult", "div")
                reads = args if store else args[1:]
                if any("$v0" in a for a in reads):
                    used.add(m[1])
                    break
                if args[0] == "$v0" or op in ("jal", "jalr", "j", "jr", "b"):
                    break
    return used


def main():
    name = sys.argv[1]
    src = f"{ROOT}/src/prog/{name}"
    files = sorted(glob.glob(f"{src}/*.[ch]"))
    long = lambda s: re.sub(r"\b(func|D)_([0-9A-F]{5})\b", rf"\1_{name}_01F\2", s)
    renames = dict(a.split("=") for a in sys.argv[2:])
    renames = {long(k): v for k, v in renames.items()}
    syms = f"{ROOT}/config/prog/{name}_syms.txt"
    text = open(syms, encoding="utf-8").read()
    for old, new in renames.items():
        kind = " // type:func" if old.startswith("func_") else ""
        m = re.match(r"(?:func|D)_\w+_([0-9A-F]{8})$", old)
        if m:
            text = re.sub(rf"^\w+ = 0x{m[1]};.*\n", "", text, flags=re.M) + f"{new} = 0x{m[1]};{kind}\n"
        else:
            text = re.sub(rf"^{old} =", f"{new} =", text, flags=re.M)
    write(syms, text)
    # names already given to addresses, so drafts pasted later still resolve
    known = {f"{'func' if 'type:func' in r else 'D'}_{name}_{a.upper()}": n
             for n, a, r in re.findall(r"^(\w+) = 0x(\w{8});(.*)", text, re.M)}
    known.update(renames)
    sub = lambda s: re.sub(r"\b\w+\b", lambda m: known.get(m[0], m[0]), long(s))
    defs = {}
    for path in files:
        if path.endswith("protos.h"):
            continue
        new = sub(open(path, encoding="utf-8").read())
        assert "\ufffd" not in new, f"{path}: text damaged by a lossy decoding"
        write(path, new)
        if not path.endswith(".c"):
            continue
        new = re.sub(r"/\*.*?\*/", lambda m: " " * 0, new, flags=re.S)
        for m in re.finditer(r"^((?!static|typedef|struct \w+ \{|else|extern)[A-Za-z_][^\n;{}()=]*?[\s*](\w+)\s*\(([^;{}]*)\))\s*\{", new, re.M):
            defs[m[2]] = (" ".join(m[1].split()), os.path.basename(path))
    # Declarations in the overlay's own headers win over the generated ones.
    hand, typed = set(), set()
    for path in files:
        if path.endswith(".h") and not path.endswith("protos.h"):
            header = open(path, encoding="utf-8").read()
            hand |= set(re.findall(r"^extern [^;]*?\b(\w+)\(", header, re.M))
            typed |= set(re.findall(r"^typedef struct (\w+) \1;", header, re.M))
    calls = set()
    for _, (sym, t) in pasm.functions(name).items():
        calls |= set(re.findall(r"(?:jal|j)\s+(\w+)", t)) | set(re.findall(r"%lo\((\w+)\)", t))
    main_protos = pasm.prototypes()
    own = {sym for sym, _ in pasm.functions(name).values()}
    types, out = set(), []

    def add(proto, note, shown=True):
        fn = re.search(r"(\w+)\s*\(", proto)[1]
        args = proto[proto.index("("):]
        for w in re.findall(r"\b([A-Za-z_]\w*)\b(?=\s*\*|\s+\**\w+\s*[,)\[]|\s+\**\w+\s*\()", proto.replace("struct ", "struct_")):
            if w.startswith("struct_"):
                continue
            if w not in BUILTIN and w not in SKIP and w not in typed and w != fn:
                types.add(w)
        if shown:
            out.append(f"extern {proto};".ljust(72) + f" /* {note} */")

    for c in sorted(calls):
        p = main_protos.get(c)
        if not p or name in c or c in own or c in defs or c in hand or c.startswith("D_"):
            continue
        sig, _, note = p.partition("  //" if "  //" in p else "  /*")
        if re.search(r"\(\s*\)$", sig) or not re.match(rf"[A-Za-z_][\w\s*]*[\s*]{c}\s*\(", sig) or "inline" in sig:
            continue
        add(sig.replace("extern ", "").strip(), note.replace("*/", "").strip() or "main ELF")
    n_main = len(out)
    for c in sorted(defs):
        if c in calls or c.startswith("func_"):
            add(defs[c][0], defs[c][1], c not in hand)
    n_def = len(out)
    path = f"{ROOT}/build/prog/guess_{name}.txt"
    if os.path.exists(path):
        kinds = {"s32": "int", "u32": "unsigned int", "s16": "short", "u16": "unsigned short", "s8": "char",
                 "u8": "unsigned char", "f32": "float", "void": "void", "?": "int", "s64": "long", "u64": "unsigned long"}
        kind = lambda t: "void *" if "*" in t else kinds.get(t.strip(), "int") + " "
        funcs = pasm.functions(name)
        used = value_used(funcs)
        fixed = f"{ROOT}/config/prog/{name}_types.txt"    # corrections: FUNC int|void|float ...
        rets = dict(l.split(None, 1) for l in open(fixed).read().splitlines() if l) if os.path.exists(fixed) else {}
        rets = {known.get(long(k), long(k)): v for k, v in rets.items()}
        for line in open(path, encoding="utf-8"):
            addr, ret, args = re.match(r"(\w+) (.*?) ?\((.*)\)", line).groups()
            sym = funcs.get(int(addr, 16), ("",))[0]
            if sym not in calls or sym in defs or sym in hand:
                continue
            ret = "s32" if ret == "void" and sym in used else ret
            params = [re.match(r"(.*?)\w*$", a.strip())[1] for a in args.split(",")]
            full = any(x.strip() == "f32" for x in params)
            out.append(f"extern {rets[sym] + " " if sym in rets else kind(ret)}{sym}({', '.join(kind(x).strip() for x in params) if full else ''});")
    head = ["/* Generated by tools/pgen.py: signatures of the main ELF services and of this overlay. */",
            f"#ifndef {name.upper()}_PROTOS_H", f"#define {name.upper()}_PROTOS_H", ""]
    head += [f"typedef struct {t} {t};" for t in sorted(types)]
    # Structures only known by their tag in the main sources.
    head += [f"struct {t};" for t in sorted(set(re.findall(r"\bstruct (\w+)", "\n".join(out))) - set(types))]
    text = "\n".join(head + ["", "/* main ELF */"] + out[:n_main] + ["", "/* overlay */"] + out[n_main:n_def]
                     + ["", "/* not converted yet: guessed by tools/pguess.py */"] + out[n_def:] + ["", "#endif", ""])
    write(f"{src}/protos.h", text)
    # Structures in the list are already typedefs.
    for path in files:
        if path.endswith("protos.h"):
            continue
        s = open(path, encoding="utf-8").read()
        for t in types:
            s = re.sub(rf"^typedef struct {t} \{{(.*?)^\}} {t};", lambda m: f"struct {t} {{{m[1]}}};", s, flags=re.M | re.S)
        write(path, s)
    print(f"{len(files)} files, {n_main} main and {n_def - n_main} overlay prototypes, {len(types)} types")


main()
