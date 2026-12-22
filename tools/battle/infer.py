S='/tmp/claude-1000/s/614999242243/scratchpad/'
import sys,re,collections,pickle
sys.path.insert(0,'tools'); import pasm
sys.setrecursionlimit(100000)
F=pasm.functions('battle')
par={}; fields=collections.defaultdict(dict); acc=collections.defaultdict(lambda:collections.defaultdict(collections.Counter)); embs=collections.defaultdict(dict)
strd=collections.defaultdict(set)
def find(x):
    r=x
    while par.setdefault(r,r)!=r: r=par[r]
    while par[x]!=r: par[x],x=r,par[x]
    return r
def isint(a):
    if a in INT: return True
    return False
def flag(t):
    # integer evidence for the atom behind a register
    if t is None or t[0]=='const' or t in PTR or FT.get(t) in PTR: return
    NEW.add(t)
FT={}   # field typevar -> (class seed name, off) for flags
def union(a,b):
    if a[0]=='const' or b[0]=='const':
        c,o=(a,b) if a[0]=='const' else (b,a)
        if c[1]!=0 and o[0]!='const': flag(o)
        return
    if isint(a) or isint(b):
        if not isint(a): flag(a)
        if not isint(b): flag(b)
        return
    a,b=find(a),find(b)
    if a==b: return
    if a in seed and b in seed:
        if seed[a]!=seed[b]: CONF[(seed[a],seed[b],WHY)]+=1; return
    if b in seed: a,b=b,a
    if isinstance(WHY,tuple):
        x=len(acc.get(a,{}));y=len(acc.get(b,{}))
        if min(x,y)>=7: LOG.append((min(x,y),x,y,WHY,sorted(acc[a])[:8],sorted(acc[b])[:8]))
    par[b]=a
    fb=fields.pop(b,{}); eb=embs.pop(b,{}); ab=acc.pop(b,{})
    strd[a]|=strd.pop(b,set())
    for o,c in ab.items(): acc[a][o].update(c)
    for o,t in list(fb.items()):
        a=find(a)
        if o in fields[a]: union(fields[a][o],t)
        else: fields[a][o]=t
    for o,t in list(eb.items()):
        a=find(a)
        if o in embs[a]: union(embs[a][o],t)
        else: embs[a][o]=t
import os,json
INT=set(map(tuple,json.load(open(S+'ints.json')))) if os.path.exists(S+'ints.json') else set()
NEW=set()
PTR=set(map(tuple,json.load(open(S+'ptrs.json')))) if os.path.exists(S+'ptrs.json') else set()
PN=set(); DA={}; DO={}
seed={}
CONF=collections.Counter()
n=0
WHY=None
LOG=[]
def fresh():
    global n; n+=1; return ('v',n)
def field(t,o):
    t=find(t)
    if t[0]=='const': return ('v',-1)
    sn=seed.get(t)
    if sn: 
        k=('fld',sn,o)
        if k in INT: return k
    if o not in fields[t]: fields[t][o]=fresh()
    if sn: FT[fields[t][o]]=('fld',sn,o)
    return fields[t][o]
def emb(t,o):
    if o==0: return t
    if t[0]=='const': return None
    t=find(t)
    if o not in embs[t]: embs[t][o]=fresh()
    return embs[t][o]
AR=['$a0','$a1','$a2','$a3','$t0','$t1','$t2','$t3']
FA=['$f%d'%i for i in range(12,20)]
nargs={}
HOBJ={}; HRET=set()
for f_,p_ in pasm.prototypes().items():
    if 'battle' in f_ or 'free' in f_: continue
    m=re.match(r'(.*?)\b'+re.escape(f_)+r'\s*\(([^)]*)\)',p_)
    if not m: continue
    ks=[i for i,x in enumerate(m[2].split(',')) if re.match(r'\s*(struct )?HHObject \*\w*\s*$',x)]
    if ks: HOBJ[f_]=ks
    if re.search(r'HHObject \*$',m[1].strip()+'' if m[1].strip().endswith('*') else ''): HRET.add(f_)
