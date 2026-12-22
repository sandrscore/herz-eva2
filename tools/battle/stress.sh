# stress.sh FILE ADDR VARFILE : one line per header state (N dummy prototypes), one column per variant
S=/tmp/claude-1000/s/614999242243/scratchpad; PY=.venv/bin/python; P=src/prog/battle/protos.h; cp $P $S/p_now.h
for n in 0 1 2 3 4 5 6 7 8 10 13 17 21 29 34 43 55; do cp $S/p_now.h $P; for i in $(seq $n); do echo "extern int zz_dummy_$i(int a, int *b);" >> $P; done; $PY $S/rob.py $1 $2 $3 1 | awk '{printf "%s",($2=="Y"?"Y":"-")}'; echo " n=$n"; done; cp $S/p_now.h $P
