import sys
from concurrent.futures import ProcessPoolExecutor
S='/tmp/claude-1000/s/614999242243/scratchpad/'; sys.path.insert(0,S)
import lab
u,fs=sys.argv[1],sys.argv[2].split(',')
src=open(f'{lab.ROOT}/src/prog/free/{u}.c',encoding='utf-8').read()
def one(k): return k,[lab.score(u,f,''.join(f'struct pad_{"x"*(k%9)}_{i};\n' for i in range(k))+src)[0] for f in fs]
if __name__=='__main__':
    lab.mirror()
    with ProcessPoolExecutor(8) as p: r=list(p.map(one,range(40)))
    for j,f in enumerate(fs): print(f,sum(1 for _,s in r if s[j]==0),'of',len(r),'shifts match')
