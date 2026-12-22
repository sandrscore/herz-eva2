"""rs.py [-t SECS] [ADDR...]: rebuild control flow (loops, early returns, index loops) of unmatched drafts and hill-climb the choices"""
import sys,re,time
S='/tmp/claude-1000/s/614999242243/scratchpad/'
if S not in sys.path: sys.path.insert(0,S)
from sw import parse,Fail
sys.setrecursionlimit(5000)
def strip(c):
    c=c.strip()
    while c.startswith('('):
        d=0
        for i,ch in enumerate(c):
            d+=(ch=='(')-(ch==')')
            if d==0: break
        if i!=len(c)-1: break
        c=c[1:-1].strip()
    return c
def cut(c,ops):
    d=0;i=0;out=[];b=0;q=False
    while i<len(c):
        if c[i]=='"' and c[i-1]!='\\': q=not q
        if not q:
            d+=(c[i] in '([')-(c[i] in ')]')
            if d==0 and c[i:i+len(ops)]==ops: out.append(c[b:i]); b=i+len(ops); i=b; continue
        i+=1
    return out+[c[b:]]
OPS=[' == ',' != ',' <= ',' >= ',' < ',' > ']; INV={' == ':' != ',' != ':' == ',' < ':' >= ',' >= ':' < ',' > ':' <= ',' <= ':' > '}
def isf(c): return bool(re.search(r'\b(?:var|temp)_f|\d\.\d*f|\(float\)|\bg\d\b|sqrtf|cosf',c))
def neg(c):
    c=strip(c)
    if len(cut(c,' && '))>1 or len(cut(c,' || '))>1 or len(cut(c,' ? '))>1: return f'!({c})'
    if c.startswith('!') and strip(c[1:])!=c[1:] or re.match(r'!\w+(\(.*\))?$',c): return strip(c[1:])
    for o in OPS:
        k=cut(c,o)
        if len(k)==2:
            if isf(c) and o not in(' == ',' != '): return f'!({c})'
            return k[0]+INV[o]+k[1]
    if re.fullmatch(r'[\w>.\-]+(\(.*\))?',c): return f'!{c}' 
    return f'!({c})'
def insw(out,k):
    for l in reversed(out):
        q=len(l)-len(l.lstrip())
        if q<k and l.strip():
            if l.strip().startswith('switch'): return True
            if re.match(r'\w+:$',l.strip()): continue
            k=q
    return False
def norm(o):
    """header, declarations, statement nodes"""
    m=re.search(r'^\w[^\n]*\)\n\{\n',o,re.M)
    if not m: raise Fail('head')
    h,b=o[:m.end()],o[m.end():]; L=b.rstrip().split('\n'); assert L[-1]=='}'; L=L[:-1]
    D=[]
    while L and (not L[0].strip() or re.match(r'    (?!return|goto)[\w ]+[ *]+\**\w+(\[\w*\])*;$',L[0]) or re.match(r'    [\w ]+\(\*\w+\)\(.*\);$',L[0]) or re.match(r'    (struct|union) \{.*\} \w+;$',L[0])):
        if L[0].strip(): D.append(L[0])
        L.pop(0)
    # do loops to labels
    n=0; out=[]; st=[]
    for l in L:
        s=l.strip(); k=len(l)-len(l.lstrip())
        if s=='do {': n+=1; st.append((k,f'do_{n}')); out.append(f'do_{n}:'); continue
        m=re.match(r'\} while \((.*)\);$',s)
        if m and st and st[-1][0]==k:
            _,t=st.pop(); k2=k-4*len(st); p=' '*k2
            out+= [f'{t}_c:',p+f'if ({m[1]}) {{',p+f'    goto {t};',p+'}',f'{t}_e:']; continue
        if s=='break;' and st and not insw(out,k): s=f'goto {st[-1][1]}_e;'
        if s=='continue;':
            if not st: raise Fail('continue')
            s=f'goto {st[-1][1]}_c;'
        out.append((' '*(k-4*len(st)) if not re.match(r'\w+:$',s) or s.startswith(('case','default')) else '')+s)
    if st: raise Fail('do')
    ns,i=parse(out,0,4)
    if i<len(out): raise Fail('parse '+out[i])
    return h,D,ns
