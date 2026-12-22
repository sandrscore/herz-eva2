"""types.h (structs), ctx protos and globals from infer.pkl"""
import pickle,re,sys,collections,bisect
sys.path.insert(0,'tools'); sys.setrecursionlimit(99999)
import pasm
S='/tmp/claude-1000/s/614999242243/scratchpad/'
par,fields,acc,embs,strd,SEED,nargs,DA,DO=pickle.load(open(S+'infer.pkl','rb'))
def find(x):
    while par.get(x,x)!=x: x=par[x]
    return x
F=pasm.functions('battle')
U=[(int(l.split()[2],16),l.split()[1]) for l in open('config/prog/battle.txt') if l.startswith('unit')]
unit=lambda a:U[bisect.bisect(U,(a,'~'))-1][1]
cls=collections.defaultdict(list)
for x in par: cls[find(x)].append(x)
import json
INT=set(map(tuple,json.load(open(S+'ints.json'))))
name=dict(SEED); cnt=collections.Counter()
def cap(u): return 'Bt'+u[2].upper()+u[3:] if u.startswith('bt') and u[2:] else 'Bt'+u.capitalize()
order=[]
for r,xs in cls.items():
    if r in name: continue
    a=acc.get(r,{}); fs=sorted({int(x[1][-8:],16) for x in xs if x[0] in('arg','ret') and x[1].startswith('func_battle')})
    mem=sorted(int(x[1][9:17],16) for x in xs if x[0] in('mem','adr') and x[1].startswith('D_battle'))
    ST=[k for k in strd.get(r,()) if k>=8]
    if not (fs or mem) or len(a)<1 or (not any(o for o in a) and not ST): continue
    if set(a)<= {0,4,8,12} and all(set(c)<={'lwc1','swc1'} for c in a.values()): name[r]='BtPos'; continue
    if fs: u=collections.Counter(unit(f) for f in fs).most_common(1)[0][0]
    else:
        u=None
        for f,(s,t) in F.items():
            if f'{mem[0]:08X}' in t: u=unit(f); break
        u=u or 'bt'
    order.append((fs[0] if fs else 9e9,mem[0] if mem else 0,r,u))
HO={0x80,0x84,0x88,0xA0,0xA4,0xA8,0x104,0xE4,0xF4,0xEC}
for r,xs in cls.items():
    a=set(acc.get(r,()))
    if r not in name and not any(z[2]==r for z in order) and a and any(a):
        if a<=HO|{0,4,8,0xc,0xd0,0xd8,0xe0,0xe8,0xfc} and a&HO: name[r]='HHObject'; continue
        order.append((9e9,0,r,'btref'))
    elif r not in name and a and len(a&HO)>=2 and max(a)<=0x10c and (0x104 in a or 0x84 in a and 0x80 in a) and not a-HO-{0,4,8,0xc,0xd0,0xd8,0xe0,0xe8,0xfc}:
        name[r]='HHObject'; order=[z for z in order if z[2]!=r]
for _,_,r,u in sorted(order,key=lambda z:(z[0],z[1])):
    cnt[u]+=1; name[r]=cap(u)+('Info' if cnt[u]==1 else f'Info{cnt[u]}')
SIZES={'Event':0x80,'BtUlist':0x44,'BtUnit':0xB0,'BtUobj':0x4C,'BtEnv':0x288}
OVR={}
exec(open(S+'ovf.py').read())
EXTRA=json.load(open(S+'extra.json')) if __import__('os').path.exists(S+'extra.json') else {}
kinds={"s32":"int","u32":"unsigned int","s16":"short","u16":"unsigned short","s8":"char","u8":"unsigned char","f32":"float","s64":"long","u64":"unsigned long"}
KIND={'lb':('char',1),'sb':('char',1),'lbu':('unsigned char',1),'lh':('short',2),'sh':('short',2),'lhu':('unsigned short',2),'lw':('int',4),'sw':('int',4),'lwc1':('float',4),'swc1':('float',4),'ld':('long',8),'sd':('long',8)}
layout={}; size={}
for r,n in name.items():
    if n in('HHObject','BtPos') or n in SIZES: continue
    top=max(list(acc.get(r,{0:0}))+[0]); ks=sorted(k for k in strd.get(r,()) if k>top and k%4==0 and k>=8)
    if ks: SIZES[n]=ks[0]

