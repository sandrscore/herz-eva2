# full.sh "MSG": pre-build passes, tune the header order if a layout-sensitive function broke, build and commit
cd /home/deck/eva2-decomp; S=/tmp/claude-1000/s/614999242243/scratchpad; PY=.venv/bin/python
( $PY $S/intfix.py; $PY $S/fixsp.py; $PY $S/norm.py; $PY $S/gensrc.py; $PY tools/pgen.py battle; $PY $S/gtune2.py; bash $S/bb.sh 40 ) > $S/bb.out 2>&1
cut -c1-220 $S/bb.out | grep -v "diff=1 "; grep -n "stopped\|redefin\|conflicting\|error" $S/n.log | head
if cmp disc/PROG/BATTLE.BIN build/prog/battle.bin; then [ -n "$1" ] && bash $S/bci.sh "$1" 2>&1 | tail -3; else cmp -l disc/PROG/BATTLE.BIN build/prog/battle.bin 2>/dev/null| awk '{printf "%x\n",int(($1-1+0x1f00000)/16)}' | uniq -c | head; fi
