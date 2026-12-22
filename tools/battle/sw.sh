#!/bin/bash
# sw.sh UNIT FUNC GROUPS [TOP]
cd /home/deck/eva2-decomp; S=/tmp/claude-1000/s/614999242243/scratchpad
echo "== $2"; TOP=${4:-4} timeout 85 .venv/bin/python $S/sweep.py $1 $2 < $S/gg/$3 | grep "^[0-9]\|^missing\|^written\|^stopped"| cut -c1-100