def ptr(t):
    r=find(t)
    return name.get(r)
LSZ=json.load(open(S+'lsz.json')) if __import__('os').path.exists(S+'lsz.json') else {}
ARR={}
NM={}
def build(r):
    if not NM: NM.update({v:k for k,v in name.items()})
    n=name[r]
    if n in layout or n in('HHObject','BtPos'): return
    layout[n]=None
    a=acc.get(r,{}); f=fields.get(r,{}); cand={}
    una={o for o,c in a.items() if 'ldr' in c or 'sdr' in c}
    for o in sorted(una):
        if o+8 in una and o-8 not in cand: cand[o]=('BtPos',16,9)
    for o,c in a.items():
        if o<0: continue
        w=collections.Counter()
        for op,k in c.items():
            if op in KIND: w[KIND[op][1]]+=k
        if not w: continue
        sz=w.most_common(1)[0][0]; ops={op for op in c if op in KIND and KIND[op][1]==sz}
        if sz==1: t='unsigned char' if not ops&{'lb'} and 'lbu' in ops else 'char'
        elif sz==2: t='unsigned short' if not ops&{'lh'} and 'lhu' in ops else 'short'
        elif sz==4:
            fl=sum(c.get(x,0) for x in('lwc1','swc1')); it=sum(c.get(x,0) for x in('lw','sw'))
            t='float' if 'lwc1' in c and fl>=it or fl>it else 'int'
            if t=='int' and o in f and ('fld',n,o) not in INT:
                p=ptr(f[o]); t=p+' *' if p else 'int'
        else: t='long'
        cand.setdefault(o,(t,sz,sum(w.values())))
    for o,t in embs.get(r,{}).items():
        p=ptr(t)
        if p and p not in('HHObject',n) and o>0 and p!='BtPos' and find(t) in SEED:
            build(find(t))
            if layout.get(p): cand[o]=(p,size[p],99)
    for o,t in EXTRA.get(n,{}).items():
        o=int(o)
        if '(*)' in t: cand[o]=('FN',4,60); continue
        if t in NM and t!=n and o>0:
            build(NM[t])
            if layout.get(t) or t=='BtPos': cand[o]=(t,16 if t=='BtPos' else size[t],50); continue
        t=re.sub(r'\b('+'|'.join(kinds)+r')\b',lambda m:kinds[m[1]],t); 
        if '?' in t or 'void' in t or o>=SIZES.get(n,1<<20): t='int' if '?' in t and '*' in t or 'void *' in t else None
        if not t or o in cand and 0: continue
        z={'char':1,'unsigned char':1,'short':2,'unsigned short':2,'long':8,'unsigned long':8}.get(t,4)
        if '*' not in t and t not in('int','float','unsigned int','char','unsigned char','short','unsigned short','long','unsigned long'): continue
        cand.setdefault(o,(t,z,1))
    for k,(o,t,z) in OVR.get(n,{}).items() if n in OVR else []: pass
    for o,t,z,*ar_ in OVF.get(n,[]):
        for q in list(cand):
            if o<=q<o+z: del cand[q]
        cand[o]=(t,z,999)
        if ar_: ARR[(n,o)]=ar_[0]
    for o in list(cand):
        if o>=SIZES.get(n,1<<20): del cand[o]
    # resolve overlaps: heavier wins
    used=[]; out={}
    for o,(t,sz,w) in sorted(cand.items(),key=lambda z:(-z[1][2],z[0])):
        if any(o<b and a_<o+sz for a_,b in used) or (n,o) not in ARR and o%min(sz,4 if t.startswith('Bt') and '*' not in t or t=='BtPos' else sz): continue
        used.append((o,o+sz)); out[o]=(t,sz)
    L=[];at=0
    for o,(t,sz) in sorted(out.items()):
        if o>at: L.append(f'    char pad{at:X}[0x{o-at:X}];')
        if t.startswith('FN:'): L.append('    '+t[3:]+';'); at=o+sz; continue
        if t=='FN': L.append(f'    void (*x{o:X})();'); at=o+sz; continue
        L.append(f'    {t}{"" if t.endswith("*") else " "}x{o:X}{f"[{ARR[(n,o)]}]" if (n,o) in ARR else ""};' + ('' if o==0 else f'  /* +0x{o:X} */' if len(out)>6 else '')); at=o+sz
    size[n]=(at+3)&~3; layout[n]=L
    if n in LSZ and n not in SIZES and LSZ[n]>size[n]: SIZES[n]=LSZ[n]
