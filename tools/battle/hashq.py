import sys
from concurrent.futures import ProcessPoolExecutor
from collections import Counter
S='/tmp/claude-1000/s/614999242243/scratchpad/'; sys.path.insert(0,S)
import lab
T=[('dbgmenu',['func_free_01F270E0','func_free_01F2B0E0','func_free_01F22118']),('fvchrlgt',['func_free_01F64CD8']),('im0595',['func_free_01F14398']),('fm3dctrl',['func_free_01F53648']),('fmpotent',['func_free_01F42178'])]
def one(a):
    (u,fs),k=a
    src=open(f'{lab.ROOT}/src/prog/free/{u}.c',encoding='utf-8').read()
    t=''.join(f'struct pad_{i};\n' for i in range(k))+src
    return u,[(f,lab.score(u,f,t)[0]) for f in fs]
if __name__=='__main__':
    lab.mirror(); r={}
    jobs=[(t,k) for t in T for k in range(0,800,8 if t[0]!='dbgmenu' else 16)]
    with ProcessPoolExecutor(9) as p:
        for u,l in p.map(one,jobs,chunksize=3):
            for f,s in l: r.setdefault(f,Counter())[s]+=1
    for f,c in r.items(): print(f,dict(sorted(c.items())))
