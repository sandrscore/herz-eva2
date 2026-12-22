# fs.py UNIT FUNC,FUNC.. GROUPS : score several functions per variant (single group list); prints best, never writes
import sys,os,itertools
from concurrent.futures import ProcessPoolExecutor
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import lab
unit,funcs,gf=sys.argv[1:4]; funcs=funcs.split(',')
src=open(f'{lab.ROOT}/src/prog/free/{unit}.c',encoding='utf-8').read()
g=eval(open(gf).read())
def one(c):
    t=src
    for k,(o,ns) in zip(c,g):
        if k: assert t.count(o)==1,o[:60]; t=t.replace(o,ns[k-1])
    return c,[lab.score(unit,f,t)[0] for f in funcs]
if __name__=='__main__':
    lab.mirror(); cs=list(itertools.product(*[range(len(n)+1) for _,n in g]))
    with ProcessPoolExecutor(6) as p: r=list(p.map(one,cs,chunksize=2))
    r.sort(key=lambda x:sum(x[1]))
    for c,s in r[:int(os.environ.get('TOP','8'))]: print(c,s)