for l in open('build/prog/guess_battle.txt'):
    m=re.match(r'(\w+) (.*?) ?\((.*)\)',l); L=[]
    for x in m[3].split(','):
        q=re.search(r'arg(\d+)$',x.strip())
        if q and 'f32' not in x and 'f64' not in x: L.append(int(q[1]))
    nargs[f'func_battle_{int(m[1],16):08X}']=(L,'f32' in m[3])
MT={'Event','GmDate','EvRes','Mem','HHTex','HHLight','HHModel','HHMaterial','HHScene','HHCamera','HHFontSet','HHTextFont','Chara','ImInfo','Im','UnitData','GmMenuItem','EvCamera','EvaSlots','EvaWork','MemStat','BtlMap','GmEventArg','EvEnd','HHTask'}
_ms=[]
for f_,p_ in pasm.prototypes().items():
    if 'battle' in f_ or 'free' in f_: continue
    m=re.match(r'(.*?)\b'+re.escape(f_)+r'\s*\(([^)]*)\)',p_)
    if not m: continue
    for i,x in enumerate(m[2].split(',')):
        q=re.match(r'\s*(?:struct )?(\w+) \*\w*\s*$',x)
        if q and q[1] in MT: _ms.append(f'{q[1]} main:{f_}.{i}')
    q=re.match(r'(?:extern )?(?:struct )?(\w+) \*$',m[1].strip())
    if q and q[1] in MT: _ms.append(f'{q[1]} main:{f_}.ret')
_used={c for s_,t_ in F.values() for c in re.findall(r'(?:jal|j)\s+(\w+)',t_)}
_ms=[x for x in _ms if x.split(':')[1].split('.')[0] in _used]
for l in list(open(S+'seeds.txt'))+_ms:
    l=l.split('#')[0].split()
    if len(l)<2: continue
    if l[1].startswith('main:'):
        f,_,k=l[1][5:].partition('.'); k=('ret',f) if k=='ret' else ('arg',f,int(k))
    elif l[1].startswith('func'):
        f,_,k=l[1].partition('.'); f='func_battle_01F'+f[5:]
        k=('ret',f) if k=='ret' else ('arg',f,int(k))
    elif l[1].startswith('*'): k=('mem','D_battle_01F'+l[1][1:])
    elif l[1].startswith('&'): k=('adr','D_battle_01F'+l[1][1:])
    else:
        # Type.off  field pointer  or Type+off embedded
        t,o=re.match(r'(\w+)[.+](\w+)',l[1]).groups(); r=[x for x in seed if seed[x]==t][0]
        k=field(r,int(o,16)) if '.' in l[1] else emb(r,int(o,16))
    r=find(k)
    if r in seed and seed[r]!=l[0]: print('seed clash',l,seed[r])
    same=[x for x in seed if seed[x]==l[0]]
    seed[r]=l[0]
    if same and find(same[0])!=r: union(same[0],r)
