"""rebuild switch statements from compare trees and gotos"""
import re
CMP=r'\(?(?:\((?:unsigned )?int\) )?\(?(\w+)(?: ([+-]) (0x[0-9A-F]+|\d+)U?)?\)? (==|!=|<|<=|>|>=) (-?(?:0x[0-9A-F]+|\d+))(U?)\)?'
def num(s): return int(s,0)
class Fail(Exception): pass
def parse(L,i,n):
    """statements at indentation n from line i: list of nodes; returns (nodes,next)"""
    out=[]
    while i<len(L):
        l=L[i]; s=l.strip()
        if not s: i+=1; continue
        m=re.match(r'(\w+):$',s)
        if m and not s.startswith(('default','case')): out.append(('lab',m[1])); i+=1; continue
        q=re.match(r'(case (.*)|default):$',s)
        if q: out.append(('case',None if q[1]=='default' else num(q[2]))); i+=1; continue
        k=len(l)-len(l.lstrip())
        if k<n or s.startswith('}'): return out,i
        m=re.match(r'if \((.*)\) \{$',s)
        if m:
            arms=[]; cond=m[1]; j=i+1; a,j=parse(L,j,k+4); arms.append((cond,a)); els=[]
            while L[j].strip()!='}':
                t=L[j].strip(); q=re.match(r'\} else if \((.*)\) \{$',t)
                if q: a,j=parse(L,j+1,k+4); arms.append((q[1],a)); continue
                if t=='} else {': els,j=parse(L,j+1,k+4); continue
                raise Fail('if '+t)
            for c,a in reversed(arms): els=[('if',c,a,els)]
            out+=els; i=j+1; continue
        m=re.match(r'switch \((.*)\) \{$',s)
        if m:
            j=i+1; body=[]
            while L[j].strip()!='}':
                t=L[j].strip()
                if not t: j+=1; continue
                a,j2=parse(L,j,k+4)
                if j2==j: raise Fail('switch '+t)
                body+=a; j=j2
            out.append(('switch',m[1],body,[x[k:] for x in L[i:j+1]])); i=j+1; continue
        if s.endswith('{'):
            d=0;j=i
            while True:
                d+=L[j].count('{')-L[j].count('}'); j+=1
                if d==0: break
            out.append(('raw',[x[k:] for x in L[i:j]])); i=j; continue
        out.append(('raw',[s])); i+=1
    return out,i
def flat(nodes):
    P=[]; lab={}; cnt=[0]; CASE={}
    def new(): cnt[0]+=1; return f'@{cnt[0]}'
    def has(ns):
        for x in ns:
            if x[0]=='lab': return True
            if x[0]=='raw' and any(re.search(r'\bgoto\b',y) for y in x[1]): return True
            if x[0]=='if' and (has(x[2]) or has(x[3])): return True
            if x[0]=='switch' and has(x[2]): return True
        return False
    def go(ns,V,brk):
        for x in ns:
            if x[0]=='lab': lab[x[1]]=len(P)
            elif x[0]=='case': CASE[x[1]]=len(P)
            elif x[0]=='raw':
                s=x[1]
                m=re.match(r'goto (\w+);$',s[0])
                if m: P.append(('goto',m[1]))
                elif s[0]=='break;' and brk: P.append(('goto',brk))
                elif re.match(r'return\b',s[0]): P.append(('ret',s[0]))
                elif len(s)>1 and any('goto' in y for y in s): raise Fail('goto in loop')
                else: P.append(('st',s))
            elif x[0]=='if':
                m=re.fullmatch(CMP,x[1])
                if not m and re.search(rf'\b{V}\b',x[1]) and ('&&' in x[1] or '||' in x[1]):
                    t,e,f=new(),new(),new(); shortc(x[1],t,e,V); lab[t]=len(P); go(x[2],V,brk); P.append(('goto',f)); lab[e]=len(P); go(x[3],V,brk); lab[f]=len(P); continue
                if m and m[1]==V:
                    e,f=new(),new(); P.append(('br',m.groups(),e,x[1])); go(x[2],V,brk); P.append(('goto',f)); lab[e]=len(P); go(x[3],V,brk); lab[f]=len(P)
                elif has(x[2]) or has(x[3]) or 1:
                    e,f=new(),new(); P.append(('cond',x[1],e)); go(x[2],V,brk); P.append(('goto',f)); lab[e]=len(P); go(x[3],V,brk); lab[f]=len(P)
            else:
                if x[1]!=V: 
                    if has(x[2]): raise Fail('other switch')
                    P.append(('st',x[3])); continue
                e=new(); P.append(('sw',e)); BRK.append(e)
                go(x[2],V,e); lab[e]=len(P)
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
            if c[i]=='"': q=not q
            if not q:
                d+=(c[i] in '([')-(c[i] in ')]')
                if d==0 and c[i:i+len(ops)]==ops: out.append(c[b:i]); b=i+len(ops); i=b; continue
            i+=1
        return out+[c[b:]]
    def shortc(c,t,f,V):
        c=strip(c); k=cut(c,', ')
        if len(k)>1:
            for y in k[:-1]: P.append(('st',[y.strip()+';']))
            return shortc(k[-1],t,f,V)
        k=cut(c,' || ')
        if len(k)>1:
            for y in k[:-1]: n=new(); shortc(y,t,n,V); lab[n]=len(P)
            return shortc(k[-1],t,f,V)
        k=cut(c,' && ')
        if len(k)>1:
            for y in k[:-1]: n=new(); shortc(y,n,f,V); lab[n]=len(P)
            return shortc(k[-1],t,f,V)
        if c.startswith('!('): return shortc(c[1:],f,t,V)
        m=re.fullmatch(r'\((.*)\) == 0',c)
        if m and re.search(CMP,m[1]): return shortc(m[1],f,t,V)
        m=re.fullmatch(CMP,c)
        P.append(('br',m.groups(),f,c) if m and m[1]==V else ('cond',c,f)); P.append(('goto',t))
    BRK=[]
    return P,lab,go,CASE
