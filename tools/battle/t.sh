cd /home/deck/eva2-decomp; S=/tmp/claude-1000/s/614999242243/scratchpad
sed 's/@\([0-9A-F]\{5\}\)/func_battle_01F\1/g' $1 > $1.x; .venv/bin/python $S/tm.py < $1.x > $1.out; grep -v MATCH $1.out
.venv/bin/python - $1.out <<'P'
import sys,re
L=[re.match(r'(1f\w+) \d+ (.*)',l) for l in open(sys.argv[1])]; L=[m for m in L if m]
ok={m[1] for m in L if 'MATCH' in m[2]}; al={m[1] for m in L}; print('matched',len(ok),'of',len(al),'left',' '.join(sorted(al-ok)))
P
