import re
S='/tmp/claude-1000/s/614999242243/scratchpad/'
P=open('/home/deck/eva2-decomp/src/prog/battle/protos.h').read()
main=P[P.index('#define BATTLE_PROTOS_H')+len('#define BATTLE_PROTOS_H'):P.index('/* overlay */')]
T=open(S+'types.h').read()
T=re.sub(r'(struct BtUnit \{.*?)    char x14;.*?    char x1B;[^\n]*\n',r'\1    char flag[8];                   /* +0x14 */\n',T,flags=re.S)
T=re.sub(r'(struct BtEnv \{.*?)    char x2;.*?    char x9;[^\n]*\n',r'\1    char flag[8];                   /* +0x2 */\n',T,flags=re.S)
st=set(re.findall(r'typedef struct (\w+)',T))
main='\n'.join(l for l in main.splitlines() if not (m:=re.match(r'typedef struct (\w+) \w+;',l)) or m[1] not in st)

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
main=widen(main)
B=open(S+'bprotos.h').read(); G=open(S+'bglob.h').read(); import os
ov=open(S+'ovr.h').read() if os.path.exists(S+'ovr.h') else ''
for l in ov.splitlines():
    m=re.search(r'\b(\w+)(\(|\[|;)',l)
    if m: B=re.sub(rf'^extern [^\n]*\b{m[1]}\b[^\n]*\n','',B,flags=re.M); G=re.sub(rf'^extern [^\n]*\b{m[1]}\b[^\n]*\n','',G,flags=re.M)
import subprocess
D=sorted(set(re.findall(r'\bD_00[0-9A-F]{6}\b',subprocess.run('cat '+S+'au/c/*.c',shell=True,capture_output=True,text=True).stdout)))
FH=subprocess.run('cat src/prog/free/*.h src/prog/free/*.c src/*.c include/*.h',shell=True,capture_output=True,text=True,cwd='/home/deck/eva2-decomp').stdout
out=''
for d in D:
    if re.search(rf'\b{d}\b',main+ov): continue
    m=re.search(rf'^extern [^\n(]*\b{d}\b[^\n;(]*;',FH,re.M)
    t=m[0] if m else f'extern int {d};'
    b=re.match(r'extern (?:const )?(?:volatile )?(?:struct )?(\w+)',t)[1]
    if b not in('int','unsigned','short','char','float','void','signed','long'): t=f'extern int {d};'
    out+=t+'\n'
ov+=out
TD='\n'.join(l for l in T.splitlines() if l.startswith('typedef'))+'\n'; TB='\n'.join(l for l in T.splitlines() if not l.startswith('typedef'))+'\n'
open(S+'au/btall.h','w').write('#include "hahig/hhobject.h"\ntypedef __builtin_va_list hh_va_list;\ntypedef unsigned long u_long;\n#define PI 3.1415926f\n#ifndef NULL\n#define NULL 0\n#endif\nextern void func_001051D0(const char *file, int line, const char *expr);\n'+TD+main+TB+open(S+'flags.inc').read()+ov+B+G)