for a,(sym,text) in F.items():
    reg={}; pend=None; hi={}
    for i,r in enumerate(AR):
        if i in nargs.get(sym,([],0))[0]: reg[r]=('arg',sym,i)
    lines=[re.sub(r'\s+',' ',l.split('*/',1)[1].strip()) if '*/' in l else l.strip() for l in text.splitlines()]
    def step(ins):
        global WHY
        WHY=(sym,ins)
        m=re.match(r'(\S+)(?: (.*))?$',ins); op=m[1]; ar=[x.strip() for x in (m[2] or '').split(',')]
        if op in('nop','jr','sync') or op[0]=='b' or op in('mtc1','ctc1','mult','div','mtlo','mthi','c.lt.s','c.le.s','c.eq.s'): return
        mm=re.match(r'(-?0x[0-9A-Fa-f]+|%lo\((\w+)(?: \+ (0x\w+))?\))\((\$\w+)\)',ar[-1]) if ar else None
        if op in('lw','lh','lhu','lb','lbu','ld','lwc1','sw','sh','sb','sd','swc1','ldl','ldr','sdl','sdr','lq','sq','lqc2','sqc2'):
            if not mm: 
                if op[0]=='l': reg.pop(ar[0],None)
                return
            b=mm[4]
            if mm[2]:
                t=('mem',mm[2]+(mm[3] or ''))
                if op[0]=='l' and op!='lqc2':
                    reg[ar[0]]=t if op=='lw' else None
                elif op=='sw' and reg.get(ar[0]): union(t,reg[ar[0]])
                return
            o=int(mm[1],16); t=reg.get(b)
            if b=='$sp': 
                if op=='lw': reg[ar[0]]=reg.get(('sp',o))
                elif op=='sw': reg[('sp',o)]=reg.get(ar[0])
                elif op[0]=='l': reg.pop(ar[0],None)
                return
            if t and t[0]!='const':
                PN.add(t); DA.setdefault(t,set()).add(o); DO.setdefault(t,{}).setdefault(op,0); DO[t][op]+=1
                if t in FT: PN.add(FT[t])
                acc[find(t)][o][op]+=1
                if op=='lw': reg[ar[0]]=field(t,o)
                elif op=='sw' and reg.get(ar[0]): union(field(t,o),reg[ar[0]])
                elif op[0]=='l': reg[ar[0]]=None
            elif op[0]=='l': reg[ar[0]]=None
            return
        if op in('sll','srl','sra','slti','sltiu','andi','ori','xori','negu','subu','dsll32') and len(ar)>1:
            flag(reg.get(ar[1]))
        if op=='addiu' and len(ar)>2 and ar[1]!='$sp' and ar[1]!='$zero':
            try:
                if int(ar[2],16)<0 : flag(reg.get(ar[1]))
            except: pass
        if op=='addiu' and ar[1]=='$zero':
            try: reg[ar[0]]=('const',int(ar[2],16))
            except: reg[ar[0]]=None
            return
        if op=='lui':
            reg[ar[0]]=None; return
        if op=='addiu':
            m2=re.match(r'%lo\((\w+)(?: \+ (0x\w+))?\)',ar[2]) if len(ar)>2 else None
            if m2: reg[ar[0]]=('adr',m2[1]+(m2[2] or '')); return
            t=reg.get(ar[1]); 
            try: k=int(ar[2],16)
            except: k=None
            if ar[1]=='$sp': reg[ar[0]]=None; return
            if t and k and ar[0]==ar[1] and k>0: strd[find(t)].add(k)
            reg[ar[0]]=emb(t,k) if t and k is not None and k>=0 and ar[0]!=ar[1] else (t if ar[0]==ar[1] else None); return
        if op=='daddu' and ar[2]=='$zero' or op=='move': reg[ar[0]]=reg.get(ar[1]); return
        if op=='addu' and len(ar)==3:
            reg[ar[0]]=None; return
        if ar and ar[0].startswith('$'): reg[ar[0]]=None
    i=0
    while i<len(lines):
        l=lines[i]; i+=1
        if l.endswith(':'): 
            for r in ['$v0','$v1']: reg.pop(r,None)
            continue
        if not l or l.startswith('.') or re.match(r'(glabel|endlabel|jlabel|nonmatching)',l): continue
        m=re.match(r'(jal|j|jalr) (\S+)(?:, (\S+))?$',l)
        if m and not m[2].startswith('.L') and not (m[1]=='j' and m[2].startswith('$')):
            while i<len(lines) and (not lines[i] or lines[i].startswith('.align')): i+=1
            if i<len(lines): step(lines[i]); i+=1
            c=m[2]
            if c.startswith('$'): c=None
            WHY=(sym,'call '+str(c))
            if c in HOBJ:
                for k in HOBJ[c]:
                    if reg.get(AR[k]): union(('arg','hhObjectDestroy',0),reg[AR[k]])
            if c and c in nargs:
                for k,r in enumerate(AR):
                    if k not in nargs[c][0]: continue
                    t=reg.get(r)
                    if t and t!=('arg',sym,k) or t and t==('arg',sym,k) and c.startswith('func_battle'): union(('arg',c,k),t)
            for r in AR+['$v0','$v1','$t4','$t5','$t6','$t7','$t8','$t9','$at']: reg.pop(r,None)
            if c: reg['$v0']=('ret','hhObjectCreate') if c in HRET else ('ret',c)
            if m[1]=='j': reg.clear()
            continue
        mb=re.match(r'(beq|bne|beql|bnel) (\S+), (\S+),',l)
        if mb:
            x,y=reg.get(mb[2]),reg.get(mb[3])
            if x and y: union(x,y) if 'const' in (x[0],y[0]) else None
        if re.match(r'(blez|bgtz|bltz|bgez)l? (\S+),',l): flag(reg.get(re.match(r'\w+ (\S+),',l)[1]))
        if re.match(r'(b\w*|j) ',l) or l.startswith('jr'):
            while i<len(lines) and (not lines[i] or lines[i].startswith('.align')): i+=1
            if l.startswith('jr $ra'):
                if i<len(lines): step(lines[i]); i+=1
                if reg.get('$v0') : union(('ret',sym),reg['$v0'])
            elif i<len(lines) and not re.match(r'b\w+l ',l): step(lines[i]); i+=1
            continue
        step(l)
