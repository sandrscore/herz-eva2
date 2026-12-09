#!/usr/bin/env python3
"""Prepare a decomp-permuter directory for one function.

usage: permute_setup.py SRC.c FUNC [--name-in-src NAME] [--cc ee-gcc2.96]
  SRC.c          C file containing the candidate (UTF-8, repo conventions)
  FUNC           target symbol, e.g. func_0016C0A8
  --name-in-src  the function's name in SRC.c if different (renamed to FUNC in base.c)

Creates build/permuter/FUNC/{base.c,target.o,compile.sh,settings.toml}; run with
  .venv/bin/python tools/decomp-permuter/permuter.py build/permuter/FUNC -j8
"""
import argparse, os, re, shutil, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OBJDUMP = f"{ROOT}/tools/bin/mips-ps2-decompals-objdump"


def target_asm(func):
    """Function body from the all-asm scan (build/scan_asm), as a standalone .s."""
    scan = f"{ROOT}/build/scan_asm/scan_text.s"
    if not os.path.exists(scan):
        subprocess.run([sys.executable, f"{ROOT}/tools/split.py", "--rescan"], check=True,
                       stdout=subprocess.DEVNULL)
    text = open(scan, encoding="utf-8").read()
    m = re.search(rf"^nonmatching {func}, [\s\S]*?^endlabel {func}\n(?:(?!\.align|nonmatching|glabel)[^\n]*\n)*",
                  text, re.M)
    if not m:
        sys.exit(f"{func} not found in {scan}")
    return '.include "macro.inc"\n.set noat\n.set noreorder\n.section .text, "ax"\n.align 3\n' + m.group(0)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("src")
    ap.add_argument("func")
    ap.add_argument("--name-in-src")
    ap.add_argument("--cc", default="ee-gcc2.96")
    a = ap.parse_args()
    d = f"{ROOT}/build/permuter/{a.func}"
    shutil.rmtree(d, ignore_errors=True)
    os.makedirs(d)

    # target.o via the normal asm path (Shift-JIS, modern as, splat macros)
    open(f"{d}/target.s", "w", encoding="utf-8").write(target_asm(a.func))
    subprocess.run([f"{ROOT}/tools/as.sh", f"{d}/target.s", f"{d}/target.o"], check=True, cwd=ROOT)

    # base.c: escaped mirror, preprocessed by the original compiler's cpp with PERMUTER defined
    subprocess.run([f"{ROOT}/.venv/bin/python", f"{ROOT}/tools/sjis_src.py", "include", "src",
                    "-o", "build/esc"], check=True, cwd=ROOT)
    src_rel = os.path.relpath(os.path.abspath(a.src), f"{ROOT}/src")
    cc = f"{ROOT}/tools/compilers/{a.cc}"
    env = dict(os.environ, COMPILER_PATH=f"{cc}/ee/bin")
    name = f"../{src_rel}" if src_rel.startswith("hahig/") else src_rel
    pre = subprocess.run([f"{cc}/bin/ee-gcc", "-E", "-P", "-DPERMUTER", "-DNON_MATCHING", f"-I{ROOT}/build/esc/include",
                          f"-I{ROOT}/build/esc/src", name], check=True, capture_output=True,
                         cwd=f"{ROOT}/build/esc/src", env=env).stdout
    # raw Shift-JIS bytes -> octal escapes (the permuter only compares code, and parses UTF-8)
    # a Shift-JIS trail byte can be '\\', '{' or '}': escape both bytes of each character
    out, i = [], 0
    while i < len(pre):
        b = pre[i]
        if 0x81 <= b <= 0x9F or 0xE0 <= b <= 0xFC:
            out.append("\\%03o" % b)
            if i + 1 < len(pre):
                out.append("\\%03o" % pre[i + 1])
            i += 2
            continue
        out.append(chr(b) if b < 0x80 else "\\%03o" % b)
        i += 1
    pre = "".join(out)
    pre = re.sub(r"\bFUN_([0-9a-fA-F]{8})\b", lambda m: "func_" + m.group(1).upper(), pre)
    if a.name_in_src:
        pre = re.sub(rf"\b{re.escape(a.name_in_src)}\b", a.func, pre)
    open(f"{d}/base.c", "w").write(pre)
    # permuter diffs whole objects: keep only the target function's body (others become prototypes)
    subprocess.run([f"{ROOT}/.venv/bin/python", f"{ROOT}/tools/decomp-permuter/strip_other_fns.py",
                    f"{d}/base.c", a.func], check=True,
                   env=dict(os.environ, PATH=f"{ROOT}/tools/shim:" + os.environ["PATH"]))

    open(f"{d}/compile.sh", "w").write(f"""#!/bin/bash
# permuter calls: compile.sh input.c -o output.o
export COMPILER_PATH={cc}/ee/bin
exec {cc}/bin/ee-gcc -c -O2 -G0 -x c "$1" -o "$3"
""")
    os.chmod(f"{d}/compile.sh", 0o755)
    open(f"{d}/settings.toml", "w").write(
        f'func_name = "{a.func}"\ncompiler_type = "gcc"\n'
        f'objdump_command = "{OBJDUMP} -drz -m mips:5900"\n')
    # sanity: base.c must compile and the permuter's scorer must run
    subprocess.run([f"{d}/compile.sh", f"{d}/base.c", "-o", f"{d}/base.o"], check=True)
    print(f"ready: {d}")


if __name__ == "__main__":
    main()