OPS={'==':lambda a,b:a==b,'!=':lambda a,b:a!=b,'<':lambda a,b:a<b,'<=':lambda a,b:a<=b,'>':lambda a,b:a>b,'>=':lambda a,b:a>=b}
def rebuild(o,mode=0):
    i=o.index('\n{\n'); head=o[:i+3]; L=o[i+3:].rstrip('\n').split('\n')
    assert L[-1]=='}'; L=L[:-1]
    d=0
    while d<len(L) and (re.match(r'    [\w ]+?[ *]+\w+(\[\w+\])*;$',L[d]) and not L[d].strip().startswith(('return','goto')) or not L[d].strip()): d+=1
    decl=L[:d]; body=L[d:]
    nodes,e=parse(body,0,4)
    if e!=len(body): raise Fail('parse end '+body[e])
    # first top-level compare tree or switch
    for z,x in enumerate(nodes):
        if x[0]=='switch' and re.fullmatch(r'\w+',x[1]): V=x[1]; break
        if x[0]=='if' and (m:=re.fullmatch(CMP,x[1])):
            V=m[1]
            t=str(x)+str(nodes[z+1:])
            if len(re.findall(rf"'\(?(?:\([\w ]+\) )?\(?{V}(?: [+-] \w+)?\)? (?:==|!=|<|<=|>|>=) ",t))>=2: break
    else: raise Fail('no tree')
    if z and nodes[z-1][0]=='lab' and 0: raise Fail('label before')
    P,lab,go,CASE=flat(nodes)
    rest=nodes[z:]; go(rest,V,None); END=len(P)
    pre=nodes[:z]
    if 'goto' in str(pre): raise Fail('goto before')
    for x in P:
        if x and x[0]=='goto' and x[1] not in lab: raise Fail('label '+x[1])
    K=set()
    for x in P:
        if x[0]=='br': 
            c=num(x[1][4])-(num(x[1][2])*(1 if x[1][1]=='+' else -1) if x[1][2] else 0); K|={c-1,c,c+1}
            if x[1][5] or 0: K|={-(num(x[1][2]) if x[1][1]=='+' else -num(x[1][2])) if x[1][2] else 0}; b=-(num(x[1][2]) if x[1][1]=='+' else -num(x[1][2])) if x[1][2] else 0; K|={b-1,b,b+1}
        if x[0]=='sw':
            for c in CASE:
                if c is not None: K|={c-1,c,c+1}
    lo,hi=min(K),max(K)
    if hi-lo>400: vals=sorted(K)
    else: vals=list(range(lo,hi+1))
    P0={}
    if z and nodes[z-1][0]=='raw' and (q:=re.match(r'(var_\w+) = (-?\w+|".*"|&?D_\w+);$',nodes[z-1][1][0])): P0={q[1]:q[2]}
    def dispatch(v):
        """first instruction that is not a test of V"""
        p=0; pend=dict(P0)
        for _ in range(300):
            if p>=END: return (END,tuple(sorted(pend.items())))
            x=P[p]
            if x[0]=='goto': p=lab[x[1]]; continue
            if x[0]=='br':
                (a,sg,k,op,c,u),els=x[1],x[2]; y=v+(num(k) if sg=='+' else -num(k)) if k else v
                if u: y&=0xFFFFFFFF
                p=p+1 if OPS[op](y,num(c)) else lab[els]; continue
            if x[0]=='sw': p=CASE.get(v,CASE.get(None,lab[x[1]])); continue
            q=re.match(r'(var_\w+) = (-?\w+|".*"|&?D_\w+);$',x[1][0]) if x[0]=='st' else None
            if q and p+1<END:
                # assignment made before the remaining tests (a filled delay slot)
                r=p+1
                while r<END and P[r][0]=='goto': r=lab[P[r][1]]
                if r<END and (P[r][0] in('br','sw') or P[r][0]=='st' and re.match(q[1]+' = ',P[r][1][0]) or P[r][0]=='ret' and re.fullmatch(rf'return (?:\([\w *]+\) )?{q[1]};',P[r][1])): pend[q[1]]=q[2]; p=r; continue
            return (p,tuple(sorted(pend.items())))
        raise Fail('dispatch loop')
    T={v:dispatch(v) for v in vals}
    def LAST(): return FIN[0]
    FIN=[END]
    # leaves: linear code from each entry
    def norm(p):
        for _ in range(100):
            if p<len(P) and p!=FIN[0] and P[p][0]=='goto': p=lab[P[p][1]]
            else: return p
        raise Fail('goto loop')
    # reachability: successors
    def succ(p):
        x=P[p]
        if x[0]=='st': return [norm(p+1)]
        if x[0]=='cond': return [norm(p+1),norm(lab[x[2]])]
        if x[0]=='ret': return []
        if x[0]=='br': return [norm(p+1),norm(lab[x[2]])]
        raise Fail('test inside leaf')
    def reach(p):
        S=set(); W=[p]
        while W:
            q=W.pop()
            if q in S: continue
            S.add(q)
            if q<len(P) and q!=FIN[0]: W+=succ(q)
        return S
    LV={}
    def live(p,w):
        return any(re.search(rf'\b{w}\b',P[q][1] if P[q][0]!='st' else ' '.join(P[q][1])) for q in reach(p) if q<END)
    reach0=None
    TT=T; ENTR={}
    def key(t):
        p,pd=t; pd=tuple((a,b) for a,b in pd if live(p,a) and P0.get(a)!=b)
        if p<END and P[p][0]=='ret' and (q:=re.match(r'return (?:\([\w *]+\) )?(var_\w+);$',P[p][1])):
            d=dict(t[1])
            if q[1] in d: return ('R',P[p][1].replace(q[1],d[q[1]]))
        return (p,pd)
    NEW={}
    def mk(k):
        if k in NEW: return NEW[k]
        if k[0]=='R': NEW[k]=len(P); P.append(('ret',k[1])); return NEW[k]
        if not k[1]: NEW[k]=k[0] if k[0]<END else len(P); 
        if k[1] or k[0]>=END:
            NEW[k]=len(P)
            for a,b in k[1]: P.append(('st',[f'{a} = {b};']))
            P.append(('goto','@end' if k[0]>=END else f'@p{k[0]}'))
            if k[0]<END: lab[f'@p{k[0]}']=k[0]
        return NEW[k]
    P.append(('ret','')); lab['@end']=END; FIN[0]=END
    T={v:mk(key(t)) for v,t in T.items()}
    dfl=T[vals[-1]]; ent=sorted(set(T.values()))
    def pos(p):
        while p>END and P[p][0]!='ret': p+=1
        return p
    ordk={}
    for v in vals:
        k0=TT[v]; ordk[T[v]]=min(ordk.get(T[v],1e9),k0[0])
    if T[vals[0]]!=dfl: raise Fail('ends differ')
    R={p:reach(p) for p in ent}
    # code after the switch: smallest instruction reached by every leaf from which all is common
    com=set.intersection(*R.values()) if R else set()
    tail=END
    c2=sorted(com-set())
    for t in c2:
        if t in ent and len(ent)>1 and t!=dfl and 0: continue
        if all((q>=t)==(q in reach(t)) for p in ent for q in R[p]): tail=t; break
    # emit structured code from instruction p to stop
    def emit(p,stop,n,depth=0):
        out=[]
        if depth>12: raise Fail('deep')
        while True:
            p=norm(p)
            if p in stop or p==END: return out,p
            x=P[p]
            if x[0]=='st': out+=[' '*n+y for y in x[1]]; p+=1; continue
            if x[0]=='ret': out.append(' '*n+x[1]); return out,None
            if x[0] in('cond','br'):
                if x[0]=='br': x=('cond',x[3],x[2])
                a,b=norm(p+1),norm(lab[x[2]])
                ra,rb=reach(a),reach(b); j=sorted(ra&rb)
                j=next((q for q in j if all((w in reach(q)) or (w not in (ra&rb)) for w in ra&rb)),None)
                st=stop|({j} if j is not None else set())
                A,ea=emit(a,st,n+4,depth+1); B,eb=emit(b,st,n+4,depth+1)
                if ea is None and eb is not None and not (j is not None and 0):
                    out+=[' '*n+f'if ({x[1]}) {{']+A+[' '*n+'}']
                    out+=[y[4:] for y in B]; p=eb; continue
                if A: out+=[' '*n+f'if ({x[1]}) {{']+A+([' '*n+'} else {']+B if B else [])+[' '*n+'}']
                elif B: out+=[' '*n+f'if ({neg(x[1])}) {{']+B+[' '*n+'}']
                if ea is None and eb is None: return out,None
                if ea!=eb and None not in(ea,eb): raise Fail('split exit')
                p=ea if ea is not None else eb; continue
            raise Fail('inner '+x[0])
    grp={}
    for v in vals: grp.setdefault(T[v],[]).append(v)
    order=sorted([p for p in ent if p!=tail],key=lambda p:(ordk[p],p)); out=[]
    if mode==1 and dfl in order: order.remove(dfl); order.insert(0,dfl)
    if mode in(2,3):
        order.sort(key=lambda p:min(grp[p]))
        if dfl in order: order.remove(dfl); order.insert(0 if mode==3 else len(order),dfl)
    if mode==4 and dfl in order: order.remove(dfl); order.append(dfl)
    if tail in grp and tail!=dfl: order.append(tail)
    stops=set(ent)|{tail}
    for k,p in enumerate(order):
        lb=[]
        if p==dfl: lb=['default:']
        else:
            if len(grp[p])>40: raise Fail('range')
            lb=[f'case {v}:' if abs(v)<10 else f'case {v:#x}:'.replace('0x','0x') for v in grp[p]]
        out+=[' '*4+y for y in lb]
        if p==tail: out.append(' '*8+'break;'); continue
        c,e=emit(p,stops-{p},8); out+=c
        if e is None: continue
        if e==tail or e==END: out.append(' '*8+'break;')
        elif k+1<len(order) and e==order[k+1]: continue
        else:
            # shared code: repeat it
            n=0
            while e is not None and e!=tail and e!=END:
                c,e=emit(e,stops-{e},8); out+=c; n+=1
                if n>4: raise Fail('chain')
            if e is not None: out.append(' '*8+'break;')
    if out and out[-1].strip()=='break;' and out[-2].strip() in('default:',) : out=out[:-2]
    i0=body_index(body,z)
    if P0 and not any(re.search(rf'\b{w}\b',' '.join(out)) or tail<END and live(tail,w) for w in P0): i0=body_index(body,z-1)
    T_=[]
    if tail<END:
        c,e=emit(tail,set(),4); T_=c
    n=head+'\n'.join(decl+([''] if decl else [])+[x for x in body[:i0]]+[f'    switch ({V}) {{']+out+['    }']+T_+['}'])+'\n'
    return n