def lower(ns):
    P=[];lab={};cnt=[0];top=[];late=[]
    def new(): cnt[0]+=1; return f'@{cnt[0]}'
    def shortc(c,t,f):
        c=strip(c); k=cut(c,', ')
        if len(k)>1:
            for y in k[:-1]: P.append(('st',[strip(y)+';']))
            return shortc(k[-1],t,f)
        for op in(' || ',' && '):
            k=cut(c,op)
            if len(k)>1:
                for y in k[:-1]:
                    n=new(); shortc(y,*((t,n) if op==' || ' else (n,f))); lab[n]=len(P)
                return shortc(k[-1],t,f)
        if c.startswith('!('): return shortc(c[1:],f,t)
        m=re.fullmatch(r'\((.*)\) == 0',c)
        if m and any(len(cut(m[1],o))==2 for o in OPS+[' && ',' || ']) and strip('('+m[1]+')')==m[1]: return shortc(m[1],f,t)
        P.append(('cond',c,t,f))
    def go(ns,brk=None,cs=None):
        for x in ns:
            if x[0]=='lab': lab[x[1]]=len(P)
            elif x[0]=='case':
                if cs is None: cs=top
                n=new(); lab[n]=len(P); cs.append((x[1],n))
            elif x[0]=='raw':
                s=x[1]; m=re.match(r'goto (\w+);$',s[0])
                q=re.match(r'switch \((.*)\);$',s[0])
                if q: e=new(); P.append(['sw',q[1],top,e]); lab[e]=len(P); late.append(e); continue
                if m: P.append(('goto',m[1]))
                elif s[0]=='break;' and brk: P.append(('goto',brk))
                elif re.match(r'return\b',s[0]): P.append(('ret',s[0]))
                elif len(s)>1 and any('goto' in y for y in s): raise Fail('goto in raw')
                else: P.append(('st',s))
            elif x[0]=='if':
                t,e,f=new(),new(),new(); shortc(x[1],t,e); lab[t]=len(P); go(x[2],brk,cs if 0 else None); P.append(('goto',f)); lab[e]=len(P); go(x[3],brk); lab[f]=len(P)
            else:
                if not any('goto' in y for y in x[3]): P.append(('st',x[3])); continue
                e=new(); c2=[]; op=['sw',x[1],c2,e]; P.append(op); P.append(('goto',e)); go(x[2],e,c2); lab[e]=len(P)
    go(ns); P.append(('ret','return;'))
    if top and not late: raise Fail('case')
    if late and not any(v is None for v,l in top): top.append((None,late[0]))
    return P,lab
class Fl:
    def __init__(s,P,lab): s.P,s.lab=P,lab
    def n(s,pc):
        k=0
        while s.P[pc][0]=='goto':
            pc=s.lab[s.P[pc][1]]; k+=1
            if k>99: raise Fail('goto cycle')
        return pc
    def succ(s,pc):
        x=s.P[pc]
        if x[0]=='st': return [s.n(pc+1)]
        if x[0]=='sw':
            r=[s.n(s.lab[l]) for v,l in x[2]]
            if all(v is not None for v,l in x[2]): r.append(s.n(s.lab[x[3]]))
            return list(dict.fromkeys(r))
        if x[0]=='cond': return [s.n(s.lab[x[2]]),s.n(s.lab[x[3]])]
        return []
    def loops(s):
        s.H={}; col={}; pred={}
        def dfs(u):
            col[u]=1
            for v in s.succ(u):
                pred.setdefault(v,set()).add(u)
                if col.get(v)==1: s.H.setdefault(v,set()).add(u)
                elif v not in col: dfs(v)
            col[u]=2
        dfs(s.n(0)); s.L={}
        for h,src in s.H.items():
            B={h}; w=list(src)
            while w:
                u=w.pop()
                if u in B: continue
                B.add(u); w+=list(pred.get(u,()))
            s.L[h]=B
    def small(s,pc,lim=2):
        """tail that returns after at most lim statements"""
        k=0
        while True:
            x=s.P[pc]
            if x[0]=='ret': return True
            if x[0]!='st' or len(x[1])>1 or k>=lim: return False
            k+=1; pc=s.succ(pc)[0]
    def ipdom(s,pc,ctx):
        # nodes reachable, with loop edges cut
        H,B,E,stop=ctx; order=[]; seen=set()
        def sc(u):
            if u==stop or (E is not None and u==E): return []
            r=[]
            for v in s.succ(u):
                if v==H: r.append('C')
                elif s.anc(u,v): continue
                else: r.append(v)
            return r
        def dfs(u):
            seen.add(u)
            if u!='C':
                for v in sc(u):
                    if v not in seen: dfs(v)
            order.append(u)
        dfs(pc); D={}
        for u in order:
            q=[D[v] for v in (sc(u) if u!='C' else []) if v in D]
            D[u]={u}|(set.intersection(*q) if q else set())
        c=D[pc]-{pc,'C'}
        if not c: return None
        # nearest: the one with the most postdominators
        return max(c,key=lambda u:len(D[u]))
    def anc(s,u,v): return v in s.H and u in s.L[v]
    def walk(s,pc,ctx,opt,depth=0):
        if depth>60: raise Fail('deep')
        out=[]; H,B,E,stop=ctx; first=True; s.count+=1
        if s.count>3000: raise Fail('big')
        while True:
            if pc==stop: return out
            if H is not None and pc==H and not(first and depth==0): return out+[('cont',)]
            if E is not None and pc==E: return out+[('brk',)]
            if pc in s.L and pc!=H:
                ex=[v for u in sorted(s.L[pc]) for v in s.succ(u) if v not in s.L[pc]]; ex=list(dict.fromkeys(ex))
                big=[e for e in ex if not s.small(e)] or ([] if opt['exp'] else ex)
                e=max(big) if big else None
                body=s.walk(pc,(pc,s.L[pc],e,None),opt,0)
                out.append(('loop',body)); first=False
                if e is None: return out
                pc=e; continue
            x=s.P[pc]
            if x[0]=='ret': return out+[('ret',x[1])]
            if x[0]=='st': out.append(('st',x[1])); pc=s.succ(pc)[0]; first=False; continue
            if x[0]=='sw':
                j=s.ipdom(pc,ctx); first=False; c2=(H,B,E,j if j is not None else stop); G=[]
                for v,l in x[2]:
                    q=s.n(s.lab[l])
                    if G and G[-1][1]==q: G[-1][0].append(v)
                    else: G.append(([v],q))
                out.append(('switch',x[1],[(v,s.walk(q,c2,opt,depth+1)) for v,q in G]))
                if j is None: return out
                pc=j; continue
            t,f=s.succ(pc); j=s.ipdom(pc,ctx); first=False
            if j is not None and opt['exp'] and s.small(j,opt['exp']) and j!=E: j=None if stop is None or 1 else j
            c2=(H,B,E,j if j is not None else stop)
            T=s.walk(t,c2,opt,depth+1); F=s.walk(f,c2,opt,depth+1)
            out.append(('if',x[1],T,F))
            if j is None or j==E and E is not None and False: return out
            pc=j
