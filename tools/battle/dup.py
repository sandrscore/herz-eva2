"""Find BATTLE functions whose normalized instructions equal a function in another program."""
import re,glob,collections,subprocess
def load(paths):
    F={}
    cur=None
    for p in paths:
        for l in open(p,encoding='utf-8',errors='replace'):
            m=re.match(r'\s*(?:glabel|nonmatching) (\w+)',l)
            if l.startswith('glabel '):
                cur=l.split()[1]; F[cur]=[]; continue
            if re.match(r'(dlabel|\.section)',l): cur=None
            m=re.search(r'/\* \w+ (\w{8}) (\w{8}) \*/\s+(.*)',l)
            if m and cur: F[cur].append((int(m[1],16),m[2],m[3].strip()))
    return F
def norm(ins):
    out=[]
    base=ins[0][0]
    for a,w,t in ins:
        t=re.sub(r'\s+',' ',t)
        t=re.sub(r'%(hi|lo)\([^)]*\)',r'%\1(S)',t)
        t=re.sub(r'(?:\.L\w*?_?|L)([0-9A-F]{8})\b',lambda m:'L%x'%(int(m[1],16)-base),t)
        t=re.sub(r'^(jal|j) \w+',r'\1 F',t)
        out.append(t)
    while out and out[-1]=='nop': out.pop()
    return tuple(out)
B=load(['asm/prog/battle/scan.s'])
O={}
for n in ('free','title','mini','ending'):
    for k,v in load(glob.glob(f'build/prog/scan/{n}/**/*.s',recursive=True)).items(): O[k]=(n,v)
print(len(B),len(O))
M=load(['build/scan_asm/scan_text.s'])
print('main',len(M))
for k,v in M.items(): O[k]=('main',v)
H=collections.defaultdict(list)
for k,(n,v) in O.items():
    if v: H[norm(v)].append((n,k))
tot=0;hit=[];by=0
for k,v in B.items():
    if not v: continue
    x=norm(v)
    if x in H: hit.append((k,len(v),H[x][0],len(H[x]))); by+=4*len(v)
print(len(hit),by)
import pickle; pickle.dump(hit,open('/tmp/claude-1000/s/614999242243/scratchpad/dup.pkl','wb'))
big=[h for h in hit if h[1]>8]; print('big',len(big),sum(4*h[1] for h in big))
for h in big[:150]: print(*h)