def blocks(o):
    """function text for each nested block, with a way to put the result back"""
    i=o.index('\n{\n'); L=o[i+3:].rstrip('\n').split('\n')
    for a,l in enumerate(L):
        if not l.endswith('{') : continue
        n=len(l)-len(l.lstrip()); b=a+1
        while b<len(L) and not (L[b].strip().startswith('}') and len(L[b])-len(L[b].lstrip())==n): b+=1
        body=[x[n:] for x in L[a+1:b]]
        if len(body)<5 or any(re.match(r'\s*(case .*|default):',x) for x in L[a+1:b]) and l.strip().startswith('switch'): continue
        yield o[:i+3]+'\n'.join(body)+'\n}\n',(lambda new,a=a,b=b,n=n:o[:i+3]+'\n'.join(L[:a+1]+[(' '*n+x if x else x) for x in new[new.index('\n{\n')+3:].rstrip('\n').split('\n')[:-1]]+L[b:])+'\n')
def candidates(o,seen=None,deep=0):
    err='none'
    for m in range(5):
        try: yield rebuild(o,m)
        except Fail as e: err=str(e); break
        except Exception as e: err='exc '+repr(e); break
    if err!='none' or deep==0:
        if 'label' in err or 'goto' in err or err!='none':
            for f,put in blocks(o):
                for m in range(5):
                    try: n=rebuild(f,m)
                    except Exception as e: break
                    yield put(n)
    LAST[0]=err
