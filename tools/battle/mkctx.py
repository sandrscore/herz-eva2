import re,sys
sys.path.insert(0,'tools'); import pasm
from pdraft import context,HHOBJECT
S='/tmp/claude-1000/s/614999242243/scratchpad/'
F=pasm.functions('battle')
P={k:v for k,v in pasm.prototypes().items() if 'battle' not in k}
names=sorted({c for s,t in F.values() for c in re.findall(r'(?:jal|j)\s+(\w+)',t) if 'battle' not in c})
c=context(P,names)

import json as _j
def widen(t):
    try: MW=_j.load(open(S+'mw.json')); CAP=_j.load(open(S+'cap.json'))
    except: return t
    for f,n in MW.items():
        n=min(n,CAP.get(f,9)+1)
        def r(m):
            a=[x for x in m[2].split(',') if x.strip() and x.strip()!='void']
            if '...' in m[2] or len(a)>=n: return m[0]
            return m[1]+', '.join([x.strip() for x in a]+[f'int ex{k}' for k in range(len(a),n)])+')'
        t=re.sub(rf'^([^\n(]*\b{f}\()([^)\n]*)\)',r,t,count=1,flags=re.M)
    return t
c=widen(c)
ov=open(S+'ovr.h').read() if __import__('os').path.exists(S+'ovr.h') else ''
T=open(S+'types.h').read(); B=open(S+'bprotos.h').read(); G=open(S+'bglob.h').read()
for l in ov.splitlines():
    m=re.search(r'\b(\w+)(\(|\[|;)',l)
    if m: B=re.sub(rf'^extern [^\n]*\b{m[1]}\b[^\n]*\n','',B,flags=re.M); G=re.sub(rf'^extern [^\n]*\b{m[1]}\b[^\n]*\n','',G,flags=re.M)
st=set(re.findall(r'typedef struct (\w+)',T))
c=c.replace('typedef struct sceVu0FMATRIX sceVu0FMATRIX;','').replace('typedef struct sceVu0FVECTOR sceVu0FVECTOR;','').replace('typedef struct size_t size_t;','').replace('typedef struct u_long u_long;','typedef unsigned long u_long;')
c='\n'.join(l for l in c.splitlines() if not any(re.match(rf'typedef struct {x} {x};',l) for x in st))
TD='\n'.join(l for l in T.splitlines() if l.startswith('typedef'))+'\n'; TB='\n'.join(l for l in T.splitlines() if not l.startswith('typedef'))+'\n'
open(S+'au/ctx.c','w').write(re.sub(r'/\*.*?\*/','',TD+c+'\n'+TB+'\n'+ov+'\n'+B+'\n'+G).replace('extern ',''))
