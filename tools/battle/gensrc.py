R='/home/deck/eva2-decomp'
"""write src/prog/battle from the matched drafts; DEMOTE set in demote.txt keeps functions as asm"""
import re,os,sys,pickle,glob,collections
S='/tmp/claude-1000/s/614999242243/scratchpad/'; R='/home/deck/eva2-decomp/'; os.chdir(R); sys.path.insert(0,'tools'); sys.path.insert(0,S)
import pasm
from prog_split import Layout
lay=Layout('battle'); F=pasm.functions('battle'); N2A={s:a for a,(s,t) in F.items()}
res=pickle.load(open(S+'au/res.pkl','rb'))
DEM=set(open(S+'demote.txt').read().split()) if os.path.exists(S+'demote.txt') else set()
GUARD={int(os.path.basename(p)[:-2],16):open(p,encoding='utf-8').read().strip('\n') for p in glob.glob(S+'guard/*.c')}
HAND={int(os.path.basename(p)[:-2],16):open(p,encoding='utf-8').read() for p in glob.glob(S+'hand/*.c')}
C={a:o for a,(x,o) in res.items() if x[0][:5]=='MATCH' and f'{a:x}' not in DEM}
C.update({a:o for a,o in HAND.items() if f'{a:x}' not in DEM})
import auto
ALIGN=set(open(S+'align.txt').read().split()) if os.path.exists(S+'align.txt') else set()
STR=re.compile(r'"(?:[^"\\]|\\.)*"')
T=open(S+'types.h').read()
T=re.sub(r'(struct BtUnit \{.*?)    char x14;.*?    char x1B;[^\n]*\n',r'\1    char flag[8];  /* +0x14 */\n',T,flags=re.S)
T=re.sub(r'(struct BtEnv \{.*?)    char x2;.*?    char x9;[^\n]*\n',r'\1    char flag[8];  /* +0x2 */\n',T,flags=re.S)
bodies={m[1]:m[0] for m in re.finditer(r'^struct (\w+) \{.*?^\};\n',T,re.S|re.M)}
bodies['BtPos']='/* A position or direction in metres. */\nstruct BtPos {\n    float x, y, z, w;\n};\n'
KW=set('if for while switch return else do case int float char short long unsigned void struct static break continue default goto sizeof'.split())
BASE={'BtUnit':'unit','BtEnv':'env','HHObject':'obj','BtPos':'pos','BtWork':'work','BtUobj':'uobj','BtStat':'stat','BtCity':'city','BtCable':'cable','BtBattery':'battery','BtUnitWork':'uw','BtNpc':'npc','BtMapView':'view','BtCmap':'cmap','BtEvfunc':'evf','BtSel':'sel','BtReport':'report','BtSmap':'smap','BtRing':'ring','BtOpera':'opera','BtAngel':'angel','BtUlist':'list','Event':'ev','HHTex':'tex','HHModel':'model','HHLight':'light','HHMaterial':'mat','BtResWork':'rw','BtBuild':'build','BtPcmis':'mis','BtEff':'eff','BtKaworu':'kaworu','BtUnitData':'data'}
def rename(o):
    """readable local names from the types"""
    i=o.index('{'); head,b=o[:i],o[i:]
    used=set(re.findall(r'\b[A-Za-z_]\w*',o)); m={}; cnt=collections.Counter()
    def pick(base,num=False):
        n=base; k=1
        while n in used or n in KW or n in m.values(): k+=1; n=f'{base}{k}'
        return n
    for t,n in re.findall(r'[(,] *((?:unsigned )?\w+ \**)(\w+)(?=[,)])',head):
        if not re.match(r'(arg|f)\d$',n): continue
        s=t.replace('*','').strip()
        if '*' in t and s in BASE: m[n]=pick(BASE[s])
        elif '*' in t and s[:2]=='Bt': m[n]=pick('self' if 'self' not in m.values() else 'info')
        elif '*' in t: m[n]=pick('p' if s!='char' else 'buf')
        elif s=='float': m[n]=pick('f')
        else: m[n]=pick(chr(ord('a')+int(re.sub(r'\D','',n))))
    loops=re.findall(r'for \((\w+) = ',b)
    for t,n,ar in re.findall(r'^    ((?:unsigned )?\w+ \**)(\w+)(\[\w+\])?;',b,re.M):
        if not re.match(r'(temp|var|sp)',n): continue
        s=t.replace('*','').strip()
        if n in loops: m[n]=pick('i' if 'i' not in m.values() else 'j' if 'j' not in m.values() else 'k'); continue
        if n[:2]=='sp': m[n]=pick('buf' if ar and s!='Event' and s[:2]!='Bt' else BASE.get(s,'local')); continue
        if '*' in t and s in BASE: m[n]=pick(BASE[s])
        elif '*' in t and s[:2]=='Bt': m[n]=pick('info')
        elif '*' in t: m[n]=pick('ptr')
        elif s=='float': m[n]=pick('val')
        else: m[n]=pick('n')
    f=lambda x:re.sub(r'(?<![\w>.])[A-Za-z_]\w*',lambda q:m.get(q[0],q[0]),x)
    out=[];p=0; o=head+b
    for q in STR.finditer(o): out+= [f(o[p:q.start()]),q[0]]; p=q.end()
    return ''.join(out+[f(o[p:])])