LAST=['']
def neg(c):
    m=re.fullmatch(r'([^&|()]+|[^&|]*\([^&|]*\)[^&|]*) (==|!=|<|>=|>|<=) ([^&|()]+)',c)
    if m: return f'{m[1]} {dict(zip(("==","!=","<",">=",">","<="),("!=","==",">=","<","<=",">")))[m[2]]} {m[3]}'
    if c.startswith('!') and re.fullmatch(r'!\w+\([^()]*\)|!\w+|!\([^()]*\)',c): return c[1:]
    if re.fullmatch(r'\w+\([^()]*\)',c): return '!'+c
    return f'!({c})'
def body_index(body,z):
    """line where top-level node z starts"""
    i=0;k=0
    while k<z:
        l=body[i]
        if not l.strip(): i+=1; continue
        if re.match(r'\w+:$',l): k+=1; i+=1; continue
        d=0
        while True:
            d+=body[i].count('{')-body[i].count('}'); i+=1
            if d==0 and not (i<len(body) and body[i-1].strip().startswith('}') and False): break
        k+=1
    while i<len(body) and not body[i].strip(): i+=1
    return i
if __name__=='__main__':
    import sys,pickle,collections; sys.path.insert(0,'/tmp/claude-1000/s/614999242243/scratchpad')
    import auto
    res=pickle.load(open(auto.S+'au/res.pkl','rb')); c=collections.Counter(); w=0
    from multiprocessing import Pool
    def f(a):
        r,o=res[a]; o=open(f'{auto.OUT}/{a:x}.c').read()
        best=None; seen=set(); k=0
        for d in range(3):
            src=best[1] if best else o; imp=False
            for n in candidates(src):
                if n in seen: continue
                seen.add(n); k+=1; r=auto.comp(a,n,'s')
                if best is None or sc(r)<sc(best[0]): best=(r,n); imp=True
                if sc(r)==0: return a,'ok',n,r
            if not imp: break
        if best is None: return a,'fail '+LAST[0][:18],None,None
        return a,'ok',best[1],best[0]
    sc=lambda r:0 if r[0][:5]=='MATCH' else (r[3] if len(r)>3 else r[1]) if r[0] in('DIFF','SHAPE') else 9999
    J=[a for a,(r,o) in res.items() if r[0][:5]!='MATCH' and r[0] in('DIFF','SHAPE','CERR') and re.search(r'goto|switch|case',o)]
    if sys.argv[1:]: J=[int(x,16) for x in sys.argv[1:] if x[0]!='-']
    sc=lambda r:0 if r[0][:5]=='MATCH' else (r[3] if len(r)>3 else r[1]) if r[0] in('DIFF','SHAPE') else 9999
    with Pool(12) as p:
        for a,k,n,r in p.imap_unordered(f,J,2):
            c[k]+=1
            if '-v' in sys.argv: print(f'{a:x}',k,r); print(n)
            if r is None: continue
            c[r[0]]+=1
            if sc(r)<=sc(res[a][0]) and sc(r)<9999: 
                if sc(r)<sc(res[a][0]): w+=1
                res[a]=(r,n); open(f'{auto.OUT}/{a:x}.c','w').write(n)
    pickle.dump(res,open(auto.S+'au/res.pkl','wb'))
    print(len(J),c.most_common(30),'better',w,'total',sum(r[0][:5]=='MATCH' for r,_ in res.values()))
