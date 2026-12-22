"""semantics-preserving rewrites, greedy search. vary.py [-m MAXDIFF] [-t SECS] [FUNC..]"""
import sys,re,os,pickle,time,itertools
ARGS=sys.argv[1:]; sys.argv=['x']; sys.path.insert(0,'/tmp/claude-1000/s/614999242243/scratchpad')
import auto
from auto import comp,S,F
from multiprocessing import Pool
W=lambda v:rf'(?<![\w>.]){re.escape(v)}(?!\w)'
def split(o):
    i=o.index('\n{\n'); return o[:i+3],o[i+3:].rstrip('\n').split('\n')
def join(h,L): return h+'\n'.join(L)+'\n'
def ind(l): return len(l)-len(l.lstrip())
def block_end(L,i):
    d=0
    for j in range(i,len(L)):
        d+=L[j].count('{')-L[j].count('}')
        if j>i and d<=0: return j
        if j==i and d<=0: return None
    return None
def do_loops(L):
    for i,l in enumerate(L):
        if re.match(r' *do \{$',l):
            n=ind(l)
            for j in range(i+1,len(L)):
                m=re.match(r'( *)\} while \((.*)\);$',L[j])
                if m and len(m[1])==n: yield i,j,m[2]; break
def uses(v,L): return sum(len(re.findall(W(v),x)) for x in L)
def drop_decl(L,v):
    if uses(v,L)==1:
        return [x for x in L if not re.match(rf' +[\w ]+?[ *]+{re.escape(v)}(\[\w+\])?;$',x)]
    return L
def t_for(h,L):
    for i,j,c in do_loops(L):
        body=L[i+1:j]; n=ind(L[i])+4
        inc=[(k,m[2],m[3]) for k,x in enumerate(body) if (m:=re.match(r'( +)(\w+) ([+-])= 1;$',x)) and len(m[1])==n]
        for k,v,sg in inc:
            m=re.fullmatch(rf'(?:\(int\) )?{v} (<|!=|>=|>|<=) (-?\w+)',c)
            if not m: continue
            # init
            b=i-1; ini=None
            while b>=0 and re.match(r' +[^{}]*;$',L[b]) and ind(L[b])==ind(L[i]):
                q=re.match(rf' +{v} = (-?\w+);$',L[b])
                if q: ini=(b,q[1]); break
                b-=1
            if not ini: continue
            rest=body[:k]+body[k+1:]; pre=L[:ini[0]]+L[ini[0]+1:i]; post=L[j+1:]
            cop=[]
            for z,x in enumerate(body[k+1:]):
                q=re.match(rf' +(\w+) = {v};$',x)
                if q and ind(x)==n: cop.append((k+1+z,q[1]))
            after=[x for z,x in enumerate(body[k+1:]) if (k+1+z,) not in [(a,) for a,_ in cop]]
            if sg=='+':
                if uses(v,after): continue
                B=list(body); dl=[k]
                ok=True; P=list(pre)
                for z,w in cop:
                    q=[y for y,x in enumerate(P) if re.match(rf' +{w} = {re.escape(ini[1])};$',x)]
                    if not q or any(re.match(rf' *{w} [-+|&]?= ',x) for y,x in enumerate(body) if y!=z) : ok=False; break
                    P[q[-1]]=None; dl.append(z); B=[re.sub(W(w),v,x) for x in B]
                if not ok: 
                    B=list(body); dl=[k]; P=list(pre)
                    if cop: continue
                P=[x for x in P if x is not None]
                hd=f'{" "*(n-4)}for ({v} = {ini[1]}; {v} {m[1]} {m[2]}; {v} += 1) {{'
                yield f'for@{i}',h,P+[hd]+[x for y,x in enumerate(B) if y not in dl]+[' '*(n-4)+'}']+post
            else:
                if uses(v,rest) or uses(v,post): continue
                try: N=int(ini[1],0)
                except: 
                    if m[1] in('!=','>') and m[2]=='0': N=ini[1]
                    else: continue
                else:
                    if m[1]=='>=' and m[2]=='0': N+=1
                    elif not(m[1] in('!=','>') and m[2]=='0'): continue
                hd=f'{" "*(n-4)}for ({v} = 0; {v} < {N}; {v} += 1) {{'
                yield f'rfor@{i}',h,pre+[hd]+rest+[' '*(n-4)+'}']+post
