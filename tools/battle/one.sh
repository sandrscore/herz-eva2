#!/bin/bash
# one.sh UNIT FUNC GROUPS
cd /home/deck/eva2-decomp; S=/tmp/claude-1000/s/614999242243/scratchpad
echo "== $2"; timeout 90 .venv/bin/python $S/sweep.py $1 $2 -t60 < $3 | grep -v "protos\|warning" | cut -c1-120 | head -5