SIZES={'BtUnit':0xB0,'BtUobj':0x4C,'BtEnv':0x288}
order=sorted(name,key=lambda r:(r not in SEED,name[r]))
for r in order: build(r)
seen=[]
def emit(n):
    return
names=[n for n in layout if layout[n] is not None]
# embedded first
dep=lambda n:[m for m in names if m!=n and any(re.match(rf'    {m} x',l) for l in layout[n])]
out=[];done=set()
def go(n):
    if n in done: return
    done.add(n)
    for m in dep(n): go(m)
    L=list(layout[n])
    if n in SIZES and size[n]<SIZES[n]: L.append(f'    char pad{size[n]:X}[0x{SIZES[n]-size[n]:X}];')
    out.append(f'struct {n} {{'+(f'    /* 0x{SIZES[n]:X} */' if n in SIZES else '')+'\n'+'\n'.join(L)+'\n};\n')
for n in names: go(n)
td='\n'.join(f'typedef struct {n} {n};' for n in sorted(names))+'\ntypedef struct BtPos { float x, y, z, w; } BtPos;\n'+open(S+'extra.h').read()
# float returns from use: $f0 read after a call before being written
FR=collections.Counter(); IR=collections.Counter()
for a,(sy,t) in F.items():
    LL=[l.split('*/',1)[1].split() for l in t.split('\n') if l.strip().startswith('/*') and '*/' in l]
    for i,l in enumerate(LL):
        if l and l[0]=='jal':
            for q in LL[i+2:i+14]:
                if not q or q[0] in('jal','j','jr','jalr','b') : break
                rg=[x.strip(',') for x in q[1:]]
                if q[0]=='.word' and 'f0#' in ' '.join(q): FR[l[1]]+=1; break
                if q[0]=='.word': continue
                if q[0]=='mtc1' and rg[1]=='$f0': break
                if '$f0' in (rg if q[0] in('swc1','mfc1') or q[0].startswith('c.') else rg[1:]): FR[l[1]]+=1; break
                if '$f0' in rg[:1]: break
# argument evidence from call sites
ARS=['$a0','$a1','$a2','$a3','$t0','$t1','$t2','$t3']
EV=collections.defaultdict(list)
for a,(sy,t) in F.items():
    LL=[(l.split('*/',1)[1].split(None,1)+[''])[:2] for l in t.split('\n') if l.strip().startswith('/*') and '*/' in l and l.split('*/',1)[1].strip()]
    wr=set(); rd=set(); first=True; i=0
    def one(op,ar):
        A=[x.strip() for x in ar.split(',')] if ar else []
        st=op in('sw','sb','sh','sd','swc1','sdl','sdr','swl','swr','sq') or op[0]=='b' or op in('mtc1','mult','div','j','jr')
        dst=None if st or not A else A[0]
        src=' '.join(A if st else A[1:])
        for r in ARS:
            if r in src: rd.add(r)
        if op=='mfc1' : dst=A[0]
        if dst in ARS: wr.add(dst); rd.discard(dst)
    while i<len(LL):
        op,ar=LL[i]
        if op in('jal','j') and ar.startswith('func') or op=='jalr':
            if i+1<len(LL): one(*LL[i+1])
            if op!='jalr' and 'battle' in ar:
                n=0
                while n<8 and (ARS[n] in wr or first): n+=1
                x=0
                for k in range(8):
                    if ARS[k] in wr and ARS[k] not in rd: x=k+1
                EV[ar].append((n,x))
            wr=set(); rd=set(); first=False; i+=2; continue
        one(op,ar); i+=1
