#!/bin/bash
# wr.sh UNIT FUNC [DEPTH] : generate and run wrap variants, no write unless 0
S=/tmp/claude-1000/s/614999242243/scratchpad; cd /home/deck/eva2-decomp
.venv/bin/python $S/wrap.py $1 $2 w_$2 $3 > $S/w_$2.o 2>&1; TOP=3 timeout 55 .venv/bin/python $S/sweep.py $1 $2 < $S/gg/w_$2 2>&1 | grep "^[0-9]" >> $S/w_$2.o; cat $S/w_$2.o | cut -c1-100
