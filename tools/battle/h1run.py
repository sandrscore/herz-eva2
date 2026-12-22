import sys,os
from concurrent.futures import ProcessPoolExecutor
S='/tmp/claude-1000/s/614999242243/scratchpad/'; sys.path.insert(0,S)
import lab
X,sel,A,B=eval(open(S+'gg/h1.py').read())
src=open(lab.ROOT+'/src/prog/free/dbgmenu.c',encoding='utf-8').read()
def one(a):
    k,i=a; t=src
    d=sel[i]
    if k==0: t=t.replace(X,"").replace(d,A+B+d)
    if k==1: t=t.replace(X,A).replace(d,B+d)
    if k==2: t=t.replace(X,B).replace(d,A+d)
    return a,lab.score('dbgmenu','func_free_01F226C0',t)[0]
if __name__=='__main__':
    lab.mirror()
    with ProcessPoolExecutor(6) as p: r=list(p.map(one,[(k,i) for k in range(3) for i in range(len(sel))]))
    r.sort(key=lambda x:x[1]); print(r[:12]); print([ (x[0],sel[x[0][1]][:60]) for x in r[:3]])
