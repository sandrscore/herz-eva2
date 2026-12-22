# rob.py FILE ADDR VARFILE: replace the function in src/prog/battle/FILE by each "||"-variant tail and test it under several header orders
import sys,re,random,subprocess,os,shutil
S='/tmp/claude-1000/s/614999242243/scratchpad/'
f,a,vf=sys.argv[1:4]; H=int(sys.argv[4]) if len(sys.argv)>4 else 6
p='src/prog/battle/'+f; o=open(p).read(); G='src/prog/battle/globals.h'; g=open(G).read()
vs=open(vf).read().split('\n====\n')
m=re.search(r'\n[^\n;]*func_battle_01F%s\([^;{]*\)\n\{.*?\n\}\n'%a,o,re.S); L=[l for l in g.splitlines() if l.startswith('extern ') and '(' not in l]
if not m: m=re.search(r'\nINCLUDE_ASM\([^\n]*func_battle_01F%s\);\n'%a,o)
random.seed(9)
import difflib
def ad(out):
    A=[];B=[]
    for l in out.splitlines():
        q=re.match(r'(?:!!)?\s*[0-9a-f]{8}\s+(.*?)\s*\|\s*(.*?)\s*$',l)
        if q:
            z=lambda s:re.sub(r'^(b\w+ .*,|j )0x[0-9a-f]+|fuzzy.*',lambda k:k[1] or '',s).strip()
            A.append(z(q[1])); B.append(z(q[2]))
    n=sum(max(i2-i1,j2-j1) for t,i1,i2,j1,j2 in difflib.SequenceMatcher(None,A,B,autojunk=False).get_opcodes() if t!='equal')
    return str(n)
Hs=[g]
for _ in range(H-1):
    x=g.splitlines()
    for _ in range(12):
        q,r=random.sample(L,2); x.remove(q); x.insert(x.index(r),q)
    Hs.append('\n'.join(x)+'\n')
res=[[] for _ in vs]
try:
    for h in Hs:
        open(G,'w').write(h); ps=[]
        for i,v in enumerate(vs):
            if i>=16: ps[i-16].wait() if 0 else None
            v=re.sub(r'@([0-9A-F]{5})\b',r'func_battle_01F\1',v)
            q=f'src/prog/battle/zzr{i}.c'; open(q,'w').write(o[:m.start()]+'\n'+v.strip('\n')+'\n'+o[m.end():])
            ps.append(subprocess.Popen(['.venv/bin/python','tools/match.py',q,'func_battle_01F'+a,'-v'],stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True))
        for i,x in enumerate(ps):
            out=x.communicate()[0]; d=re.search(r'diff=(\d+)',out); res[i].append('Y' if re.search(r'^MATCH',out,re.M) else (ad(out) if d else 'E'))
finally:
    open(G,'w').write(g)
    for i in range(len(vs)):
        if os.path.exists(f'src/prog/battle/zzr{i}.c'): os.remove(f'src/prog/battle/zzr{i}.c')
for i,r in enumerate(res): print(i,' '.join(r))