def ends(t): return bool(t) and (t[-1][0]=='switch' and any(None in v for v,b in t[-1][2]) and all(ends(b) for v,b in t[-1][2]) or t[-1][0] in('ret','cont','brk') or t[-1][0]=='if' and ends(t[-1][2]) and ends(t[-1][3]))
def lines(t):
    for x in t:
        if x[0]=='st': yield from x[1]
        elif x[0]=='ret': yield x[1]
        elif x[0]=='if': yield x[1]; yield from lines(x[2]); yield from lines(x[3])
        elif x[0]=='loop': yield from lines(x[1])
        elif x[0]=='switch':
            yield x[1]
            for v,b in x[2]: yield from lines(b)
        elif x[0]=='gl': yield from lines(x[2])
        elif x[0] in('for','do','while'): yield ' '.join(str(y) for y in x[1:] if isinstance(y,str)); yield from lines(x[-1])
def nuse(t,v): return sum(len(re.findall(rf'\b{v}\b',l)) for l in lines(t))
CONST=r'-?(?:0x[0-9A-F]+|\d+)U?|NULL|-?\d+\.\d*f'
def retsub(t):
    vs={m[1] for l in lines(t) for m in [re.match(r'return (\w+);',l)] if m and re.match(r'(var|temp|arg)_',m[1])}
    for v in vs:
        def f(t,val):
            out=[]
            for k,x in enumerate(t):
                if x[0]=='st' and len(x[1])==1:
                    m=re.match(rf'{v} = (.*);$',x[1][0])
                    if m:
                        if k+1<len(t) and t[k+1][0]=='ret' and t[k+1][1]==f'return {v};': out.append(('ret',f'return {m[1]};')); return out
                        val=m[1] if re.fullmatch(CONST,m[1]) else None
                    out.append(x)
                elif x[0]=='st': val=None if re.search(rf'\b{v}\b',' '.join(x[1])) else val; out.append(x)
                elif x[0]=='ret' and x[1]==f'return {v};' and val is not None: out.append(('ret',f'return {val};'))
                elif x[0]=='if':
                    out.append(('if',x[1],f(x[2],val),f(x[3],val)))
                    if any(re.match(rf'{v} = ',l) for l in lines([x])): val=None
                elif x[0]=='switch':
                    out.append(('switch',x[1],[(c,f(b,val)) for c,b in x[2]]))
                    if any(re.match(rf'{v} = ',l) for l in lines([x])): val=None
                elif x[0]=='loop':
                    if any(re.match(rf'{v} = ',l) for l in lines([x])): val=None
                    out.append(('loop',f(x[1],val)))
                else: out.append(x)
            return out
        n=f(t,None)
        rest=[l for l in lines(n) if re.search(rf'\b{v}\b',l) and not re.match(rf'{v} = ({CONST});$',l)]
        if not rest:
            def dr(t): return [('if',x[1],dr(x[2]),dr(x[3])) if x[0]=='if' else ('loop',dr(x[1])) if x[0]=='loop' else ('switch',x[1],[(c,dr(b)) for c,b in x[2]]) if x[0]=='switch' else x for x in t if not(x[0]=='st' and re.match(rf'{v} = ',x[1][0]))]
            n=dr(n)
        t=n
    return t
def flatn(t):
    for x in t:
        yield x
        if x[0]=='if': yield from flatn(x[2]); yield from flatn(x[3])
        elif x[0]=='switch':
            for v,b in x[2]: yield from flatn(b)
