"""show.py UNIT FUNC...: diff lines with 2 lines of context, then the guarded source"""
import sys,re,subprocess
from concurrent.futures import ThreadPoolExecutor
S='/tmp/claude-1000/s/614999242243/scratchpad/'
def one(a):
    u,f=a.split(':')
    o=subprocess.run(['.venv/bin/python',S+'lab.py',u,f,'-600'],capture_output=True,text=True).stdout.split('\n')
    L=[l for l in o if re.match(r'^[ !MDS]',l)]
    keep=set()
    for i,l in enumerate(L):
        if l[0]!=' ': keep|=set(range(i-2,i+3))
    r='\n'.join(L[i][:84] for i in sorted(keep) if 0<=i<len(L))
    t=open(f'src/prog/free/{u}.c',encoding='utf-8').read()
    m=None
    for m in re.finditer(r'#ifdef NON_MATCHING.*?#else\n(INCLUDE_ASM\([^\n]*)',t,re.S):
        if re.search(r'\b(func_free_01F)?'+f+r'\)',m[1]): break
    return f'==== {a}\n{r}\n----\n{m[0] if m else ""}\n'
with ThreadPoolExecutor(6) as ex:
    for r in ex.map(one,sys.argv[1:]): print(r)
