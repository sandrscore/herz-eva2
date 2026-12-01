#!/usr/bin/env python3
"""Generate build.ninja for the EVA2 decomp.

    .venv/bin/python configure.py [--split]   # --split reruns splat first
    .venv/bin/ninja                           # builds build/eva2.elf and checks the sha1

C files compile with the original Sony compiler (ee-gcc 2.96 by default, per-file
overrides in FILE_CC). splat's .s files assemble with modern decompals binutils.
"""
import argparse, os, re, subprocess, sys
import ninja_syntax

ROOT = os.path.dirname(os.path.abspath(__file__))
TOOLS = "tools/bin"
AS = f"{TOOLS}/mips-ps2-decompals-as"
LD = f"{TOOLS}/mips-ps2-decompals-ld"
OBJCOPY = f"{TOOLS}/mips-ps2-decompals-objcopy"
CC_DIR = "tools/compilers"
DEFAULT_CC = "ee-gcc2.96"
CFLAGS = "-O2 -G0"
# Per-file compiler overrides (source path relative to src/).
FILE_CC = {}
for _l in open(os.path.join(ROOT, "config", "manual_tus.txt")):
    _p = _l.split("#")[0].split()
    if len(_p) >= 4:
        FILE_CC[f"src/{_p[0]}.c"] = _p[3]
SHA1 = "c3c5b28ed6d178ec0826fb84fbae9a3b0de38d50"


def ld_inputs(ld_script):
    """Object files the generated linker script expects."""
    objs = []
    for line in open(ld_script):
        m = re.match(r"\s*(build/\S+\.o)\(", line)
        if m and m.group(1) not in objs:
            objs.append(m.group(1))
    return objs


def source_for(obj):
    """Map build/<path>.o back to its source (.s under asm/ or .c under src/)."""
    rel = obj[len("build/"):-len(".o")]
    if rel.endswith(".s") or rel.endswith(".c"):
        return rel
    for cand in (rel + ".s", rel + ".c"):
        if os.path.exists(os.path.join(ROOT, cand)):
            return cand
    return rel + ".s"


def patch_labels_inc(path):
    """splat regenerates labels.inc on every split; the EE gcc 2.9x assembler has no .aent
    (alternate-entry debug info only), so drop it from the alabel macro."""
    s = open(path).read()
    s2 = re.sub(r"\n\s*\.aent \\label\n", "\n    # .aent omitted for the EE gcc 2.9x assembler (debug info only)\n", s)
    if s2 != s:
        open(path, "w").write(s2)


def patch_ld(path):
    """Match the original ELF layout: no padding after .lit4, .sbss at 0x215800, .bss at 0x215880."""
    s = open(path).read()
    if "/* eva2-patched */" in s:
        return
    s = s.replace("""        cod_LIT4_START = .;""", """        cod_LIT4_START = .;""", 1)
    lit4_end = s.index("cod_LIT4_END = .;")
    align = s.rindex(". = ALIGN(., 16);", 0, lit4_end)
    s = s[:align] + "/* no trailing pad */" + s[align + len(". = ALIGN(., 16);"):]
    s = s.replace(".cod_bss (NOLOAD) :", ".cod_bss 0x00215800 (NOLOAD) :", 1)
    sbss_end = s.index("cod_SBSS_END = .;")
    align = s.rindex(". = ALIGN(., 16);", 0, sbss_end)
    s = s[:align] + ". = 0x80; /* .bss at 0x215880 */" + s[align + len(". = ALIGN(., 16);"):]
    bss_end = s.index("cod_BSS_END = .;")
    align = s.rindex(". = ALIGN(., 16);", 0, bss_end)
    s = s[:align] + ". = MAX(., 0x1855E0); /* original .bss ends at 0x39ade0 */" + s[align + len(". = ALIGN(., 16);"):]
    open(path, "w").write("/* eva2-patched */\n" + s)


HEADER_MARKER = "[警告] イベント処理コールバックを上書きします。"


