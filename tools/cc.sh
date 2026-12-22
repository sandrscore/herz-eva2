#!/bin/bash
# tools/cc.sh CC "CFLAGS" src/<path>.c out.o -- compile with an original EE compiler and its own assembler.
# Sources are UTF-8; they are mirrored to build/esc with Shift-JIS octal escapes first.
# __FILE__ must match the original build: game files were compiled as "name.c" from the game
# directory, engine files as "../hahig/name.c" from that same directory.
set -e
cc=$1; flags=$2; in=$3; out=$4
R=$PWD
D=$R/tools/compilers/$cc
nm="asm/nonmatchings/${in#src/}"; nm="${nm%.c}"
case "$in" in src/prog/*) o=${in#src/prog/}; nm="asm/prog/${o%%/*}/nonmatchings/$(basename "$in" .c)" ;; esac
roots="include src"; [ -d "$nm" ] && roots="$roots $nm"
.venv/bin/python tools/sjis_src.py $roots -o build/esc
ln -sfn src/hahig "$R/build/esc/hahig"
rel=${in#src/}
dir=$R/build/esc/src
case "$rel" in
    prog/*)  dir=$dir/$(dirname "$rel"); name=$(basename "$rel") ;;
    hahig/*) name="../$rel" ;;
    *)       name="$rel" ;;
esac
export COMPILER_PATH=$D/ee/bin
if [ -x "$D/bin/ee-gcc" ]; then
    gcc=("$D/bin/ee-gcc")
else    # Windows builds (2.95.x): run under wine (inside the ps2dev distrobox)
    gcc=(env WINEDEBUG=-all "WINEDLLOVERRIDES=mscoree=;mshtml=" DISPLAY= wine "$D/bin/ee-gcc.exe")
fi
mkdir -p "$(dirname "$out")"
cd "$dir"
# compile to assembly, restore gcc's believed section after inline-asm blocks, then assemble
s1="$R/$out.raw.s"; s2="$R/$out.fix.s"
"${gcc[@]}" -S $flags -I"$R/build/esc/include" -I"$R/build/esc/src" "$name" -o "$s1"
"$R/.venv/bin/python" "$R/tools/fix_sections.py" "$s1" "$s2"
# hhprim uses a GP-relative .lit4 pool for float literals that need both halfwords.
# Keep the compiler at -G0 so external data still uses absolute addressing.
asflags=()
if [ "$rel" = hahig/hhprim.c ]; then
    asflags=(-Wa,-G,4)
fi
# The assembler relies on memcpy copying forwards; see tools/shim/fwdcpy.c.
LD_PRELOAD="$R/tools/shim/fwdcpy.so" "${gcc[@]}" -c $flags "${asflags[@]}" -Wa,-I"$R/build/esc" -x assembler "$s2" -o "$R/$out"
[ -n "$KEEP_S" ] || rm -f "$s1" "$s2"