def eqt(a,b): return repr(a)==repr(b)
STEP=r'(\w+) (?:\+=|-=) .*;$|(\w+) = .*\b\2\b.*;$|(\w+) = (\w+)->\w+;$'
def mkloops(t,ch,key):
    """turn ('loop',body) into for/do/while forms"""
    out=[]
    for k,x in enumerate(t):
        if x[0]=='if': out.append(('if',x[1],mkloops(x[2],ch,key),mkloops(x[3],ch,key))); continue
        if x[0]=='switch': out.append(('switch',x[1],[(c,mkloops(b,ch,key)) for c,b in x[2]])); continue
        if x[0]!='loop': out.append(x); continue
        b=mkloops(x[1],ch,key); key[0]+=1; mode=ch(f'loop{key[0]}',5)
        last=b[-1] if b else None; cond=None
        if mode==4: out.append(('gl',f'loop{key[0]}',b)); continue
        inner=any(y==('cont',) for y in flatn(b[:-1]))
        # rotated loop: the statements before the back edge repeat what precedes the loop
        if last and last[0]=='if' and not inner and mode!=3:
            for T,F,c in((last[2],last[3],last[1]),(last[3],last[2],neg(last[1]))):
                if len(T)>1 and T[-1]==('cont',) and all(y[0]=='st' and len(y[1])==1 for y in T[:-1]) and not any(y==('cont',) for y in flatn(F)):
                    m=len(T)-1; z=len(out)
                    while z and out[z-1][0]=='st' and len(out[z-1][1])==1: z-=1
                    if len(out)-z<m: continue
                    ini={}
                    for y in out[z:]:
                        q=re.match(r'(\w+) = (.*);$',y[1][0]) if y[0]=='st' else None
                        if q: ini[q[1]]=q[2]
                    def nm(l):
                        for _ in range(2): l=re.sub(r'\b(var_\w+|temp_\w+)\b(?! = )',lambda q:'('+ini[q[0]]+')' if q[0] in ini else q[0],l)
                        l=re.sub(r'\*\(&((?:[\w>.\-]|\[\w+\])+)\)',r'\1',l); l=re.sub(r'\*\(((?:[\w>.\-])+) \+ (\w+)\)',r'\1[\2]',l); l=re.sub(r'\((\w+(?: \+ \w+)?)\)->',lambda q:q[1].replace(' + ','[')+('].' if '+' in q[1] else '->'),l); return re.sub(r'[()&]','',l).replace('->','.')
                    have=[nm(y[1][0]) for y in out[z:]]; idx=[have.index(nm(y[1][0])) if nm(y[1][0]) in have else None for y in T[:-1]]
                    if None not in idx and len(set(idx))==m:
                        for q in sorted(idx,reverse=True): del out[z+q]
                        b=T[:-1]+b[:-1]+[('if',c,[('cont',)],F)]; last=b[-1]; break
        if last and last[0]=='if' and not inner and not any(y==('cont',) for z in(last[2],last[3]) if z!=[('cont',)] for y in flatn(z)):
            if last[2]==[('cont',)]: cond,ex=last[1],last[3]
            elif last[3]==[('cont',)]: cond,ex=neg(last[1]),last[2]
        if cond is None or mode==3:
            hd=b[0] if b else None
            if mode!=3 and hd and hd[0]=='if' and hd[3]==[('brk',)] and b[-1]==('cont',): out.append(('while',hd[1],hd[2][:-1] if hd[2] and hd[2][-1]==('cont',) else hd[2]+b[1:-1])); continue
            if mode!=3 and hd and hd[0]=='if' and hd[2]==[('brk',)] and b[-1]==('cont',): out.append(('while',neg(hd[1]),b[1:-1])); continue
            if b and b[-1]==('cont',): b=b[:-1]
            out.append(('while','1',b)); continue
        if cond is not None: out.append(('do',cond,b[:-1])); out+= [] if ex==[('brk',)] else ex
    return out
def guard(t,ch,key):
    """guarded do loops become for loops"""
    out=[]; k=0
    while k<len(t):
        x=t[k]
        if x[0]=='if':
            T,F=x[2],x[3]; c=x[1]
            for swap in(0,1):
                if swap: T,F,c=F,T,neg(c)
                q=next((i for i,y in enumerate(T) if y[0]=='do'),None)
                if q is None or any(y[0]!='st' for y in T[:q]): continue
                rest=T[q+1:]
                if not(rest==F or (not rest and not F) or (not F and False)): continue
                pre=T[:q]; d=T[q]
                r=tofor(out,pre,c,d,ch,key)
                if r: 
                    out[:]=r[0]; out.append(r[1]); out+=guard(rest,ch,key); break
            else: out.append(('if',x[1],guard(x[2],ch,key),guard(x[3],ch,key))); k+=1; continue
            k+=1; continue
        if x[0]=='do':
            r=tofor(out,[],None,x,ch,key)
            if r: out[:]=r[0]; out.append(r[1]); k+=1; continue
            out.append(('do',x[1],guard(x[2],ch,key)))
        elif x[0] in('while','gl'): out.append((x[0],x[1],guard(x[2],ch,key)))
        elif x[0]=='switch': out.append(('switch',x[1],[(c,guard(b,ch,key)) for c,b in x[2]]))
        else: out.append(x)
        k+=1
    return out