def t_walk(h,L):
    # pointer walkers in for loops -> indexing
    for i,l in enumerate(L):
        m=re.match(r'( *)for \((\w+) = (\w+); .*; (\w+) \+= 1\) \{$',l)
        if not m or m[2]!=m[4]: continue
        j=block_end(L,i); 
        if j is None: continue
        n=len(m[1])+4; body=L[i+1:j]; v=m[2]
        for k,x in enumerate(body):
            q=re.match(r'( +)(\w+) \+= (\d+);$',x)
            if not q or len(q[1])!=n: continue
            p=q[2]; step=q[3]
            b=i-1;ini=None
            while b>=0 and re.match(r' +[^{}]*;$',L[b]):
                z=re.match(rf' +{p} = (.+);$',L[b])
                if z: ini=(b,z[1]); break
                b-=1
            if not ini or uses(p,L[j+1:]) or uses(p,body[k+1:]): continue
            if any(re.match(rf' *{p} [-+|&]?= ',y) for z,y in enumerate(body) if z!=k): continue
            base=ini[1]
            if re.search(r'temp|var|sp',base) and not re.fullmatch(r'&?sp[0-9A-F]+(\[0\])?|\w+',base): continue
            b_=base if re.fullmatch(r'\w+(?:(?:->|\.)\w+)*',base) else f'({base})'
            s0=m[3]
            ix=v if s0=='0' else f'{v} - {s0}'
            if step!='1': ix=f'{v} * {step}' if s0=='0' else f'({v} - {s0}) * {step}'
            B=[y for z,y in enumerate(body) if z!=k]
            B=[re.sub(rf'\*{p}(?!\w|\[|->)',lambda _:f'{b_}[{ix}]',y) for y in B]
            B=[re.sub(W(p)+r'->',lambda _:f'{b_}[{ix}].',y) for y in B]
            B=[re.sub(W(p)+r'\[(\w+)\]',lambda z:f'{b_}[{ix} + {z[1]}]',y) for y in B]
            B=[re.sub(W(p),lambda _:f'&{b_}[{ix}]',y) for y in B]
            yield f'walk@{i}{p}',h,drop_decl(L[:ini[0]]+L[ini[0]+1:i]+[l]+B+L[j:],p)
def t_goto(h,L):
    for i,l in enumerate(L):
        m=re.match(r'(loop_\d+):$',l)
        if not m: continue
        lb=m[1]; g=[k for k,x in enumerate(L) if re.search(rf'goto {lb};',x)]
        if not g: continue
        k=g[-1]
        if k<i or not re.match(r' *if \(',L[k-1]): continue
        c=re.match(r' *if \((.*)\) \{$',L[k-1])
        if not c or L[k+1].strip()!='}': continue
        n=' '*ind(L[k-1])
        mid=[re.sub(rf'goto {lb};','continue;',x) for x in L[i+1:k-1]]
        d=0; ok=True
        for x in mid:
            d+=x.count('{')-x.count('}')
            if d<0: ok=False
        if d or not ok:
            continue
        if len(g)==1: yield f'goto@{i}',h,L[:i]+[n+'do {']+['    '+x for x in mid]+[n+f'}} while ({c[1]});']+L[k+2:]
def t_while(h,L):
    for i,j,c in do_loops(L):
        q=re.match(r'( *)if \((.*)\) \{$',L[i-1]) if i else None
        if q and L[j+1].strip()=='}' :
            if q[2]==c:
                yield f'while@{i}',h,L[:i-1]+[f'{q[1]}while ({c}) {{']+[x[4:] for x in L[i+1:j]]+[q[1]+'}']+L[j+2:]
        # for with guard:  v = 0; if (n > 0) { do {...v += 1;} while (v < n); }
    for i,l in enumerate(L):
        m=re.match(r'( *)for \((\w+) = (\w+); (\w+) < ([^;]+); (.*)\) \{$',l)
        if m and i and (q:=re.match(r'( *)if \((.+)\) \{$',L[i-1])):
            j=block_end(L,i)
            if j and j+1<len(L) and L[j+1].strip()=='}' and q[2] in(f'{m[5]} > {m[3]}',f'{m[3]} < {m[5]}'):
                yield f'gfor@{i}',h,L[:i-1]+[x[4:] for x in L[i:j+1]]+L[j+2:]
