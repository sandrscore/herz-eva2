# vd.sh FILE.c ADDR VARFILE IDX : side-by-side of one variant tested in its real file
S=/tmp/claude-1000/s/614999242243/scratchpad; PY=.venv/bin/python
$PY - "$@" <<'P'
import sys,re
f,a,v,i=sys.argv[1:5]; o=open('src/prog/battle/'+f).read()
t=re.sub(r'@([0-9A-F]{5})\b',r'func_battle_01F\1',open(v).read().split('\n====\n')[int(i)])
m=re.search(r'\nINCLUDE_ASM\([^\n]*func_battle_01F%s\);\n'%a,o) or re.search(r'\n[^\n;]*func_battle_01F%s\([^;{]*\)\n\{.*?\n\}\n'%a,o,re.S)
open('src/prog/battle/zzv.c','w').write(o[:m.start()]+'\n'+t+'\n'+o[m.end():])
P
$PY tools/match.py src/prog/battle/zzv.c func_battle_01F$2 -v 2>&1 | grep "${G:-|}" | cut -c1-120; rm -f src/prog/battle/zzv.c