ARGN={f:min(min(n for n,x in v),max(x for n,x in v)) for f,v in EV.items()}
# prototypes
kinds={"s32":"int","u32":"unsigned int","s16":"short","u16":"unsigned short","s8":"char","u8":"unsigned char","f32":"float","s64":"long","u64":"unsigned long"}
sys.argv=['x','battle']
P={}
DEFN={}
import os
if os.path.exists(S+'au/res.pkl'):
    for a_,(x_,o_) in pickle.load(open(S+'au/res.pkl','rb')).items():
        if x_[0][:5]=='MATCH':
            h_=re.search(r'(func_battle_\w+)\(([^{]*?)\)\n\{',o_)
            if h_ and h_[2].strip() not in('','void'): DEFN[h_[1]]=h_[2].count(',')+1
OWN={}
CAP=json.load(open(S+'cap.json')) if __import__('os').path.exists(S+'cap.json') else {}
UNSET=json.load(open(S+'unset.json')) if __import__('os').path.exists(S+'unset.json') else {}
RET=json.load(open(S+'ret.json')) if __import__('os').path.exists(S+'ret.json') else {}
import importlib.util
src=open('tools/pgen.py').read(); ns={}
i=src.index('def value_used'); j=src.index('\n\n\n',i); exec('import re\n'+src[i:j],ns)
used=ns['value_used'](F)
for l in open('build/prog/guess_battle.txt'):
    m=re.match(r'(\w+) (.*?) ?\((.*)\)',l); sym=F[int(m[1],16)][0]; ret=m[2].strip()
    pr=name.get(find(('ret',sym))) if ('ret',sym) in par and ('ret',sym) not in INT else None
    if pr and ret!='void': rt=pr+' *'
    elif '*' in ret: rt='void *' if 'HHObject' not in ret else 'HHObject *'
    elif ret=='f32': rt='float '
    elif ret=='void' and sym not in used: rt='void '
    else: rt={'f32':'float'}.get(ret,'int')+' '
    args=[]
    for q in m[3].split(','):
        q=q.strip()
        if q in('void','','...'): continue
        k=re.search(r'arg(\d+)',q)
        if q.startswith('f32'): args.append('float f'+str(len(args))); continue
        if k and ('arg',sym,int(k[1])) in INT and '*' not in q: args.append(f'int arg{k[1]}' if q.split()[0] in('s32','?','u32') else f'{kinds.get(q.split()[0],"int")} arg{k[1]}'); continue
        if q.startswith('f32') : args.append('float f'+str(len(args))); continue
        t=None
        if k and ('arg',sym,int(k[1])) in par: t=name.get(find(('arg',sym,int(k[1]))))
        if t: args.append(f'{t} *arg{k[1]}')
        elif '*' in q:
            b=q.split('*')[0].strip(); b=kinds.get(b,'HHObject' if b=='HHObject' else 'void'); args.append(f'{b} *arg{k[1] if k else len(args)}')
        else: args.append(f'{kinds.get(q.split()[0],"int") if q.split()[0]!="?" else "int"} arg{k[1] if k else len(args)}')
    fl=[x for x in args if x.startswith('float ')]
    have={int(re.search(r'arg(\d+)$',x)[1]):x for x in args if not x.startswith('float ') and re.search(r'arg(\d+)$',x)}
    own=max(list(have)+[-1])
    OWN[sym]=max(own,ARGN.get(sym,0)-1)
    need=max(list(have)+[UNSET.get(sym,-1)]) if have or sym in UNSET else -1
    need=max(min(need,max(own,CAP.get(sym,9))),ARGN.get(sym,0)-1,DEFN.get(sym,0)-1)
    if not fl:
        args=[]
        for k in range(need+1):
            t=have.get(k)
            if not t:
                t=name.get(find(('arg',sym,k))) if ('arg',sym,k) in par and ('arg',sym,k) not in INT else None
                t=f'{t} *arg{k}' if t else f'int arg{k}'
            args.append(t)
    if sym in RET: rt=RET[sym]+('' if RET[sym].endswith('*') else ' ')
    if FR[sym]: rt='float '
    P[sym]=f'{rt}{sym}({", ".join(args) or "void"})'
