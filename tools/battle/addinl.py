# addinl.py DST SRC NAME: copy the static inline NAME from SRC's block to the top of DST's block; or  -r ADDR OLD NEW
import pickle,re,sys
S='/tmp/claude-1000/s/614999242243/scratchpad/'
res=pickle.load(open(S+'au/res.pkl','rb'))
def save(a,t):
    res[int(a,16)]=(res[int(a,16)][0],t)
    for p in (f'hand/{a}.c',f'au/c/{a}.c'): open(S+p,'w').write(t)
if sys.argv[1]=='-r':
    a,o,n=sys.argv[2:5]; t=res[int(a,16)][1]; assert o in t; save(a,t.replace(o,n))
else:
    d,s,n=sys.argv[1:4]
    m=re.search(r'^static inline [^\n]*\b'+n+r'\([^\n]*\n\{\n.*?^\}\n',res[int(s,16)][1],re.S|re.M)
    t=res[int(d,16)][1]
    if m[0] not in t: save(d,m[0]+t)
pickle.dump(res,open(S+'au/res.pkl','wb'))
