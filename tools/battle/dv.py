"""dv.py ADDR [FILE]: diff lines of a draft"""
import sys,io,os,re
full='-f' in sys.argv; AA=[x for x in sys.argv[1:] if x[0]!='-']; f=None
if len(AA)>1 and '/' in AA[1]: f=AA.pop()
sys.argv=['x']; sys.path.insert(0,'/tmp/claude-1000/s/614999242243/scratchpad')
import auto,importlib,importlib.util,subprocess
from contextlib import redirect_stdout
import match
importlib.reload(match) if 0 else None
_d=match.disasm
import runpy
auto.cl,_cl=(lambda n:None),auto.cl
real=importlib.util.spec_from_file_location('match2',auto.R+'/tools/match.py'); M2=importlib.util.module_from_spec(real); real.loader.exec_module(M2)
for x in AA:
    a=int(x,16); o=open(f or f'{auto.OUT}/{a:x}.c').read(); r=auto.comp(a,o); print('==',x,r)
    n=f'{auto.W}/battle/{a:x}'
    if r[0] not in('CERR','ERR','MATCH'):
        b=io.StringIO()
        with redirect_stdout(b): M2.match(auto.R+'/src/prog/battle/x.c',auto.F[a][0],'ee-gcc2.96','-O2 -G0',True,obj=n+'.o')
        L=b.getvalue().split('\n'); print('\n'.join(re.sub(' {4,}','   ',l) for l in L if full or l.startswith('!!') or not l.startswith(' ') and l and not l.startswith('DIFF')))
    _cl(n)
