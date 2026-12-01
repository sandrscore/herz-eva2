#!/bin/bash
# tools/cc.sh CC "CFLAGS" in.c out.o  -- compile with an original EE compiler (+ its own assembler).
set -e
cc=$1; flags=$2; in=$3; out=$4
D=tools/compilers/$cc
export COMPILER_PATH=$PWD/$D/ee/bin
"$D/bin/ee-gcc" -c $flags -Iinclude -Isrc -MMD -MF "$out.d" -MT "$out" "$in" -o "$out"