import bisect
U=[(int(l.split()[2],16),l.split()[1]) for l in open('config/prog/battle.txt') if l.startswith('unit')]
def unit(a): return U[bisect.bisect(U,(a,'~'))-1][1]
pp=PTR|{t for t in PN if t[0] in('arg','ret','mem','fld')}
import subprocess
UNITO={0x15,0x17,0x22,0x2C,0x90,0x94,0xA8}
new=[]
for t,os_ in DA.items():
    c=seed.get(find(t))
    if t[0] in('arg','ret') and c=='BtPos' and max(os_)>=16:
        if len(os_&UNITO)>=1 or os_=={0xAC}: new.append(('BtUnit',t))
        else: print('odd pos',t,sorted(os_))
if new:
    with open(S+'seeds.txt','a') as f:
        for c,t in new: f.write(f"{c} func_{t[1][-5:]}.{t[2] if t[0]=='arg' else 'ret'}\n")
    print('new seeds',len(new))
json.dump(sorted(map(list,pp),key=str),open(S+'ptrs.json','w'))
INT-={t for t in INT if t in pp}
ns=set()
for t in NEW:
    if t[0] in('arg','ret','mem','fld'): ns.add(t)
    if t in FT: ns.add(FT[t])
# a class member flagged through its field typevars
for v,k in FT.items():
    if v in NEW: ns.add(k)
json.dump(sorted(map(list,INT|ns),key=str),open(S+'ints.json','w')); print('ints',len(INT),len(INT|ns))
SEED={find(r):n_ for r,n_ in seed.items()}
cls=collections.defaultdict(list)
for x in list(par): cls[find(x)].append(x)
pickle.dump((dict(par),{k:dict(v) for k,v in fields.items()},{k:{o:dict(c) for o,c in v.items()} for k,v in acc.items()},{k:dict(v) for k,v in embs.items()},dict(strd),SEED,nargs,DA,DO),open('/tmp/claude-1000/s/614999242243/scratchpad/infer.pkl','wb'))
if '-l' in sys.argv:
    for x in LOG: print(x)
    sys.exit()
if '-c' in sys.argv:
    for x,c in CONF.most_common(60): print(c,x)
rank=[]
for r,xs in cls.items():
    s=sum(sum(c.values()) for c in acc.get(r,{}).values())
    fs={x[1] for x in xs if x[0] in('arg','ret') and x[1] in {v[0] for v in F.values()}}
    rank.append((len(fs)*3+s,r,len(fs),s,xs))
rank.sort(key=lambda x:-x[0])
for q,(w,r,nf,s,xs) in enumerate(rank[:int(sys.argv[1]) if len(sys.argv)>1 else 45]):
    off=sorted(acc.get(r,{}).items())
    us=collections.Counter(unit(int(x[1][-8:],16)) for x in xs if x[0]=='arg' and x[1].startswith('func_battle'))
    if not s: continue
    print(f'#{q} {seed.get(r,"?")} [{" ".join(k+str(v) for k,v in us.most_common(6))}] {[x[1][-5:]+"."+str(x[2]) for x in xs if x[0]=="arg"][:5]} funcs {nf} accesses {s} globals {[x for x in xs if x[0] in("mem","adr")][:6]} stride {sorted(strd.get(r,[]))[:5]} mainfn {[x[1]+"."+str(x[2]) if x[0]=="arg" else x[1]+".ret" for x in xs if x[0] in("arg","ret") and "battle" not in x[1]][:8]}')
    print('   ',' '.join(f'{o:X}:{"/".join(c)}' for o,c in off)[:700])
