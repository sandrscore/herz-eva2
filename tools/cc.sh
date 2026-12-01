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
roots="include src"; [ -d "$nm" ] && roots="$roots $nm"
.venv/bin/python tools/sjis_src.py $roots -o build/esc
ln -sfn src/hahig "$R/build/esc/hahig"
rel=${in#src/}
case "$rel" in
    hahig/*) name="../$rel" ;;
    *)       name="$rel" ;;
esac
export COMPILER_PATH=$D/ee/bin
mkdir -p "$(dirname "$out")"
cd "$R/build/esc/src"
"$D/bin/ee-gcc" -c $flags -I"$R/build/esc/include" -I"$R/build/esc/src" -Wa,-I"$R/build/esc" "$name" -o "$R/$out"