refs={a:re.findall(r'%(?:lo|hi)\((D_battle_\w{8})',t) for a,(s,t) in F.items()}
gl=open(S+'bglob.h').read()
for l in open(S+'ovr.h').read().splitlines():
    q=re.search(r'\b(D_battle_\w+)',l)
    if q: gl=re.sub(rf'^extern [^\n]*\b{q[1]}\b[^\n]*\n','',gl,flags=re.M)+l+'\n'
OVR=[l for l in open(S+'ovr.h').read().splitlines() if l.strip()]
PP={m[1]:([] if m[2].strip()=='void' else [x.strip() for x in m[2].split(',')]) for m in re.finditer(r'(func_battle_\w+)\((.*?)\);',open(S+'bprotos.h').read())}
PP.update({m[1]:([] if m[2].strip()=='void' else [x.strip() for x in m[2].split(',')]) for m in re.finditer(r'(func_battle_\w+)\((.*?)\);',open(S+'ovr.h').read()) if '...' not in m[2]})
undef=set(); need=set(); lits=0; nC=0
for f in glob.glob('src/prog/battle/*.c'): os.remove(f)
emitted={}; guarded={}
moved=set()
LAB=set()
for f in glob.glob('asm/prog/battle/nonmatchings/*/*.s'):
    LAB|=set(re.findall(r'^dlabel (\w+)',open(f).read(),re.M))