def t_guardfor(h,L):
    # v = C; ... if (N > C) { do { .. v += 1 } while (v < N); }
    for i,j,c in do_loops(L):
        q=re.match(r'( *)if \((.+)\) \{$',L[i-1]) if i else None
        if not q or L[j+1].strip()!='}': continue
        m=re.fullmatch(r'(\w+) < (.+)',c)
        if not m: continue
        v,N=m[1],m[2]
        b=i-2; ini=None
        while b>=0 and re.match(r' +[^{}]*;$',L[b]):
            z=re.match(rf' +{v} = (-?\w+);$',L[b])
            if z: ini=(b,z[1]); break
            b-=1
        if not ini or q[2] not in(f'{N} > {ini[1]}',f'{ini[1]} < {N}'): continue
        body=L[i+1:j]; n=ind(L[i])+4
        ks=[k for k,x in enumerate(body) if x==' '*n+f'{v} += 1;']
        if len(ks)!=1 or uses(v,[x for x in body[ks[0]+1:]]): continue
        body=[x[4:] for k,x in enumerate(body) if k!=ks[0]]
        pre=[x[4:] if ind(x)>ind(q[0]) else x for x in L[ini[0]+1:i-1]]
        yield f'gfor2@{i}',h,L[:ini[0]]+pre+[f'{q[1]}for ({v} = {ini[1]}; {v} < {N}; {v} += 1) {{']+body+[q[1]+'}']+L[j+2:]
def neg(c):
    m=re.fullmatch(r'([^&|()]+|[^&|]*\([^&|]*\)[^&|]*) (==|!=|<|>=|>|<=) ([^&|()]+)',c)
    if m: return f'{m[1]} {dict(zip(("==","!=","<",">=",">","<="),("!=","==",">=","<","<=",">")))[m[2]]} {m[3]}'
    if c.startswith('!') and re.fullmatch(r'!\w+\([^()]*\)|!\w+|!\([^()]*\)',c): return c[1:]
    if re.fullmatch(r'\w+\([^()]*\)',c): return '!'+c
    return f'!({c})'
def t_tern(h,L):
    for i,l in enumerate(L):
        for m in re.finditer(r'\(((?:[^()?]|\((?:[^()]|\([^()]*\))*\))+)\) \? ((?:[^():?,;\[\]]|\[[^\[\]]*\]|\((?:[^()]|\([^()]*\))*\))+?) : ((?:[^():?,;\[\]]|\[[^\[\]]*\]|\((?:[^()]|\([^()]*\))*\))+)(?=[;,)\]])',l):
            yield f'tern@{i}',h,L[:i]+[l[:m.start()]+f'({neg(m[1])}) ? {m[3]} : {m[2]}'+l[m.end():]]+L[i+1:]
def t_tern2(h,L):
    for i,l in enumerate(L):
        for m in re.finditer(r'(?<![\w!])(!?\w+\([^()]*\)) \? ([\w.>\-]+|\([^()]*\)) : ([\w.>\-]+|\([^()]*\))(?=[;,)\]])',l):
            yield f'tern@{i}',h,L[:i]+[l[:m.start()]+f'{neg(m[1])} ? {m[3]} : {m[2]}'+l[m.end():]]+L[i+1:]
        m=re.match(r'( +)([\w>.\-]+) = (.+) \? \(?\2 ([+\-|&]) ([^():]+)\)? : \2;$',l)
        if m: yield f'ternif@{i}',h,L[:i]+[f'{m[1]}if ({m[3]}) {{',f'{m[1]}    {m[2]} {m[4]}= {m[5]};',m[1]+'}']+L[i+1:]
        m=re.match(r'( +)([\w>.\-]+) = (.+) \? ([^?:]+) : ([^?:]+);$',l)
        if m:
            yield f'tern2if@{i}',h,L[:i]+[f'{m[1]}if ({m[3]}) {{',f'{m[1]}    {m[2]} = {m[4]};',m[1]+'} else {',f'{m[1]}    {m[2]} = {m[5]};',m[1]+'}']+L[i+1:]
            yield f'ternpre@{i}',h,L[:i]+[f'{m[1]}{m[2]} = {m[5]};',f'{m[1]}if ({m[3]}) {{',f'{m[1]}    {m[2]} = {m[4]};',m[1]+'}']+L[i+1:]
def t_comm(h,L):
    for i,l in enumerate(L):
        if ' + ' not in l or l.strip().startswith('for'): continue
        for m in re.finditer(r' \+ ',l):
            # operands around the plus at the same depth
            d=0;a=m.start()
            while a>0:
                c=l[a-1]
                if c in ')]': d+=1
                elif c in '([':
                    if d==0: break
                    d-=1
                elif d==0 and (l[a-2:a] in(', ','= ','< ','> ','? ',': ','- ','+ ','n ') or l[a-3:a] in('&& ','|| ')): break
                a-=1
            d=0;b=m.end()
            while b<len(l):
                c=l[b]
                if c in '([': d+=1
                elif c in ')]':
                    if d==0: break
                    d-=1
                elif d==0 and (c in ',;?' or l[b:b+3] in(' < ',' > ',' + ',' - ',' : ') or l[b:b+4] in(' && ',' || ',' == ',' != ',' <= ',' >= ')): break
                b+=1
            x,y=l[a:m.start()].strip(),l[m.end():b].strip()
            if not x or not y or x==y: continue
            if l[a-2:a]=='- ' : continue
            pre=l[:a]; pre+=' ' if pre.endswith(('=',',','return')) else ''
            yield f'comm@{i}',h,L[:i]+[pre+y+' + '+x+l[b:]]+L[i+1:]
