import sys; sys.path.insert(0,'/tmp/claude-1000/s/614999242243/scratchpad')
from realpos import *
t=open('src/prog/free/dbgmenu.c',encoding='utf-8').read()
setup()
try:
    with ThreadPoolExecutor(N) as p:
        print('current',good(t))
        ks=list(range(400,3200,4)); r=list(p.map(good,[''.join(f'struct pad_{i};\n' for i in range(k))+t for k in ks]))
        print('matching shifts',[k for k,g in zip(ks,r) if g],'fail',sum(g is None for g in r))
finally: cleanup()