def tofor(before,pre,g,d,ch,key):
    key[0]+=1; mode=ch(f'for{key[0]}',3)
    if mode==2: return None
    c,body=d[1],d[2]
    if any(x[0]=='st' and len(x[1])>1 for x in pre): return None
    inits={}
    allp=[x for x in before if x[0]=='st']+pre
    for x in allp:
        m=re.match(r'(\w+) = (.*);$',x[1][0])
        if m: inits[m[1]]=m[2]
    # trailing steps
    n=len(body); steps=[]
    while n and body[n-1][0]=='st' and len(body[n-1][1])==1 and re.match(STEP,body[n-1][1][0]): n-=1; steps.insert(0,body[n][1][0])
    k=n-1; early=[]
    while k>=0:
        x=body[k]; q=re.match(STEP,x[1][0]) if x[0]=='st' and len(x[1])==1 else None
        if q:
            v=q[1] or q[2] or q[3]
            if nuse(body[k+1:n],v)==0 and not any(re.search(rf'\b{v}\b',l.split('=',1)[-1]) and not re.match(rf'{v} ',l) for l in steps) and not('->' in x[1][0] and 0): early.insert(0,x[1][0]); body=body[:k]+body[k+1:]; n-=1
        k-=1
    steps=early+steps
    m=re.match(r'(\w+) (==|!=|<|<=|>|>=) (.*)$',strip(c)) or re.match(r'(\w+)()()$',strip(c))
    sv=[re.match(r'\w+',z)[0] for z in steps]
    if m and m[1] in sv: v=m[1]
    else:
        v=next((z for z in sv if re.search(rf'\b{z}\b',c)),None)
        if v is None: return None
        m=re.match(r'(.*)()()$',c)
    st=[s for s in steps if re.match(rf'{v} (\+=|-=|=) ',s)]
    if len(st)!=1: return None
    q=re.match(r'(.*) - 1$',strip(inits.get(v,''))); 
    if q and g is not None and m[2]=='!=' and strip(m[3])=='0' and re.match(rf'{v} -= 1;',st[0]) and strip(g) in(f'{strip(q[1])} != 0',strip(q[1])) and mode==0:
        b2=[x for x in before if not(x[0]=='st' and re.match(rf'{v} = ',x[1][0]))]; p2=[x for x in pre if not(x[0]=='st' and re.match(rf'{v} = ',x[1][0]))]
        e=strip(q[1]); body2=body[:n]+[('st',[z]) for z in steps if z!=st[0]]
        if re.fullmatch(r'\w+',e) and nuse(body2,e)==0: return b2+p2,('while',f'{e}-- != 0',body2)
        return b2+p2+[('st',[f'{v} = {e};'])],('while',f'{v}-- != 0',body2)
    s=st[0]; body2=body[:n]+[('st',[q]) for q in steps if q!=s]
    if v not in inits: 
        if g is None: return None
    init=inits.get(v)
    if g is None:
        # constant first test
        if init is None or not re.fullmatch(CONST,init): return None
        try:
            if not eval(f'({init.rstrip("U")}) {m[2]} ({m[3].rstrip("U")})',{'NULL':0}): return None
        except Exception: return None
    else:
        want={strip(c)}
        if init is not None: want|={re.sub(rf'\b{v}\b',lambda _:init,strip(c)),re.sub(rf'\b{v}\b',lambda _:f'({init})',strip(c))}
        gg=strip(g); alt={gg}
        q=re.match(r'(.*) (==|!=|<|<=|>|>=) (.*)$',gg)
        if q: alt.add(f"{q[3]} { {'<':'>','>':'<','<=':'>=','>=':'<='}.get(q[2],q[2])} {q[1]}")
        eq=lambda s:re.sub(r'\bNULL\b','0',s.replace('(','').replace(')',''))
        if not {eq(z) for z in want}&{eq(z) for z in alt}: 
            # guard on the same expression that initialises the variable
            if init is None or eq(gg)!=eq(re.sub(rf'\b{v}\b',lambda _:init,strip(c))): return None
    # move the initialiser into the for header
    b2=list(before); p2=list(pre); ini=''
    for lst in(p2,b2):
        for i in range(len(lst)-1,-1,-1):
            if lst[i][0]=='st' and re.match(rf'{v} = ',lst[i][1][0]): ini=lst[i][1][0][:-1]; del lst[i]; break
        if ini: break
    s2=s[:-1]; s2=re.sub(r'^(\w+) \+= 1$',r'\1++',s2); s2=re.sub(r'^(\w+) -= 1$',r'\1--',s2)
    if mode==1 and ini: b2.append(('st',[ini+';'])); ini=''
    return b2+p2,('for',ini,strip(c),s2,body2)
