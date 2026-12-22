"""hash.py UNIT FUNC : score with dummy declarations of varying length at the top (does symbol hashing matter?)"""
import sys,re
sys.path.insert(0,'/tmp/claude-1000/s/614999242243/scratchpad'); import lab
from concurrent.futures import ProcessPoolExecutor
u,f=sys.argv[1:3]; f=lab.long(f)
t=open(f'{lab.ROOT}/src/prog/free/{u}.c',encoding='utf-8').read()
def job(n):
    d=''.join('extern int %s;\n'%('q%d_'%i+'x'*(8*(n%8)+1)) for i in range(n//8+1)) if n else ''
    return lab.score(u,f,d+t)[0],n
if __name__=='__main__':
    lab.mirror()
    from collections import Counter
    with ProcessPoolExecutor(8) as ex: R=list(ex.map(job,range(0,48)))
    print(f,Counter(r[0] for r in R),[r[1] for r in R if r[0]==min(R)[0]][:5])
