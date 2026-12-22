#!/bin/bash
# show.sh UNIT FUNC : guarded draft and its aligned diff
cd /home/deck/eva2-decomp; S=/tmp/claude-1000/s/614999242243/scratchpad
awk -v f="$2" '/^#ifdef NON_MATCHING/{b="";g=1} g{b=b $0 "\n"} /^#endif/{if(index(b,"INCLUDE_ASM")&&index(b,f");"))printf "%s",b; g=0}' src/prog/free/$1.c
.venv/bin/python $S/lab.py $1 $2 -${3:-400} | grep "^[!*D]" | cut -c1-90