def index(t,D,ch,key):
    """strength-reduced pointers and down counters back to indexes"""
    T={}
    for l in D:
        m=re.match(r'    (.*?)([ *]+)(\w+);$',l)
        if m: T[m[3]]=(m[1]+m[2]).strip()
    def lp(t):
        out=[]
        for x in t:
            if x[0]=='if': out.append(('if',x[1],lp(x[2]),lp(x[3]))); continue
            if x[0] in('do','while','gl'): out.append((x[0],x[1],lp(x[2]))); continue
            if x[0]=='switch': out.append(('switch',x[1],[(c,lp(b)) for c,b in x[2]])); continue
            if x[0]!='for': out.append(x); continue
            _,ini,c,s,b=x; b=lp(b); key[0]+=1; md=ch(f'idx{key[0]}',2)
            if md: out.append(('for',ini,c,s,b)); continue
            m=re.match(r'(\w+)(--)$',s); m2=re.match(rf'(\w+) (>=|!=|>) 0U?$',c); m3=re.match(r'(\w+) = (.*)$',ini)
            if m and m2 and m3 and m[1]==m2[1]==m3[1] and nuse(b,m[1])==0:
                v=m[1]; n=m3[2]
                if m2[2]=='>=': n=str(int(n,0)+1) if re.fullmatch(r'0x\w+|\d+',n) else n+' + 1'
                ini,c,s=f'{v} = 0',f'{v} < {n}',f'{v}++'
            m=re.match(r'(\w+)\+\+$',s); m3=re.match(r'(\w+) = 0$',ini)
            if m and m3:
                i=m[1]
                for k in range(len(b)-1,-1,-1):
                    y=b[k]
                    if y[0]!='st' or len(y[1])!=1: continue
                    q=re.match(r'(\w+) \+= (\w+);$',y[1][0]); by=None
                    if q and q[1]!=i and re.fullmatch(r'0x\w+|\d+',q[2]): p,st=q[1],int(q[2],0)
                    else:
                        q=re.match(r'(\w+) = \([\w ]+\*+\) \(\(char \*\) \1 \+ (\w+)\);$',y[1][0])
                        if not q or not re.fullmatch(r'0x\w+|\d+',q[2]): continue
                        p,by=q[1],int(q[2],0); st=0
                    j=next((j for j in range(len(out)-1,-1,-1) if out[j][0]=='st' and len(out[j][1])==1 and re.match(rf'{p} = ',out[j][1][0])),None)
                    if j is None or sum(bool(re.match(rf'{p} (\+|-)?= ',l)) for l in lines(b))!=1: continue
                    if nuse(out[j+1:],p): continue
                    base=re.match(rf'{p} = (.*);$',out[j][1][0])[1]; ty=T.get(p,'int')
                    ptr=ty.endswith('*')
                    if not ptr:
                        rep=lambda l:re.sub(rf'\b{p}\b',f'({i} * {st})' if st!=1 else i,l) if base=='0' else re.sub(rf'\b{p}\b',f'({base} + {i} * {st})',l)
                    elif by is not None:
                        E=f'(({ty}) ((char *) {atom(base)} + {i} * {by}))'
                        rep=lambda l:re.sub(rf'\b{p}\b',lambda _:E,l)
                    else:
                        ix=i if st==1 else f'{i} * {st}'; A=atom(base)
                        def rep(l,A=A,ix=ix,p=p):
                            l=re.sub(rf'\b{p}->',lambda _:f'{A}[{ix}].',l); l=re.sub(rf'(?<![\w)])\*{p}\b(?!\[|->)',lambda _:f'{A}[{ix}]',l)
                            l=re.sub(rf'\b{p}\[(\w+)\]',lambda q:f'{A}[{ix} + {q[1]}]' if q[1]!='0' else f'{A}[{ix}]',l)
                            return re.sub(rf'\b{p}\b',lambda _:f'&{A}[{ix}]',l)
                    b=b[:k]+b[k+1:]; b=mp(b,rep); c=rep(c); del out[j]
            out.append(('for',ini,c,s,b))
        return out
    return lp(t)
def atom(b):
    b=strip(b); return b if re.fullmatch(r'\w+(?:(?:->|\.)\w+)*',b) else f'({b})'
def mp(t,f):
    out=[]
    for x in t:
        if x[0]=='st': out.append(('st',[f(l) for l in x[1]]))
        elif x[0]=='ret': out.append(('ret',f(x[1])))
        elif x[0]=='if': out.append(('if',f(x[1]),mp(x[2],f),mp(x[3],f)))
        elif x[0]=='gl': out.append(('gl',x[1],mp(x[2],f)))
        elif x[0] in('do','while'): out.append((x[0],f(x[1]),mp(x[2],f)))
        elif x[0]=='for': out.append(('for',f(x[1]),f(x[2]),f(x[3]),mp(x[4],f)))
        elif x[0]=='loop': out.append(('loop',mp(x[1],f)))
        elif x[0]=='switch': out.append(('switch',f(x[1]),[(c,mp(b,f)) for c,b in x[2]]))
        else: out.append(x)
    return out
def inner_loop(q,i,sw=0):
    k=len(q[i])-len(q[i].lstrip())
    for j in range(i-1,-1,-1):
        l=q[j]; m=len(l)-len(l.lstrip())
        if m<k and l.strip() and not re.match(r'\w+:$',l.strip()):
            if re.match(r'(for|while|do)\b'+('|switch\\b' if sw else ''),l.strip()): return True
            k=m
    return False
def swtree(t):
    """nested tests of one variable against constants"""
    C=r'\(?(\w+)\)? (==|!=|<|<=|>|>=) (-?(?:0x[0-9A-F]+|\d+))U?'
    m=re.fullmatch(C,strip(t[0][1])) if len(t)==1 and t[0][0]=='if' else None
    if not m: return None
    V=m[1]; K=set(); n=[0]
    def col(t):
        m=re.fullmatch(C,strip(t[0][1])) if len(t)==1 and t[0][0]=='if' else None
        if m and m[1]==V: K.add(int(m[3],0)); n[0]+=1; col(t[0][2]); col(t[0][3])
    col(t)
    if n[0]<2: return None
    def ev(t,v):
        m=re.fullmatch(C,strip(t[0][1])) if len(t)==1 and t[0][0]=='if' else None
        if not m or m[1]!=V: return t
        return ev(t[0][2] if eval(f'{v}{m[2]}{int(m[3],0)}') else t[0][3],v)
    ks=set(k+d for k in K for d in(-1,0,1)); lo,hi=min(ks),max(ks); val={k:ev(t,k) for k in range(lo,hi+1)} if hi-lo<300 else None
    if val is None or repr(val[lo])!=repr(val[hi]): return None
    D=repr(val[lo]); G=[]
    for k in range(lo,hi+1):
        r=repr(val[k])
        if r==D: continue
        for g in G:
            if g[2]==r: g[0].append(k); break
        else: G.append(([k],val[k],r))
    if sum(len(g[0]) for g in G)<2 or sum(len(g[0]) for g in G)>24: return None
    return V,[(g[0],g[1]) for g in G],val[lo]