def t_misc(h,L):
    J='\n'.join(L)
    # endless loop
    for i,l in enumerate(L):
        m=re.match(r'(loop_\w+):$',l)
        if m:
            for j in range(i+1,len(L)):
                if L[j].strip()==f'goto {m[1]};' and ind(L[j])==4 and sum(f'goto {m[1]};' in x for x in L)==1:
                    yield f'forever@{i}',h,L[:i]+['    while (1) {']+['    '+x for x in L[i+1:j]]+['    }']+L[j+1:]
        # call result through a local
        m=re.match(r'( +)(\*?[\w>.\-\[\]]+) = ((?:func_|hh)\w+\(.*\));$',l)
        if m and ('D_' in m[2] or '->' in m[2] or '*' in m[2]):
            f=re.match(r'\w+',m[3])[0]; t=RT.get(f,'int')
            yield f'tmpret@{i}',h,[f'    {t}{"" if t[-1]=="*" else " "}ret_{i};']+L[:i]+[f'{m[1]}ret_{i} = {m[3]};',f'{m[1]}{m[2]} = ret_{i};']+L[i+1:]
        # temporary that can live in an argument
        m=re.match(r'( +)(temp_\w+) = (.*);$',l)
        if m:
            for v in dict.fromkeys(re.findall(r'\barg\d\b',m[3])):
                if uses(v,L[i+1:])==0 and re.search(rf'\bint {v}\b',h) and re.search(rf'^    int {m[2]};$',J,re.M) and sum(bool(re.match(rf' *{m[2]} = ',x)) for x in L)==1:
                    yield f'reuse@{i}',h,drop_decl([re.sub(W(m[2]),v,x) for x in L if not re.match(rf'    int {m[2]};$',x)],m[2])
        # conditional inside an expression gets its own statement
        m=re.search(r'\[(\((\w+) (\S+) (\w+)\) \? (\w+) : (\w+))\]',l)
        if m and m[2].startswith(('temp','arg','var')):
            n=' '*ind(l); yield f'terns@{i}',h,L[:i]+[f'{n}{m[2]} = {m[1]};',l[:m.start(1)]+m[2]+l[m.end(1):]]+L[i+1:]
        # both arms assign the same variable
        if i+6<len(L)+1 and (m:=re.match(r'( *)if \((.*)\) \{$',l)) and i+4<len(L) and L[i+2].strip()=='} else {' and L[i+4].strip()=='}':
            a=re.match(r' +(\w+) = (.*);$',L[i+1]); b=re.match(r' +(\w+) = (.*);$',L[i+3])
            if a and b and a[1]==b[1]:
                yield f'arms@{i}',h,L[:i]+[f'{m[1]}{a[1]} = ({m[2]}) ? {a[2]} : {b[2]};']+L[i+5:]
                q=re.match(rf'( +)(.*) = (.*\) )?{a[1]};$',L[i+5]) if i+5<len(L) else None
                if q and uses(a[1],L[i+6:])==0:
                    yield f'arms2@{i}',h,L[:i]+[f'{q[1]}{q[2]} = ({m[2]}) ? {q[3] or ""}{a[2]} : {q[3] or ""}{b[2]};']+L[i+6:]
                    yield f'sink@{i}',h,L[:i+1]+[f'{q[1]}    {q[2]} = {q[3] or ""}{a[2]};',L[i+2],f'{q[1]}    {q[2]} = {q[3] or ""}{b[2]};',L[i+4]]+L[i+6:]
    for m in re.finditer(r'\b((?:unsigned )?(?:char|short)) (arg\d)\b',h):
        yield f'param@{m[2]}',h[:m.start()]+f'int {m[2]}'+h[m.end():],L
    # final call kept from becoming a jump
    if simple(L[-2]) and re.search(r'\w\(',L[-2]) and re.match(r'void',h):
        q=re.findall(r'\b(arg\d)\b',h)
        if q: yield 'nosibcall',h,[x for x in L[:-2]]+[f'    GM_NO_SIBCALL({q[0]});']+L[-2:]