def drop_header_block_includes():
    """splat skeletons INCLUDE_RODATA the common-header string block, but include/common.h
    already emits it (as the original headers did). Remove exactly that line when the included
    rodata is the block: warning + hhmodel.h strings (default), or the warning alone (then the
    file does not include hhmodel.h: mark it with EVA2_NO_HHMODEL)."""
    import glob
    for c in glob.glob("src/**/*.c", recursive=True):
        text = open(c, encoding="utf-8").read()
        m = re.search(r'INCLUDE_RODATA\("(asm/nonmatchings/[^"]+)", (D_[0-9A-F]{8})\);\n\n?', text)
        if not m or '#include "common.h"' not in text:
            continue
        rod = os.path.join(m.group(1), m.group(2) + ".s")
        if not os.path.exists(rod):
            continue
        strings = [x for x in re.findall(r'\.asciz "(.*)"', open(rod, encoding="utf-8").read()) if x]
        if not strings or not strings[0].startswith(HEADER_MARKER):
            continue
        hhmodel = ["hhObjectTypeGet( self ) == HHMO_OBJTYPE", "hhModelUseTexWaitSet",
                   "../hahig/hhmodel.h", "モデルオブジェクト以外が渡されました"]
        if strings[1:] == hhmodel:
            new = text[:m.start()] + text[m.end():]
        elif strings[1:] == []:
            new = (text[:m.start()] + text[m.end():]).replace(
                '#include "common.h"', '#define EVA2_NO_HHMODEL /* header block is the warning only */\n#include "common.h"', 1)
        else:
            print(f"  {c}: first rodata symbol mixes the header block with other strings; left as is")
            continue
        open(c, "w", encoding="utf-8").write(new)
        print(f"  {c}: header string block now comes from include/common.h")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--split", action="store_true")
    ap.add_argument("--fix-skeletons", action="store_true", help="only rerun the header-block cleanup")
    a = ap.parse_args()
    os.chdir(ROOT)
    if a.fix_skeletons:
        drop_header_block_includes()
        return
    if a.split or not os.path.exists("build/eva2.ld"):
        subprocess.run([OBJCOPY, "-O", "binary", "--gap-fill=0x00", "eva2.elf", "build/eva2.rom"], check=True)
        subprocess.run([sys.executable, "-m", "splat", "split", "eva2.yaml"], check=True)
        drop_header_block_includes()
    patch_labels_inc("include/labels.inc")
    patch_ld("build/eva2.ld")

    with open("build.ninja", "w") as f:
        n = ninja_syntax.Writer(f, width=120)
        n.variable("ninja_required_version", "1.3")
        n.rule("as", "tools/as.sh $in $out",
               description="AS $in")
        n.rule("cc", "tools/cc.sh $cc \"$cflags\" $in $out", description="CC $in")
        n.rule("ld", f"{LD} -EL -T build/eva2.ld -T build/undefined_syms_auto.txt "
                     f"-T build/undefined_funcs_auto.txt -T config/linker_extra.ld -T config/undefined_syms.txt "
                     f"-Map build/eva2.map --no-check-sections -o $out @$out.rsp",
               description="LD $out", rspfile="$out.rsp", rspfile_content="$in")
        n.rule("bin", f"{OBJCOPY} -O binary --gap-fill=0x00 $in $out", description="OBJCOPY $out")
        n.rule("check", f"echo '{SHA1}  $in' | sha1sum -c --quiet && echo OK: matches > $out",
               description="SHA1 $in")
        n.rule("configure", f"{sys.executable} configure.py", generator=True)

        import glob
        headers = sorted(glob.glob("include/**/*.h", recursive=True)) + ["tools/cc.sh", "tools/sjis_src.py"]
        objs = []
        for obj in ld_inputs("build/eva2.ld"):
            src = source_for(obj)
            objs.append(obj)
            if src.endswith(".c"):
                cc = FILE_CC.get(src, DEFAULT_CC)
                nm = "asm/nonmatchings/" + src[len("src/"):-2]
                n.build(obj, "cc", src, variables={"cc": cc, "cflags": CFLAGS},
                        implicit=headers + sorted(glob.glob(nm + "/*.s")))
            else:
                n.build(obj, "as", src)
        n.build("build/eva2.elf", "ld", objs,
                implicit=["build/eva2.ld", "config/linker_extra.ld", "config/undefined_syms.txt"])
        n.build("build/eva2.z", "bin", "build/eva2.elf")
        n.build("build/eva2.ok", "check", "build/eva2.z")
        n.build("build.ninja", "configure", implicit=["configure.py", "eva2.yaml", "build/eva2.ld"])
        n.default("build/eva2.ok")
    print(f"wrote build.ninja ({len(objs)} objects)")


if __name__ == "__main__":
    main()
