import sys
from concurrent.futures import ProcessPoolExecutor
S='/tmp/claude-1000/s/614999242243/scratchpad/'; sys.path.insert(0,S)
import lab
src=open(f'{lab.ROOT}/src/prog/free/dbgmenu.c',encoding='utf-8').read()
def one(k): return k,lab.score('dbgmenu','func_free_01F226C0',''.join(f'struct pad_{i};\n' for i in range(k))+src)[0]
if __name__=='__main__':
    lab.mirror()
    with ProcessPoolExecutor(9) as p: r=list(p.map(one,range(0,1600,4),chunksize=4))
    ks=[k for k,s in r if s==0]; print(len(ks),'of',len(r)); 
    out=[]
    for k in ks:
        if out and k-out[-1][1]==4: out[-1][1]=k
        else: out.append([k,k])
    print(out)