def t_obj(h,L):
    """engine object setters written out in line"""
    O={}
    A=[]
    for i,l in enumerate(L):
        for r,k in((r'    +(\w+(?:->\w+)?)->(pos|scale)\[(\d)\] = (.*);$','f'),(r'    +\*\(BtPos \*\) \(\(char \*\) (\w+(?:->\w+)?) \+ 0x80\) = (.*);$','v'),(r'    +(\w+(?:->\w+)?)->flags \|= 0x440000;$','g'),(r'    +(\w+(?:->\w+)?)->flags = \(\((?:\1->flags) \| 0x440000\) & 0xFFDFFFFF\)( \| 0x200000)?( \| 0x440000)?;$','s')):
            m=re.match(r,l)
            if m: A.append((i,k,m)); break
    if not A: return
    # runs of statements in one block
    runs=[]; 
    for x in A:
        if runs and ind(L[x[0]])==ind(L[runs[-1][-1][0]]) and all(simple(L[j]) for j in range(runs[-1][-1][0],x[0]+1)): runs[-1].append(x)
        else: runs.append([x])
    for order in(0,1,2):
        B=list(L); done=False
        for run in reversed(runs):
            obs=list(dict.fromkeys(x[2][1] for x in run)); calls=[]; dele=set()
            for ob in obs:
                X=[x for x in run if x[2][1]==ob]; P={x[2][3]:x for x in X if x[1]=='f' and x[2][2]=='pos'}; C={x[2][3]:x for x in X if x[1]=='f' and x[2][2]=='scale'}
                V=[x for x in X if x[1]=='v']; G=[x for x in X if x[1] in 'gs']; c=[]
                if not G: continue
                if V and not P: c.append((V[0][0],f'btObjPosVec({ob}, &{V[0][2][2]});',[V[0]]))
                if set(P)=={'0','1'}: c.append((min(x[0] for x in P.values()),f'btObjPosSet({ob}, {P["0"][2][4]}, {P["1"][2][4]});',list(P.values())))
                if set(P)=={'0','1','2'}: c.append((min(x[0] for x in P.values()),f'btObjPosXyz({ob}, {P["0"][2][4]}, {P["1"][2][4]}, {P["2"][2][4]});',list(P.values())))
                if len(C)==3 and any(x[1]=='s' for x in G): c.append((min(x[0] for x in C.values()),f'btObjScaleSet({ob}, {C["0"][2][4]}, {C["1"][2][4]}, {C["2"][2][4]});',list(C.values())))
                if not c: continue
                if order==1: c=c[::-1]
                for _,t,u in c: calls.append(t); dele|={x[0] for x in u}
                dele|={x[0] for x in G}
            if not calls: continue
            done=True; n=' '*ind(L[run[0][0]]); at=(max(dele) if order!=2 else min(dele))
            B[at]='\n'.join(n+t for t in calls); B=[l for i,l in enumerate(B) if i not in dele or i==at] if len(runs)==1 else [None if i in dele and i!=at else l for i,l in enumerate(B)]
        if done: yield f'obj{order}',h,'\n'.join(l for l in B if l is not None).split('\n')
def t_flagset(h,L):
    for i,l in enumerate(L):
        m=re.match(r'( +)if \((\w+) (!=|==) 0\) \{$',l)
        if not m or i+4>=len(L): continue
        a=re.match(r' +([\w>.\-\[\]]+) \|= (0x\w+|\d+);$',L[i+1]); b=re.match(r' +([\w>.\-\[\]]+) &= ~(0x\w+|\d+);$',L[i+1])
        o=a or b
        if not o or bin(int(o[2],0)).count('1')!=1: continue
        n=int(o[2],0).bit_length()-1
        g=re.match(r'(.*)->flag\[(\d)\]$',o[1]); call=f'{m[1]}btFlagSet({g[1]}->flag, {int(g[2])*8+n}, {m[2]});' if g else f'{m[1]}btFlagSet((char *) &{o[1]}, {n}, {m[2]});'
        if (m[3]=='!=')!=bool(a): continue
        other=f'{o[1]} &= ~{o[2]};' if a else f'{o[1]} |= {o[2]};'
        if L[i+2].strip()=='} else {' and L[i+3].strip()==other and L[i+4].strip()=='}': yield f'fset@{i}',h,L[:i]+[call]+L[i+5:]; continue
        # duplicated tail
        j=next((j for j in range(i+2,len(L)) if L[j]==m[1]+'}'),None)
        if j and j+1<len(L) and L[j+1].strip()==other: 
            T=[x[4:] for x in L[i+2:j]]; q=L[j+2:j+2+len(T)]; T2=T[:-1] if T and T[-1].strip()=='return;' else T
            if L[j+2:j+2+len(T2)]==T2: yield f'fset@{i}',h,L[:i]+[call]+L[j+2:]
