import re,collections,pickle,sys
sys.path.insert(0,'/tmp/claude-1000/s/614999242243/scratchpad'); import post
S=post.S; post.load(); r=pickle.load(open(S+'au/res.pkl','rb'))
c=collections.defaultdict(set)
for a,(x,o) in r.items():
    if x[0]!='CERR': continue
    V=post.types(o)
    for m in re.finditer(r'(?<![\w>.])(\w+(?:(?:->|\.)x[0-9A-F]+)*)(->|\.)unk([0-9A-F]+)',o):
        t=post.path_t(m[1],V); 
        w=o[m.start():m.end()+60].split('\n')[0]
        u=(t or '?').rstrip('*'); F=post.ST.get(u)
        cur='-' if F is None else F.get('x'+m[3],['none'])[0]
        c[(t or '?'+('' if '->' in m[1] else ''),m[3] if F else '',cur)].add((f'{a:x}',w[:70]))
for k,v in sorted(c.items(),key=lambda z:-len({q[0] for q in z[1]}))[:int(sys.argv[1])]:
    fs={q[0]:q[1] for q in v}
    print(len(fs),*k,'|',*[f'{a}: {w} ' for a,w in list(fs.items())[:3]])
