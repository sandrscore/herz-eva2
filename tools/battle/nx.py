# list unmatched functions by size
import pickle,re,glob,os
S='/tmp/claude-1000/s/614999242243/scratchpad/'
r=pickle.load(open(S+'au/res.pkl','rb')); L=[]
for f in glob.glob('asm/prog/battle/nonmatchings/*/func_battle_*.s'):
    a=int(f[-10:-2],16); x=r.get(a)
    if x and x[0][:1] and x[0][0][:5]=='MATCH': continue
    n=len(re.findall(r'^\s+/\* \w+ \w{8} \w{8} \*/',open(f).read().split('glabel',1)[-1],re.M))
    L.append((n,f'{a:x}',(x[0][:2] if x and x[0] and x[0][0] in('DIFF','SHAPE') else (x[0][:1] if x else None)),f.split('/')[-2]))
L.sort(); print(len(L)); print(' '.join(f'{n}:{a}{"" if not d else "="+d[0][0]+str(d[1] if len(d)>1 else "")}' for n,a,d,u in L))
