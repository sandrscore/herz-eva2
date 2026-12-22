# stub.py UNIT FUNC : write gg/stub_FUNC with variants defining callees earlier
import sys,re,itertools
unit,func=sys.argv[1:3]
R="/home/deck/eva2-decomp/src/prog/free/"; S='/tmp/claude-1000/s/614999242243/scratchpad/gg/'
t=open(R+unit+".c",encoding='utf-8').read()
m=re.search(r'^#ifdef NON_MATCHING.*?\n((?:(?!^#else).*\n)*?)#else\nINCLUDE_ASM\([^\n]*\b'+func+r'\);',t,re.M)
# take last guard start before this INCLUDE_ASM
e=t.index(", "+func+");"); s=t.rindex("#ifdef NON_MATCHING",0,e); s=t.index("\n",s)+1; b=t[s:t.index("#else",s)]
protos=open(R+"protos.h",encoding='utf-8').read()
calls=[c for c in dict.fromkeys(re.findall(r'\b([A-Za-z_]\w+)\s*\(',b)) if c!=func]
st={}
for c in calls:
    p=re.search(r'^extern ([^;\n]*?\b'+c+r'\(([^;\n]*)\));',protos,re.M)
    if not p or '...' in p.group(2): continue
    ret=p.group(1)[:p.group(1).index(c)].strip()
    body="{\n    D_stub[1]++;\n%s}\n"%("" if ret=="void" else "    return *(%s *)D_stub;\n"%ret)
    st[c]=p.group(1)+"\n"+body
names=list(st); v=[];lab=[]
for r in (1,2):
    for k in itertools.combinations(names,r):
        if len(v)<120: v.append("extern int D_stub[];\n"+"".join(st[x] for x in k)+b); lab.append(k)
if len(names)>2: v.append("extern int D_stub[];\n"+"".join(st.values())+b); lab.append(("ALL",))
open(S+"stub_"+func,'w').write(repr([(b,v)])); open(S+"stub_"+func+".lab",'w').write(repr(lab)); print(func,len(v))