def t_adj(h,L):
    for i,l in enumerate(L[:-1]):
        m=re.match(r'( +)((?:var|temp)_\w+) = (.*);$',l)
        if m and len(re.findall(W(m[2]),L[i+1]))==1 and simple(L[i+1]) and uses(m[2],L[i+2:])==0 and not re.match(rf' +{m[2]} =',L[i+1]):
            v=m[3] if re.fullmatch(r'[\w>.\-]+(\(.*\))?',m[3]) or re.search(rf'= {m[2]};|return {m[2]};|[(,] ?{m[2]}[,)]',L[i+1]) else f'({m[3]})'
            yield f'adj@{i}',h,L[:i]+[re.sub(W(m[2]),lambda _:v,L[i+1])]+L[i+2:]
def t_ulist(h,L):
    # inline list append
    for i in range(len(L)-4):
        m=re.match(r'( *)(\w+) = ([\w>.\-]+)->x0;$',L[i]); 
        if not m: continue
        t,P=m[2],m[3]
        if L[i+1].strip()!=f'if ({t} < 0x10) {{': continue
        q=re.match(rf' *{re.escape(P)}->x4\[{t}\] = (.*);$',L[i+2])
        if q and L[i+3].strip()==f'{P}->x0 = {t} + 1;' and L[i+4].strip()=='}':
            yield f'ulist@{i}',h,L[:i]+[f'{m[1]}btUlistAdd({P}, {q[1]});']+L[i+5:]
def t_align(h,L):
    if 'align' not in h: yield 'align','__asm__(".align 3");\n\n'+h,L
def t_copyloop(h,L):
    # v += 1; ... f(w) ... w = v;  -> f(v) ... v += 1;
    for i,j,c in do_loops(L):
        body=L[i+1:j]; n=ind(L[i])+4
        for k,x in enumerate(body):
            m=re.match(r' +(\w+) \+= (\d+);$',x)
            if not m or ind(x)!=n: continue
            v=m[1]
            for z in range(k+1,len(body)):
                q=re.match(rf' +(\w+) = {v};$',body[z])
                if not q or ind(body[z])!=n: continue
                w=q[1]; B=[re.sub(W(w),v,y) for y in body[:k]+body[k+1:z]+body[z+1:]]
                pre=[]; hit=False
                for y in L[:i]:
                    if re.match(rf' +{w} = .*;$',y): hit=True; continue
                    pre.append(y)
                if hit: yield f'copy@{i}',h,drop_decl(pre+[L[i]]+B+[x]+L[j:],w)
def t_and(h,L):
    for i in range(len(L)-3):
        m=re.match(r'( *)if \((.*)\) \{$',L[i+1]); q=re.match(r'( *)(\w+) = 0;$',L[i])
        if m and q and L[i+3].strip()=='}':
            r=re.match(rf' *{q[2]} = (.*);$',L[i+2])
            if r:
                e=r[1]; e=re.sub(r'^\((.*)\) != 0$',r'(\1)',e)
                yield f'and@{i}',h,L[:i]+[f'{q[1]}{q[2]} = ({m[2]}) && {e};']+L[i+4:]
def simple(l): return re.match(r' +(?!return|break|goto|continue|case|\w+:)[^{}]*;$',l) and not re.match(r' +[\w ]+?[ *]+\w+(\[\w+\])?;$',l)
def t_swap(h,L):
    for i in range(len(L)-1):
        a,b=L[i],L[i+1]
        if simple(a) and simple(b) and ind(a)==ind(b):
            la=re.match(r' *(.+?) [-+|&]?= (.*);',a); lb=re.match(r' *(.+?) [-+|&]?= (.*);',b)
            CL=r'\b(?!btFlagGet|btFlagMask|btBit|sizeof)(?:func_|hh|bt|sqrtf|cosf|atan2f)\w*\('; ca=re.search(CL,a); cb=re.search(CL,b)
            if ca and cb or not la and not lb: continue
            def dep(x,y,ly):
                return x and re.search(W(x[1]) if re.fullmatch(r'\w+',x[1]) else re.escape(x[1]),y)
            if (dep(la,b,lb) or dep(lb,a,la)) and (ca or cb or dep(la,b,lb) and re.fullmatch(r'\w+',la[1])): continue
            if (ca or cb) and any(x and ('->' in x[0] or '[' in x[0] or '*' in x[0]or 'D_' in x[0]) for x in (la,lb)): continue
            yield f'swap@{i}',h,L[:i]+[b,a]+L[i+2:]
