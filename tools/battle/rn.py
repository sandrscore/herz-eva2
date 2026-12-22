# rn.py FILE: FILE holds a dict addr -> [(regex, repl)] or 'unused' to drop inlines/structs never used; edits the stored matches
import sys,re,pickle
S='/tmp/claude-1000/s/614999242243/scratchpad/'
E=eval(open(sys.argv[1]).read())
R=pickle.load(open(S+'au/res.pkl','rb'))
def unused(t):
    while 1:
        n=t
        for m in re.finditer(r'^static inline [^\n]*?\b(\w+)\([^\n]*\)(?: \{[^\n]*\}\n|\n\{\n.*?^\}\n)',t,re.S|re.M):
            if len(re.findall(r'\b'+m[1]+r'\b',t))==1: n=t.replace(m[0],''); break
        else:
            for m in re.finditer(r'^struct (\w+) \{.*\};\n',t,re.M):
                if len(re.findall(r'\bstruct '+m[1]+r'\b',t))==1: n=t.replace(m[0],''); break
        if n==t: return t
        t=n
for a,ed in E.items():
    k=int(a,16); t=o=R[k][1]
    if ed=='unused': ed=[]
    for x,y in ed:
        t,c=re.subn(x,y,t,flags=re.M)
        if not c: print(a,'no match for',x)
    t=unused(t); print(a,len(o),len(t))
    R[k]=(R[k][0],t)
    for p in ('hand/','au/c/'): open(S+p+a+'.c','w').write(t)
pickle.dump(R,open(S+'au/res.pkl','wb'))
