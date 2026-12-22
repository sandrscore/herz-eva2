#!/bin/bash
# dv.sh UNIT FUNC GROUPS COMBO : dump passes of a variant into $S/dv
cd /home/deck/eva2-decomp; S=/tmp/claude-1000/s/614999242243/scratchpad
cp src/prog/free/$1.c $S/keep.$1.c; [ -n "$3" ] && .venv/bin/python $S/app.py $1 $2 $3 $4 >/dev/null
.venv/bin/python tools/sjis_src.py include src -o build/esc; rm -rf $S/dv; $S/dump.sh $1 $S/dv >/dev/null 2>&1; cp $S/keep.$1.c src/prog/free/$1.c
