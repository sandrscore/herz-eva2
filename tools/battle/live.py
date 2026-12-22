import re,glob
S='/tmp/claude-1000/s/614999242243/scratchpad/'
P={m[2]:m[0] for m in re.finditer(r'extern ([^\n;]*?)\b(func_battle_\w+)\(([^\n]*)\);',open(S+'bprotos.h').read())}
O=open(S+'ovr.h').read()
ARG=['$%d'%i for i in range(4,12)]+['$f%d'%i for i in range(12,20)]
def regs(x): return re.findall(r'\$f?\d+',x)
for f in sorted(glob.glob('asm/prog/battle/nonmatchings/*/*.s')):
    n=f.split('/')[-1][:-2]
    L=[];lab={}
    for l in open(f):
        l=re.sub(r'/\*.*?\*/','',l).strip()
        if not l or l.startswith('#') : continue
        m=re.match(r'(\.L\w+):',l)
        if m: lab[m[1]]=len(L); continue
        if l[0]=='.' or l.split()[0] in('glabel','endlabel','nonmatching','dlabel','enddlabel','jlabel'):
            continue
        L.append(l)
    # sets
    U=[];D=[];SU=[]
    for i,l in enumerate(L):
        op,_,a=l.partition(' '); a=a.strip(); r=regs(a); u=set();d=set()
        parts=[p.strip() for p in a.split(',')]
        if op in('sw','sh','sb','sd','sq','swc1','swl','swr','sdl','sdr','sqc2'): u=set(r)
        elif re.match(r'(b\w*|jr)$',op) and op!='break': u=set(r)
        elif op in('j',): u=set()
        elif op in('jal','jalr'): u=set(r) if op=='jalr' else set(); d={'$%d'%k for k in list(range(1,16))+[24,25]}|{'$f%d'%k for k in range(0,20)}
        elif op=='mtc1': u={r[0]};d={r[1]}
        elif op.startswith('c.') : u=set(r)
        elif op in('mult','mult1','div','div1','divu') and len(r)<3: u=set(r)
        elif op in('movz','movn'): u=set(r); d=set()
        elif op in('lwl','lwr','ldl','ldr'): u=set(regs(','.join(parts[1:])));d={r[0]} if r else set()
        elif r: d={r[0]}; u=set(regs(','.join(parts[1:])))
        U.append(u);D.append(d)
        s=[]
        SU.append((op,a))
    N=len(L); live=[set() for _ in range(N+2)]
    def tgt(a):
        m=re.search(r'\.L\w+',a); return lab.get(m[0]) if m else None
    jt=[lab[x] for x in re.findall(r'\.word (\.L\w+)',open(f).read()) if x in lab]
    ch=True
    while ch:
        ch=False
        for i in range(N-1,-1,-1):
            # effect of delay slot: treat branch at i, slot i+1, succ from i+1
            succ=[i+1]
            if i>0:
                op,a=SU[i-1]
                if op=='j' or op=='jr': 
                    t=tgt(a); succ=[t] if t is not None else (jt if op=='jr' and '$31' not in a else [])
                elif op=='b': succ=[tgt(a)]
                elif re.match(r'b\w+$',op) and op!='break' and 'al' not in op: 
                    t=tgt(a); succ=[i+1]+([t] if t is not None else [])
            out=set().union(*[live[s] for s in succ if s is not None and s<N]) if succ else set()
            # likely ok
            if i>0 and SU[i-1][0] in('jal','jalr'): 
                out=out-{'$%d'%k for k in list(range(1,16))+[24,25]}-{'$f%d'%k for k in range(0,20)}
            dd=D[i] if SU[i][0] not in('jal','jalr') else set()
            new=U[i]|(out-dd)
            if new!=live[i]: live[i]=new; ch=True
    li=[r for r in ARG if N and r in live[0]]
    ints=max([ARG.index(r)+1 for r in li if r[1]!='f'],default=0); fl=max([ARG.index(r)-7 for r in li if r[1]=='f'],default=0)
    p=P.get(n)
    if not p: continue
    ps=re.search(r'\((.*)\);',p)[1]; pl=[] if ps.strip() in('void','') else [x.strip() for x in ps.split(',')]
    di=sum(not x.startswith('float ') or '*' in x for x in pl); df=len(pl)-di
    if '...' in ps: continue
    if ints<di and di and "-o" in __import__("sys").argv: print(n[-5:],'live',ints,fl,'decl',di,df,'|',p[:150].replace('func_battle_01F','@'),'OVR' if n in O else '')