for u,start,ro,_ in lay.units:
    sk=open(f'{S}skel/{u}.c',encoding='utf-8').read()
    sk=re.sub(r'^void (func_battle_\w+)\(void\) \{\n\}',lambda q:f'INCLUDE_ASM("asm/prog/battle/nonmatchings/{u}", {q[1]});',sk,flags=re.M)
    fn=[N2A[x] for x in re.findall(r'INCLUDE_ASM\("[^"]+", (\w+)\)',sk)]
    owner={}
    for a in fn:
        for d in refs[a]:
            v=int(d[-8:],16)
            if 0x1f64700<=v<0x1f78f00: owner.setdefault(d,a)
    keepsym={d for a in fn if a in C for d in re.findall(r'\bD_battle_01F[67]\w{4}\b',C[a]) if 0x1f64700<=int(d[-8:],16)<0x1f78f00}
    for d in keepsym: owner.pop(d,None)
    out=[]; move={}
    mino={}
    for g in fn:
        z=[int(d[-8:],16) for d in refs[g] if owner.get(d)==g]
        z+=[int(x[-8:],16) for x in re.findall(r'^dlabel (\w+)',open(f'asm/prog/battle/nonmatchings/{u}/{F[g][0]}.s').read(),re.M)]
        mino[g]=max(z) if z else 0
    for l in dict.fromkeys(x for x in sk.split('\n') if x.startswith('INCLUDE_RODATA')):
        q=re.match(r'INCLUDE_RODATA\("[^"]+", (\w+)\)',l)
        if not q[1].startswith('D_') or owner.get(q[1]) in C: continue
        v=int(q[1][-8:],16); ow=owner.get(q[1])
        g=[x for x in fn if mino[x]>v]
        t=min([g[0]] if g else [], default=None)
        if ow is not None and (t is None or ow<t): t=ow
        if t is None: continue
        moved.add(q[1]); move.setdefault(t,[]).append((q[1],l.replace(R,'')))
    for l in sk.split('\n'):
        m=re.match(r'INCLUDE_RODATA\("[^"]+", (\w+)\);',l)
        if m:
            if owner.get(m[1]) in C: continue
            if m[1].startswith('jtbl'):
                q=re.search(r'\.Lbattle_(\w{8})',open(f'asm/prog/battle/nonmatchings/{u}/{m[1]}.s').read())
                v=int(q[1],16); own=max(x for x in fn if x<=v)
                if own in C: continue
            ow=owner.get(m[1])
            if m[1] in moved:
                continue
            out.append(l.replace(R,'')); continue
        m=re.match(r'INCLUDE_ASM\("[^"]+", (\w+)\);',l)
        if not m: out.append(l); continue
        a=N2A[m[1]]
        if a not in C:
            emb=[int(x[-8:],16) for x in re.findall(r'^dlabel (\w+)',open(f'asm/prog/battle/nonmatchings/{u}/{m[1]}.s').read(),re.M)]
            lo=min(emb) if emb else 1<<32
            mv=sorted(move.get(a,[]))
            for d,x in mv:
                if int(d[-8:],16)<lo: out+=[x,'']
            out.append(f'/*GUARD {a:x}*/' if a in GUARD else l.replace(R,'')); guarded[a]=l.replace(R,'')
            for d,x in mv:
                if int(d[-8:],16)>=lo: out+=['',x]
            for d in set(refs[a])|set(re.findall(r'%lo\((D_battle_\w{8})',open(f'asm/prog/battle/nonmatchings/{u}/{m[1]}.s').read())):
                if owner.get(d) in C or not owner.get(d) and 0x1f64700<=int(d[-8:],16)<0x1f78f00 and d not in LAB: undef.add(d)
            continue
        for d,x in sorted(move.get(a,[])): out+=[x,'']
        nC+=1; o=C[a]
        o=o.replace('__asm__(".align 3");\n\n','')
        o=o.replace('atan2f(','func_001B5378(') if 0 else o
        o=re.sub(r'^(?! )[\w ]*\b(atan2f|sqrtf|sinf|cosf)\([^\n]*;\n\n?','',o,flags=re.M).strip('\n')
        o=re.sub(r'\n\s*\n(?=    \w[^\n]*;\n)',lambda q:q[0],o)
        by={}
        for d in refs[a]:
            v=int(d[-8:],16)
            if 0x1f64700<=v<0x1f78f00:
                s=auto.lit(v)
                if s: by.setdefault(s,d)
        def sub(q):
            d=by.get(q[0])
            if d and owner.get(d) not in C: need.add(d); return d
            return q[0]
        o=STR.sub(sub,o)
        q=re.search(rf'\b{m[1]}\(([^{{]*?)\)(?=\n\{{)',o); pq=PP.get(m[1])
        if q and pq is not None:
            have=[] if q[1].strip() in('','void') else [x.strip() for x in q[1].split(',')]
            if len(pq)>len(have) and '...' not in have and not any(x.startswith('float') for x in pq): o=o[:q.start(1)]+', '.join(have+pq[len(have):])+o[q.end(1):]
        for v in set(re.findall(r'^ +(\w+) = "',o,re.M)): o=re.sub(rf'^    int \*{v};',f'    char *{v};',o,flags=re.M)  # charptr
        o='\n'.join(x for x in o.split('\n') if x.strip() or x=='')
        o=re.sub(r'\n +\n','\n',o)
        for q in re.finditer(r'^(typedef struct \{[^}]*\} (\w+);|extern \w+ (\w+)_\[\][^\n]*);?\n',o,re.M): pass
        out.append(('__asm__(".align 3");\n\n' if f'{a:x}' in ALIGN else '')+rename(o))
    t='\n'.join(out); t=re.sub(r'^\}(?=[a-zA-Z])','}\n\n',t,flags=re.M); t=re.sub(r'\n{3,}','\n\n',t).strip('\n')+'\n'
    seen=set()
    def dd(q):
        k=re.sub(r'\s+','',q[0])
        if k in seen: return ''
        seen.add(k); return q[0]
    t=re.sub(r'^(?:struct|union) \w+ \{[^\n]*\};\n|^typedef struct \{[^\n]*\} \w+;\n|^#define [^\n]*[^\\\n]\n|^static inline [^;{]*\{\n(?:[ ].*\n|\n)*\}\n',dd,t,flags=re.M); t=re.sub(r'^\}(?=[a-zA-Z])','}\n\n',t,flags=re.M); t=re.sub(r'\n{3,}','\n\n',t)
    t=t.replace('#include "common.h"','#include "common.h"\n#include "battle.h"',1)
    t=re.sub(r'/\*GUARD (\w+)\*/',lambda q:'#ifdef NON_MATCHING\n'+rename(GUARD[int(q[1],16)])+'\n#else\n'+guarded[int(q[1],16)]+'\n#endif',t)
    open(f'src/prog/battle/{u}.c','w',encoding='utf-8').write(t)
    emitted[u]=t