def t_inline(h,L):
    # single-use temp folded into the next statement
    for i in range(len(L)-1):
        m=re.match(r' +((?:temp|var)_\w+) = (.*);$',L[i])
        if not m or uses(m[1],L)!=3: continue
        x=L[i+1]
        if len(re.findall(W(m[1]),x))!=1 or 'while' in x or 'for (' in x: continue
        e=m[2]; e=e if re.fullmatch(r'[\w>.\-\[\]]+|\w+\([^()]*\)|-?\d.*',e) else f'({e})'
        yield f'inl@{i}',h,drop_decl(L[:i]+[re.sub(W(m[1]),lambda _:e,x)]+L[i+2:],m[1])
def t_ifelse(h,L):
    for i,l in enumerate(L):
        m=re.match(r'( *)if \((.*)\) \{$',l)
        if not m: continue
        j=block_end(L,i)
        if j is None or L[j].strip()!='}' : 
            # } else {
            if j is not None and L[j].strip()=='} else {':
                k=block_end(['{']+L[j+1:],0)
                if k: 
                    k=j+k
                    if L[k].strip()=='}': yield f'swapif@{i}',h,L[:i]+[f'{m[1]}if ({neg(m[2])}) {{']+L[j+1:k]+[m[1]+'} else {']+L[i+1:j]+[m[1]+'}']+L[k+1:]
            continue
        # if (c) { A; return; } B...}  -> if/else and inverse, only at the function's top level
        if L[j-1].strip()=='return;' and len(m[1])==4:
            yield f'ret@{i}',h,L[:i+1]+L[i+1:j-1]+[m[1]+'} else {']+['    '+x for x in L[j+1:-1]]+[m[1]+'}']+L[-1:]
            yield f'retinv@{i}',h,L[:i]+[f'{m[1]}if ({neg(m[2])}) {{']+['    '+x for x in L[j+1:-1]]+[m[1]+'} else {']+L[i+1:j-1]+[m[1]+'}']+L[-1:]
        r=re.match(r' +return (.*);$',L[j-1]); r2=re.match(r' +return (.*);$',L[-2]) if len(L)>1 else None
        if r and r2 and len(m[1])==4 and j+2==len(L)-1 and i+1==j-1:
            yield f'retsw@{i}',h,L[:i]+[f'{m[1]}if ({neg(m[2])}) {{',L[-2] and '    '+L[-2],m[1]+'}',L[j-1][4:],L[-1]]
            yield f'rettern@{i}',h,L[:i]+[f'{m[1]}return ({m[2]}) ? {r[1]} : {r2[1]};',L[-1]]
        if len(m[1])==4 and i+1<=j-1 and j==len(L)-2 and h.startswith('void'):
            yield f'early@{i}',h,L[:i]+[f'{m[1]}if ({neg(m[2])}) {{',m[1]+'    return;',m[1]+'}']+[x[4:] for x in L[i+1:j]]+L[-1:]
def t_ret(h,L):
    m=re.match(r'(void|int) (func_\w+\()',h)
    if m and m[1]=='int' and re.match(r' +return (\w+\(.*\));$',L[-2]):
        q=re.match(r'( +)return (.*);$',L[-2]); yield 'noret',h,L[:-2]+[q[1]+q[2]+';']+L[-1:]
def t_impl(h,L):
    m=re.match(r'(void) (func_\w+\()',h)
    if m and simple(L[-2]) : yield 'implint',h.replace('void func','int func',1),L
    if m and simple(L[-2]): yield 'nosib',h,L[:-1]+['    GM_NO_SIBCALL();']+L[-1:] if 0 else L
def t_break(h,L):
    ks=[i for i,l in enumerate(L) if re.match(r' {8}return;$',l)]
    if ks and any(re.match(r'    switch',l) for l in L) and L[-2]=='    }':
        yield 'break',h,[('        break;' if i in ks else l) for i,l in enumerate(L)]
    for i,l in enumerate(L):
        if re.match(r' {4,}return;$',l) and i==len(L)-2: yield 'dropret',h,L[:i]+L[i+1:]
def t_bit(h,L):
    for i,l in enumerate(L):
        for m in re.finditer(r'(?<![\w>.])([\w>.\-]+) & (0x[0-9A-F]+|\d+)(?=\))',l):
            yield f'bit@{i}',h,L[:i]+[l[:m.start()]+f'btBit({m[1]}, {m[2]})'+l[m.end():]]+L[i+1:]
def t_void(h,L):
    # callee with an unused result returning nothing
    seen=set()
    for i,l in enumerate(L):
        m=re.match(r' +(func_\w+|hh\w+)\(.*\);$',l)
        if m and m[1] not in seen and '/*V*/' not in h:
            seen.add(m[1])
            if RT.get(m[1])=='int': yield f'void:{m[1]}@{i}',h,L