def emit(t,ch,key,n,tail,loop,L):
    """tail: falling off the end equals 'ret'/'cont'/None"""
    p=' '*n
    for k,x in enumerate(t):
        last=k==len(t)-1
        if x[0]=='st': L+= [p+l for l in x[1]]
        elif x[0]=='ret':
            if not(x[1]=='return;' and last and tail=='ret'): L.append(p+x[1])
        elif x[0]=='cont':
            if not(last and tail=='cont'): L.append(p+'continue;')
        elif x[0]=='brk': L.append(p+'break;')
        elif x[0]=='gl':
            q=[]; emit(x[2],ch,key,n,None,1,q); q=[re.sub(r'^( *)continue;$',rf'\1goto {x[1]};',l) if not inner_loop(q,i) else l for i,l in enumerate(q)]; q=[re.sub(r'^( *)break;$',rf'\1goto {x[1]}_end;',l) if not inner_loop(q,i,1) else l for i,l in enumerate(q)]
            if q and q[-1].strip()==f'goto {x[1]}_end;': q.pop()
            L.append(f'{x[1]}:'); L+=q
            if any(f'goto {x[1]}_end;' in l for l in q): L+= [f'{x[1]}_end:']+[p+';']*(last)
        elif x[0]=='while': L.append(p+f'while ({x[1]}) {{'); emit(x[2],ch,key,n+4,'cont',1,L); L.append(p+'}')
        elif x[0]=='do': L.append(p+'do {'); emit(x[2],ch,key,n+4,'cont',1,L); L.append(p+f'}} while ({x[1]});')
        elif x[0]=='for': L.append(p+f'for ({x[1]}; {x[2]}; {x[3]}) {{'); emit(x[4],ch,key,n+4,'cont',1,L); L.append(p+'}')
        elif x[0]=='switch':
            L.append(p+f'switch ({x[1]}) {{')
            for v,b in x[2]:
                L+= [p+('default:' if c is None else f'case {c}:') for c in v]; emit(b,ch,key,n+4,None,loop,L)
                if not ends(b): L.append(p+'    break;')
            L.append(p+'}')
        elif x[0]=='if':
            key[0]+=1; m=ch(f'if{key[0]}',2); c,T,F=x[1],x[2],x[3]
            if not T and not F: L.append(p+c+';') if '(' in c else 0; continue
            if m^(tail=='cont' and last and F in([('brk',)],) or 0): c,T,F=neg(c),F,T
            tl=tail if last else None
            sw=swtree([x])
            if sw:
                z=ch(f'sw{key[0]}',4)
                if z<3:
                    V,G,D=sw; triv0=not D or tail=='ret' and D==[('ret','return;')] and last or tail=='cont' and D==[('cont',)] and last
                    G=G if z!=2 else G[::-1]; A=[(v,b) for v,b in G]
                    if not triv0: A=A+[([None],D)] if z!=1 else [([None],D)]+A
                    elif z==1: continue_=0
                    L.append(p+f'switch ({V}) {{')
                    for v,b in A:
                        L+= [p+('default:' if c is None else f'case {c}:') for c in v]
                        q=[]; emit(b,ch,key,n+4,None if any(y==('brk',) for y in flatn(b)) else 'cont' if tail=='cont' and last else None,loop,q)
                        if any(l.strip()=='break;' and not inner_loop(q,i,1) for i,l in enumerate(q)): q=[l.replace('break;','goto brk;') if l.strip()=='break;' and not inner_loop(q,i,1) else l for i,l in enumerate(q)]
                        L+=q
                        if not ends(b) or b and b[-1]==('cont',) and not(q and q[-1].strip()=='continue;'): L.append(p+'    break;')
                    L.append(p+'}'); continue
            e=lambda z:ends(z)
            triv=lambda z:not z or tl=='ret' and z==[('ret','return;')] or tl=='cont' and z==[('cont',)]
            if triv(T) and not triv(F): c,T,F=neg(c),F,T
            # merge && chains
            while len(T)==1 and T[0][0]=='if' and triv(F) and (triv(T[0][3]) or triv(T[0][2])) and ch(f'and{key[0]}',2)==0:
                y=T[0]; c2,T2=(y[1],y[2]) if triv(y[3]) else (neg(y[1]),y[3])
                w=lambda s:f'({s})' if any(o in s for o in OPS+[' || ',' & ',' = ']) else s
                c=(c if ' && ' in c and not cut(c,' || ')[1:] else w(c))+' && '+w(c2); T=T2
            L.append(p+f'if ({c}) {{')
            if triv(F): emit(T,ch,key,n+4,tl,loop,L); L.append(p+'}')
            elif e(T): emit(T,ch,key,n+4,None,loop,L); L.append(p+'}'); emit(F,ch,key,n,tl,loop,L)
            else:
                emit(T,ch,key,n+4,tl,loop,L)
                if len(F)==1 and F[0][0]=='if':
                    sub=[]; emit(F,ch,key,n,tl,loop,sub)
                    if sub and sub[0].startswith(p+'if (') and not any(l.startswith(p) and l[n]!=' ' and l[n]!='}' for l in sub[1:]): L.append(p+'} else '+sub[0].strip()); L+=sub[1:]; continue
                L.append(p+'} else {'); emit(F,ch,key,n+4,tl,loop,L); L.append(p+'}')
