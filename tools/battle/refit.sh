# refit.sh: re-fit func_battle_01F492A8's declaration order after a header change
cd /home/deck/eva2-decomp; S=/tmp/claude-1000/s/614999242243/scratchpad; PY=.venv/bin/python
$PY - <<'P'
import itertools,random
S='/tmp/claude-1000/s/614999242243/scratchpad/'
t=open(S+'hand/1f492a8.c').read(); i=t.index('    HHObject *o;') if '    HHObject *o;' in t else 0
import re
m=re.search(r'\} s;\n((?:    (?:HHObject \*o|float x, y|int \w+(?:, \w+)*);\n)+)',t); base=m[1]; D=base.splitlines(True)
random.seed(5); P=list(itertools.permutations(D)); random.shuffle(P)
open(S+'inv.txt','w').write('\n====\n'.join(base+'<<<>>>\n'+''.join(p) for p in P[:60]))
P
k=$($PY $S/invar.py src/prog/battle/bt104.c func_battle_01F492A8 $S/inv.txt | grep -m1 MATCH | cut -d' ' -f1); echo "variant $k"; $PY $S/setv.py 1f492a8 $S/inv.txt $k
