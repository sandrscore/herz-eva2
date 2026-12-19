#!/usr/bin/env python3
"""Generate build.ninja for the EVA2 decomp.

    .venv/bin/python configure.py [--split]   # --split reruns splat first
    .venv/bin/ninja                           # builds build/eva2.elf and checks the sha1

C files compile with the original Sony compiler (ee-gcc 2.96 by default, per-file
overrides in FILE_CC). splat's .s files assemble with modern decompals binutils.
"""
import argparse, glob, os, re, subprocess, sys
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


def tu_rodata_starts():
    """TU name -> .rodata start address, from the generated split in eva2.yaml."""
    out = {}
    for off, name in re.findall(r"- \[0x([0-9A-F]+), \.?rodata, ([^\]]+)\]", open("eva2.yaml").read()):
        out[name] = int(off, 16)          # ROM offset == vram - 0x100000
    return out


def drop_header_block_includes():
    """Make each C skeleton agree with its TU's real header string block (read from the ROM):
    - block = warning + hhmodel.h strings: drop splat's INCLUDE_RODATA of it (common.h emits it)
    - block = warning only: same, and mark the file EVA2_NO_HHMODEL
    - no block at the TU's rodata start: mark the file EVA2_NO_HEADER_STRINGS
    Files already marked or already without the INCLUDE_RODATA are left alone."""
    rom = open("build/eva2.rom", "rb").read()
    marker = HEADER_MARKER.encode("shift_jis")
    starts = tu_rodata_starts()
    for c in glob.glob("src/**/*.c", recursive=True):
        name = os.path.relpath(c, "src")[:-2]
        if name not in starts:
            continue
        text = open(c, encoding="utf-8").read()
        if '#include "common.h"' not in text or "EVA2_NO_HEADER_STRINGS" in text:
            continue
        has_block = rom[starts[name]:starts[name] + len(marker)] == marker
        if not has_block:
            open(c, "w", encoding="utf-8").write(text.replace(
                '#include "common.h"',
                '#define EVA2_NO_HEADER_STRINGS /* this TU has no header block */\n#include "common.h"', 1))
            print(f"  {c}: no header block in this TU; EVA2_NO_HEADER_STRINGS")
            continue
        m = re.search(r'INCLUDE_RODATA\("(asm/nonmatchings/[^"]+)", (D_[0-9A-F]{8})\);\n\n?', text)
        if not m or int(m.group(2)[2:], 16) - 0x100000 != starts[name]:
            continue                      # block include already removed
        rod = os.path.join(m.group(1), m.group(2) + ".s")
        strings = [x for x in re.findall(r'\.asciz "(.*)"', open(rod, encoding="utf-8").read()) if x]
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


def overlay(n, name, headers):
    """Rules for one mode overlay (tools/prog_split.py): its own link against the main ELF's symbols."""
    from tools.prog_split import Layout
    lay, out = Layout(name), f"build/prog/{name}"
    objs = ld_inputs(f"{out}.ld")
    # sources linked into several overlays, and the overlay's own headers
    shared = sorted(glob.glob("src/prog/*.inc.c") + glob.glob(f"src/prog/{name}/*.h"))
    for obj in objs:
        src = obj[len("build/"):-2]
        if src.startswith("src/"):
            src += ".c"
            nm = f"asm/prog/{name}/nonmatchings/{os.path.basename(src)[:-2]}"
            n.build(obj, "cc", src, variables={"cc": DEFAULT_CC, "cflags": CFLAGS},
                    implicit=headers + sorted(glob.glob(nm + "/*.s")) + shared)
        else:
            n.build(obj, "as", src + ".s")
    n.build(f"{out}.elf", "ldprog", objs, variables={"name": name},
            implicit=[f"{out}.ld", "build/eva2.elf", f"config/prog/{name}_undef.txt"])
    n.build(f"{out}.bin", "bin", f"{out}.elf")
    n.build(f"{out}.ok", "checkprog", f"{out}.bin", variables={"size": len(lay.raw), "sum": lay.sha1})
    return f"{out}.ok"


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
        if glob.glob("disc/PROG/*.BIN") and os.path.exists("build/eva2.elf"):
            subprocess.run([sys.executable, "tools/prog_split.py"], check=True)
    patch_labels_inc("include/labels.inc")
    patch_ld("build/eva2.ld")
    overlays = sorted(os.path.basename(p)[:-3] for p in glob.glob("build/prog/*.ld"))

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
        # An overlay's file ends with its last byte, before the linker's padding.
        n.rule("ldprog", f"{LD} -EL -T build/prog/$name.ld -T build/prog/${{name}}_undefined_syms.txt "
                         f"-T build/prog/${{name}}_undefined_funcs.txt -T config/prog/${{name}}_undef.txt "
                         f"-R build/eva2.elf -Map build/prog/$name.map --no-check-sections -o $out $in",
               description="LD $out")
        n.rule("checkprog", "head -c $size $in | sha1sum | grep -q $sum && echo OK: matches > $out",
               description="SHA1 $in")
        n.rule("configure", f"{sys.executable} configure.py", generator=True)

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
        oks = ["build/eva2.ok"] + [overlay(n, name, headers) for name in overlays]
        n.build("build.ninja", "configure", implicit=["configure.py", "eva2.yaml", "build/eva2.ld"]
                + [f"build/prog/{name}.ld" for name in overlays])
        n.default(oks)
    print(f"wrote build.ninja ({len(objs)} objects)")


if __name__ == "__main__":
    main()
