#!/bin/bash
# sv.sh UNIT : scheduler logs of the current source into $S/sv
R=/home/deck/eva2-decomp; S=/tmp/claude-1000/s/614999242243/scratchpad; D=$R/tools/compilers/ee-gcc2.96; cd $R
.venv/bin/python tools/sjis_src.py include src -o build/esc; cp build/esc/src/prog/free/$1.c $S/sv/; cd $S/sv
COMPILER_PATH=$D/ee/bin $D/bin/ee-gcc -S -O2 -G0 -DNON_MATCHING -dS -dR -fsched-verbose=5 -I$R/build/esc/include -I$R/build/esc/src -I$R/build/esc/src/prog/free $1.c -o $1.s 2>/dev/null