allc='\n'.join(emitted.values())
DEF=set(); USE=set(need)
for q in re.finditer(r'INCLUDE_(?:ASM|RODATA)\("([^"]+)", (\w+)\)',allc):
    x=open(f'{q[1]}/{q[2]}.s',encoding='utf-8').read()
    DEF|=set(re.findall(r'^dlabel (\w+)',x,re.M)); USE|=set(re.findall(r'\b(D_battle_01F6[4-9A-F]\w{3}|D_battle_01F7[0-8]\w{3})\b',x))
undef={d for d in USE if 0x1f64700<=int(d[-8:],16)<0x1f78f00 and d not in DEF}
# asm function prototypes, globals
P=open(S+'bprotos.h').read()
_ov={q[1]:l for l in OVR if (q:=re.search(r'\b(func_battle_\w+)\(',l))}
P='\n'.join(_ov.get((re.search(r'\b(func_battle_\w+)\(',l) or [0,0])[1],l) for l in P.splitlines())
cdef={F[a][0] for a in C}
pr=[l for l in P.splitlines() if re.search(r'\b(func_battle_\w+)\(',l)[1] not in cdef]
D0=set(re.findall(r'\bD_00[0-9A-F]{6}\b',allc)); hall=open(S+'au/btall.h').read()
g=[l for l in gl.splitlines() if re.search(r'\b'+re.search(r'(D_\w+)',l)[1]+r'\b',allc)]
gm=[m[0] for d in sorted(D0) if (m:=re.search(rf'^extern [^\n(]*\b{d}\b[^\n;(]*;',hall,re.M))]
g+=[f'extern char {d}[];' for d in sorted(need) if not re.search(rf'\b{d}\b',gl)]
txt=allc+'\n'.join(pr+g+gm)+'\n'.join(re.findall(r'^\w[^\n]*\)$',allc,re.M))+open(S+'flags.inc').read()
use=set(); todo=[n for n in bodies if re.search(rf'\b{n}\b',txt)]
if 'func_001596F8(c.who)->' in txt: todo.append('Chara')
while todo:
    n=todo.pop()
    if n in use: continue
    use.add(n); todo+=[m for m in bodies if m not in use and re.search(rf'\b{m}\b',bodies[n])]
order=[n for n in ['BtPos']+[m for m in re.findall(r'^struct (\w+) \{',T,re.M)] if n in use]
td=sorted(use|{x for x in re.findall(r'typedef struct (\w+)',T) if re.search(rf'\b{x}\b',txt)})
W=lambda p,t:open(p,'w',encoding='utf-8').write(t)
W('src/prog/battle/types.h','/* Structures of the battle mode. Fields are named by offset until their use is known. */\n#ifndef BATTLE_TYPES_H\n#define BATTLE_TYPES_H\n\n'+open(S+'extra.h').read()+'\n'+''.join(f'typedef struct {n} {n};\n' for n in td)+'\n'+'\n'.join(bodies[n] for n in order)+'\n#endif\n')
import os as _os
_G=gm+g
_op=_os.path.dirname(_os.path.abspath(__file__))+'/order.txt'  # persistent declaration order: new symbols go last
_nm2=lambda l:re.search(r'(D_\w+)',l)[1]
_ord=[x for x in open(_op).read().split()] if _os.path.exists(_op) else []
_pos={n:k for k,n in enumerate(_ord)}
_G=[l for l in _G if _nm2(l) in _pos and not None]+[l for l in _G if _nm2(l) not in _pos]
_G=sorted([l for l in _G if _nm2(l) in _pos],key=lambda l:_pos[_nm2(l)])+[l for l in _G if _nm2(l) not in _pos]
open(_op,'w').write('\n'.join(_ord+[_nm2(l) for l in _G if _nm2(l) not in _pos])+'\n')
W('src/prog/battle/globals.h','/* Data of the battle mode and of the main ELF used by it. */\n#ifndef BATTLE_GLOBALS_H\n#define BATTLE_GLOBALS_H\n\n'+'\n'.join(_G)+'\n\n/* functions not converted yet */\n'+'\n'.join(pr)+'\n\n#endif\n')
W('src/prog/battle/battle.h',open(S+'battle.h').read())
import subprocess as _sp
_nm=set(re.findall(r'\bD_00\w{6}\b',_sp.run([R+'/tools/bin/mips-ps2-decompals-nm',R+'/build/eva2.elf'],capture_output=True,text=True).stdout))
undef|={d for o in C.values() for d in re.findall(r'\bD_00[0-9A-F]{6}\b',o)}-_nm
W('config/prog/battle_undef.txt','/* Symbols now emitted by C but still used by INCLUDE_ASM functions, and aliases. */\n'+''.join(f'{d} = 0x{d[-8:]};\n' for d in sorted(undef)))
print('C functions',nC,'types',len(use),'undef',len(undef),'sym strings',len(need))
