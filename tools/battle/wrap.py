"""wrap.py UNIT FUNC OUT [DEPTH]: groups file wrapping each statement range in do{}while(0) (hints about lost loop notes)"""
import sys,re
S='/tmp/claude-1000/s/614999242243/scratchpad/gg/'
u,f,out=sys.argv[1:4]
t=open(f'/home/deck/eva2-decomp/src/prog/free/{u}.c',encoding='utf-8').read()
m=None
for m_ in re.finditer(r'^[^\n;]*\b'+re.escape(f)+r'\([^;{]*\)\n\{\n',t,re.M): m=m_
i=m.start(); bs=m.end(); 
# end of function
e=t.index("\n}\n",bs)+1; body=t[bs:e]; full=t[i:e+2]; head=t[i:bs]
def split(x):
    r=[];d=0;st=0;k=0;n=len(x)
    while k<n:
        c=x[k]
        if c in '"\'':
            q=c;k+=1
            while x[k]!=q: k+=2 if x[k]=='\\' else 1
        elif x.startswith('/*',k): k=x.index('*/',k)+1
        elif c in '({[': d+=1
        elif c in ')}]':
            d-=1
            if d==0 and c=='}':
                rest=x[k+1:].lstrip()
                if not(rest.startswith('else') or rest.startswith('while (') and x[st:].lstrip().startswith('do') or rest.startswith(';') or rest.startswith(',')):
                    r.append(x[st:k+1]); st=k+1
        elif c==';' and d==0:
            rest=x[k+1:].lstrip()
            if not rest.startswith('else'): r.append(x[st:k+1]); st=k+1
        k+=1
    if x[st:].strip(): r.append(x[st:])
    return r
decl=re.compile(r'^\s*(?:static |const |unsigned |struct |union |volatile |long |short |register )*[A-Za-z_]\w*[\s\*]+(?:const )?\**\s*\(?\**[A-Za-z_]\w*\)?(\[[^\]]*\])*\s*(=|;|,|\()')
def isdecl(s):
    s=s.strip()
    if re.match(r'(return|goto|if|for|while|do|switch|else|break|continue)\b',s): return False
    if '{' in s and not '=' in s.split('{')[0] and not s.startswith(('struct','static','union')): return False
    return bool(decl.match(s)) 
v=[]
def ranges(stm,wrapf):
    nd=0
    while nd<len(stm) and isdecl(stm[nd]): nd+=1
    for a in range(nd,len(stm)):
        for b in range(a+1,len(stm)+1):
            v.append(wrapf(stm[:a],stm[a:b],stm[b:]))
            seg=''.join(stm[a:b])
            if b==len(stm) and re.search(r'\breturn;',seg): v.append(wrapf(stm[:a],[re.sub(r'\breturn;','break;',seg)],stm[b:]))
J=''.join
st=split(body)
ranges(st,lambda p,q,r:head+J(p)+"\n    do {"+J(q)+"\n    } while (0);"+J(r))
if len(sys.argv)>4:
    # inside each compound statement, first level
    for n,s in enumerate(st):
        for mm in re.finditer(r'\{\n',s):
            k=mm.end();d=1;z=k
            while d: 
                d+= (s[z]=='{')-(s[z]=='}'); z+=1
            inn=s[k:z-1]
            sub=split(inn)
            if 1<len(sub)<14: ranges(sub,lambda p,q,r,s=s,k=k,z=z,n=n:head+J(st[:n])+s[:k]+J(p)+"\n    do {"+J(q)+"\n    } while (0);"+J(r)+s[z-1:]+J(st[n+1:]))
v=[x if x.endswith("}\n") else x.rstrip()+"\n}\n" for x in v]
open(S+out,'w').write(repr([(full,v[:900])])); print(u,f,len(st),len(v))