def render(o,cfg):
    h,D,ns=norm(o); P,lab=lower(ns); used={}
    def ch(k,n): used[k]=n; return cfg.get(k,0)%n
    f=Fl(P,lab); f.loops(); f.count=0
    opt={'exp':cfg.get('exp',1)}
    t=f.walk(f.n(0),(None,None,None,None),opt)
    if cfg.get('rs',1): t=retsub(t)
    if t and t[-1]==('ret','return;'): pass
    t=mkloops(t,ch,[0]); t=guard(t,ch,[0])
    if cfg.get('ix',1): t=index(t,D,ch,[0])
    L=[]; emit(t,ch,[0],4,'ret' if re.match(r'(static )?void ',h.split('\n')[-3] if h.count('\n')>2 else h) else None,0,L)
    if not re.search(r'^void ',h,re.M) and L and L[-1]=='    return;': L.pop()
    if len(L)>400: raise Fail('long')
    b='\n'.join(L); D=[l for l in D if len(re.findall(rf'\b{re.search(chr(92)+"b("+chr(92)+"w+)(?:"+chr(92)+"[.*"+chr(92)+"])?;$|"+chr(92)+"("+chr(92)+"*("+chr(92)+"w+)",l)[1] or "sp"}\b',b))]
    return h+'\n'.join(D+['']*bool(D)+L)+'\n}\n',used
def score(r): return 0 if r[0][:5]=='MATCH' else (r[3] if len(r)>3 else r[1]) if r[0] in('DIFF','SHAPE') else 9999
def climb(a,o,comp,secs):
    t0=time.time(); best=(10**6,None,None,None,None); seen={}
    def ev(cfg):
        nonlocal best
        try: s,u=render(o,cfg)
        except Fail as e: return None,None
        except RecursionError: return None,None
        if s in seen: return seen[s],u
        r=comp(a,s,'rs'); k=score(r); seen[s]=k
        if k<best[0]: best=(k,s,r,dict(cfg),u)
        return k,u
    err=None
    for e in(1,0,3):
        for rs in(1,0):
            for ix in(1,0):
                ev({'exp':e,'rs':rs,'ix':ix})
                if best[0]==0: return best
    if best[1] is None: return None
    imp=True
    while imp and best[0] and best[0]<9999 and time.time()-t0<secs:
        imp=False; k0,_,_,cfg,u=best
        for key,n in list(u.items()):
            for v in range(n):
                if v==cfg.get(key,0): continue
                k,_=ev({**cfg,key:v})
                if best[0]<k0: imp=True; break
                if time.time()-t0>secs: break
            if imp or time.time()-t0>secs: break
    return best
def job(j):
    import auto
    a,o,s0,secs=j
    try: norm_ok=norm(o)
    except (Fail,AssertionError) as e: return a,None,'F '+str(e)[:30]
    try: b=climb(a,o,auto.comp,secs)
    except Exception as e: return a,None,'X '+repr(e)[:80]
    if b is None: return a,None,'F render'
    return a,b,s0
if __name__=='__main__':
    A=sys.argv[1:]; secs=5
    if '-t' in A: i=A.index('-t'); secs=float(A[i+1]); del A[i:i+2]
    sys.argv=['x']; import auto,pickle,collections
    from multiprocessing import Pool
    res=pickle.load(open(auto.S+'au/res.pkl','rb')); J=[]
    for a,(r,o) in res.items():
        if r[0][:5]=='MATCH' or r[0]=='UNSET' or (A and f'{a:x}' not in A): continue
        o=open(f'{auto.OUT}/{a:x}.c').read()
        if A or re.search(r'goto|do \{|return (var|temp)_|\|\||&&|= 0, ',o) or 1: J.append((a,o,score(r) if r[0] in('DIFF','SHAPE') else 9999,secs))
    C=collections.Counter(); won=[]
    with Pool(12) as p:
        for a,b,s0 in p.imap_unordered(job,J,4):
            if b is None: C[s0]+=1; continue
            if b[0]==0: C['match']+=1; won.append(a)
            elif b[0]<s0: C['better']+=1
            else: C['same']+=1; continue
            open(f'{auto.OUT}/{a:x}.c','w').write(b[1]); res[a]=(b[2],b[1])
    pickle.dump(res,open(auto.S+'au/res.pkl','wb'))
    print(C.most_common(25)); print('matched',' '.join(f'{a:x}' for a in sorted(won))); print('total',sum(r[0][:5]=='MATCH' for r,_ in res.values()))