# globals
from prog_split import Layout
lay=Layout('battle')
def lit(v):
    if v<0x1f64700 or v>=0x1f78f00 or v%8: return None
    raw=lay.raw[v-0x1f00000:]; e=raw.find(b'\0'); b=raw[:e]
    if e==0: return '""'
    try: s=b.decode('cp932')
    except: return None
    if len(b)<3 and not (s.isprintable() or s.strip()==''): return None
    if any(ord(c)<32 and c not in '\n\t\r\x1b\x01\x02\x03\x04\x05\x06\x16\x17\x0e\x0f' or ord(c)==127 for c in s): return None
    if len(b)<8 and sum(ord(c)<32 for c in s)>1 and not s.endswith('\n') and not any(ord(c)>255 for c in s): return None
    E={'\\':'\\\\','"':'\\"','\n':'\\n','\t':'\\t','\r':'\\r'}
    return '"'+''.join(E.get(c) or (c if ord(c)>=32 else '\\%03o'%ord(c)) for c in s)+'"'
G={}
NOSC=set(open(S+'nosc.txt').read().split()) if __import__('os').path.exists(S+'nosc.txt') else set()
ref=collections.defaultdict(collections.Counter); addr=collections.Counter()
for a,(s,t) in F.items():
    for m in re.finditer(r'\*/\s+(\w+)\s+\S+, %lo\((D_battle_\w{8})\)\(',t): ref[m[2]][m[1]]+=1
    for m in re.finditer(r'\*/\s+addiu\s+\S+, \S+, %lo\((D_battle_\w{8})\)',t): addr[m[1]]+=1
for d in sorted(set(ref)|set(addr)):
    v=int(d[-8:],16)
    if 0x1f64700<=v<0x1f78f00:
        if lit(v) is None and ref.get(d): G[d]=f'extern {KIND[max((o for o in ref[d] if o in KIND),key=lambda o:ref[d][o],default="lw")][0]} {d};'
        elif lit(v) is None: G[d]=f'extern char {d}[];'
        continue
    c=ref.get(d,{}); t=None
    if ('mem',d) in par and ('mem',d) not in INT and name.get(find(('mem',d))) and 'lw' in c: t=name[find(('mem',d))]+' *'; G[d]=f'extern {t}{d};'; continue
    if DA.get(('adr',d))=={0} and d not in NOSC and not strd.get(('adr',d)):
        op=next((o for o in DO[('adr',d)] if o in KIND),None); r0=fields.get(find(('adr',d)),{}).get(0)
        if op:
            t=KIND[op][0]
            if t=='int' and r0 and name.get(find(r0)): t=name[find(r0)]+' *'
            G[d]=f'extern {t}{"" if t[-1]=="*" else " "}{d};'; continue
    if ('adr',d) in par and name.get(find(('adr',d))) and name[find(('adr',d))]!='HHObject': G[d]=f'extern {name[find(("adr",d))]} {d}[];'; continue
    ops=[o for o in c if o in KIND]
    if ops:
        op=max(ops,key=lambda o:c[o]); k,sz=KIND[op]
        if sz<4: k=k.replace('unsigned ','') if any(o in c for o in('lb','lh')) else k
        G[d]=f'extern {k} {d};' if not addr.get(d) else f'extern {k} {d}[];'
    else: G[d]=f'extern int {d}[];'
