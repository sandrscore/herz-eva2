# cnt.sh VARFILE IDXFILE IDX... : first-pass loop size and number of moved constants
S=/tmp/claude-1000/s/614999242243/scratchpad; PY=.venv/bin/python; v=$1; x=$2; shift 2
cp $S/a.t $S/keep363.t
for i in "$@"; do $PY $S/pick.py $v $i | sed 's/@\([0-9A-F]\{5\}\)/func_battle_01F\1/g; s/(BtMiscInfo \*)/(void *)/' | sed 's/struct Cell c\[4\]/struct Cell { short x, z; } c[4]/' > $S/hand_1f36360.t; $PY $S/ldump2.py 1f36360 L | grep -i "error\|undecl\|parse"; echo "$i $(sed -n $((i+1))p $x) $(awk '/^;; Function/{p=0} /^;; Function func_battle_01F36360/{p=1} p' $S/ld/x.c.09.loop | grep "^Loop from\|moved to" | sed 's/Loop from.*: \([0-9]*\) real.*/L\1/; s/.*moved.*/m/' | tr '\n' ' ')"; done
cp $S/keep363.t $S/hand_1f36360.t
