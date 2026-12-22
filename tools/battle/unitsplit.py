"""unitsplit.py UNIT PARTFILE: cut a C unit into parts; each part's preamble keeps only what it uses."""
import re,sys
unit=sys.argv[1]; parts=eval(open(sys.argv[2]).read())   # [(name, first text of the part or None, comment)]
p=f'src/prog/free/{unit}.c'; t=open(p,encoding='utf-8').read()
def chunks(pre):
    out,cur,depth=[],[],0
    for l in pre.split('\n'):
        cur.append(l); depth+=l.count('{')-l.count('}')
        s=re.sub(r'/\*.*?\*/','',l).rstrip()
        if depth==0 and (s.endswith((';','}')) or l.startswith('#') or not l.strip()): out.append('\n'.join(cur)); cur=[]
    if cur: out.append('\n'.join(cur))
    return out
def used(ns,txt): return any(re.search(r'\b%s\b'%re.escape(n),txt) for n in ns)
def names(c):
    c2=re.sub(r'/\*.*?\*/','',c,flags=re.S)
    if c2.lstrip().startswith('#include'): return None
    m=re.match(r'\s*#define (\w+)',c2)
    if m: return [m[1]]
    n=re.findall(r'\bD_\w+|\bfunc_\w+',c2)
    n+=re.findall(r'^\s*(?:typedef )?struct (\w+) \{',c2,flags=re.M)+re.findall(r'^\} (\w+);',c2,flags=re.M)
    if c2.lstrip().startswith('static inline'): n=re.findall(r'(\w+)\(',c2)[:1]
    return n
def trim(txt,chs):
    out=[]
    for c in reversed(chs):
        n=names(c)
        if not c.strip() or n is None: out.append(c); continue
        if used(n,txt):
            m=re.match(r'extern ((?:const )?(?:struct )?\w+) ',c)
            if m and '{' not in c and '(' not in c:
                rest=c[m.end():]; semi=rest.rfind(';'); ps=re.split(r',\s*',rest[:semi])
                k=[q for q in ps if used(re.findall(r'\bD_\w+',q),txt)]
                if len(k)<len(ps): c='extern '+m[1]+' '+', '.join(k)+rest[semi:]
            out.append(c); txt+=c
    return re.sub(r'\n{3,}','\n\n','\n'.join(reversed(out))).strip('\n')
cuts=[0 if s is None else t.index(s) for _,s,_ in parts]+[len(t)]
assert cuts==sorted(cuts)
first=re.search(r'^(?:INCLUDE_|#ifdef NON_MATCHING|[a-z].*\)\n\{)',t,flags=re.M).start()
pre=chunks(t[:first])
prev=[]   # file-scope declarations and inlines of earlier parts may be used later
for k,(n,s,com) in enumerate(parts):
    body=t[cuts[k] if k else first:cuts[k+1]].strip('\n')+'\n'
    body=body.replace(f'nonmatchings/{unit}"',f'nonmatchings/{n}"')
    head=trim(body,pre)
    open(f'src/prog/free/{n}.c','w',encoding='utf-8').write(head+'\n\n'+(f'/* {com} */\n\n' if com else '')+body)