_o='\n'.join(out); _m=re.search(r'^struct Event \{.*?^\};',_o,re.S|re.M)
if _m:
    f_={int(q[2],16):q[1].strip() for q in re.finditer(r'^    ([\w ]+?\**) ?x([0-9A-F]+);',_m[0],re.M)}
    b_=''.join(f'    {f_.get(k,"int")}{"" if f_.get(k,"int")[-1]=="*" else " "}x{k:X};\n' for k in range(0,0x80,4))
    out=[_o.replace(_m[0],'struct Event {\n'+b_+'};')]
_x='\n'.join(out)
td+='\ntypedef struct BtMenu BtMenu;'
_x+='\nstruct BtMenu {\n    char *x0;\n    void (*x4)(void);\n};\n'
import post as _p
_p.S=S
PADS={'BtWork':0x180,'BtUobj':0x4C}
open(S+'types.h','w').write(td+'\n'+_x); _p.SZ={k:v for k,v in _p.SZ.items() if k in _p.SCAL or k in('BtPos','HHObject','BtCell','BtPresent')}
open(S+'bglob.h','a').close(); _p.load()
for n_,z_ in PADS.items():
    if n_ in _p.SZ and _p.SZ[n_]<z_: _x=re.sub(rf'(^struct {n_} \{{.*?)^\}};',lambda m:m[1]+f'    char pad{_p.SZ[n_]:X}[0x{z_-_p.SZ[n_]:X}];\n}};',_x,count=1,flags=re.S|re.M)
out=[_x]
open(S+'types.h','w').write(td+'\n'+'\n'.join(out))
T_={s:t for a,(s,t) in F.items()}
for k_ in P:
    if 'float f15' in P[k_] or 'float f14' in P[k_]:
        rg=sorted(int(x)-4 for x in re.findall(r'\bsd\s+\$(\d+), 0x\w+\(\$sp\)',T_[k_]) if 4<=int(x)<=11)
        h_,a_=P[k_].split('(',1); hv={int(q[1]):x.strip() for x in a_[:-1].split(',') if (q:=re.search(r'arg(\d)$',x.strip()))}
        if rg: P[k_]=h_+'('+', '.join(hv.get(i,f'int arg{i}').replace('long','int') for i in range(rg[0]))+', ...)'
for k_ in P: P[k_]=re.sub(r'(?:, long arg\d)+(?:, float f\d+){6,}\)$',', ...)',P[k_])
for k_ in P:
    if '...' in P[k_]:
        h_,a_=P[k_].split('(',1); a_=[x.strip() for x in a_[:-1].split(',')][:-1]; hv={int(re.search(r'arg(\d)',x)[1]):x for x in a_}
        lg=[i for i,x in hv.items() if x.startswith('long')]; top_=min(lg) if lg else max(hv)+1
        P[k_]=h_+'('+', '.join(hv.get(i,f'int arg{i}') if not hv.get(i,'').startswith('long') else 'int arg'+str(i) for i in range(top_+(1 if lg else 0)))+', ...)'
for k_ in P: P[k_]=re.sub(r'\b(?:unsigned )?(?:char|short) (arg\d)',r'int \1',P[k_])
VA=set(json.load(open(S+'va.json'))) if __import__('os').path.exists(S+'va.json') else set()
open(S+'bprotos.h','w').write('\n'.join('extern '+p+';' for p in P.values())+'\n')
open(S+'bglob.h','w').write('\n'.join(G.values())+'\n')
json.dump(OWN,open(S+'own.json','w')); print(len(names),len(P),len(G))