def t_cond(h,L):
    # early-return merge: if (a) { if (b) {X} }  -> &&
    for i,l in enumerate(L[:-1]):
        m=re.match(r'( *)if \((.*)\) \{$',l); q=re.match(r' *if \((.*)\) \{$',L[i+1])
        if m and q:
            j=block_end(L,i); k=block_end(L,i+1)
            if j and k==j-1 and L[k].strip()=='}' and L[j].strip()=='}':
                yield f'merge@{i}',h,L[:i]+[f'{m[1]}if (({m[2]}) && ({q[1]})) {{']+[x[4:] for x in L[i+2:k]]+[m[1]+'}']+L[j+1:]
def t_castret(h,L):
    for i,l in enumerate(L):
        for m in re.finditer(r'\((\w[\w ]*?)(?: \*)?\) ?(?=[\w(&*])',l):
            if m[1] in('int','unsigned int') : yield f'uncast@{i}',h,L[:i]+[l[:m.start()]+l[m.end():]]+L[i+1:]
RT={m[2]:m[1].strip() for m in re.finditer(r'^extern ([\w ]+?\**) ?(\w+)\(',open(S+'au/btall.h').read(),re.M)}
ALL=[t_goto,t_while,t_guardfor,t_for,t_walk,t_and,t_tern,t_swap,t_inline,t_ifelse,t_ret,t_cond,t_impl,t_break,t_bit,t_tern2,t_comm,t_copyloop,t_ulist,t_misc,t_obj,t_flagset,t_adj]
def score(r): return 0 if r[0][:5]=='MATCH' else (r[3] if len(r)>3 else r[1]) if r[0] in('DIFF','SHAPE') else 9999
def search(job):
    a,o,T=job; t0=time.time(); 
    try: base=comp(a,o)
    except Exception as e: return a,('ERR',str(e)),o,''
    best=(score(base),o,base,''); seen={o}; fr=[best]
    if best[0]==0: return a,base,o,''
    if base[0] in('DIFF','SHAPE') and base[1]<=3 and 'align' not in o:
        s='__asm__(".align 3");\n\n'+o; r=comp(a,s,'v')
        if score(r)==0: return a,r,s,'align'
    while time.time()-t0<T:
        new=[]
        for sc,src,_,tr in fr:
            h,L=split(src)
            for f in ALL:
                try: V=list(f(h,L))
                except Exception: continue
                for n,h2,L2 in V:
                    s=join(h2,L2)
                    if s in seen: continue
                    seen.add(s); 
                    if time.time()-t0>T: break
                    r=comp(a,s,'v'); c=score(r)
                    if c==0: return a,r,s,tr+' '+n
                    pref=0 if f in(t_for,t_while,t_goto,t_guardfor,t_walk) else 1
                    new.append((c,s,r,tr+' '+n,pref))
        if not new: break
        new.sort(key=lambda z:(z[0]+(0 if z[4]==0 else 2),len(z[1])))
        nf=[z[:4] for z in new if z[0]<=best[0]+(16 if z[4]==0 else 3)][:5]
        b=min(new,key=lambda z:z[0])
        if b[0]<best[0]: best=b[:4]
        fr=nf
        if not fr: break
    return a,best[2],best[1],best[3]
if __name__=='__main__':
    M=12;T=8;sel=[]
    it=iter(ARGS)
    for x in it:
        if x=='-m': M=int(next(it))
        elif x=='-t': T=float(next(it))
        else: sel.append(int(x,16))
    res=pickle.load(open(S+'au/res.pkl','rb'))
    P=[(a,open(f'{auto.OUT}/{a:x}.c').read(),T) for a,(r,o) in res.items() if (a in sel if sel else r[0] in('DIFF','SHAPE') and score(r)<=M)]
    P.sort(key=lambda z:len(z[1])); n0=n=imp=0; import collections; C=collections.Counter()
    with Pool(12) as p:
        for a,r,o,tr in p.imap_unordered(search,P,1):
            if r[0][:5]=='MATCH': n+=1; C.update(x.split('@')[0] for x in tr.split())
            elif score(r)<score(res[a][0]): imp+=1
            if score(r)<=score(res[a][0]) and tr or r[0][:5]=='MATCH': res[a]=(r,o); open(f'{auto.OUT}/{a:x}.c','w').write(o)
            if sel: print(f'{a:x}',r,tr)
    pickle.dump(res,open(S+'au/res.pkl','wb'))
    print('tried',len(P),'matched',n,'improved',imp,'total',sum(r[0][:5]=='MATCH' for r,_ in res.values()),C)
