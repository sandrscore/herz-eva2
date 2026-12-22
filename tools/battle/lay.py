import sys,re,bisect
sys.path.insert(0,'tools'); import pasm
from prog_split import BASE,MARKER,Layout
lay=Layout('battle'); raw=lay.raw
blocks=[];at=lay.rodata-BASE
while (at:=raw.find(MARKER,at))>=0: blocks.append(BASE+at); at+=1
F=pasm.functions('battle'); A=sorted(F)
use={}; refs={}
for a in A:
    t=F[a][1]
    for m in re.findall(r'%lo\((?:D|jtbl)_battle_([0-9A-F]{8})',t):
        r=int(m,16)
        if lay.rodata<=r<lay.bss: use.setdefault(a,set()).add(bisect.bisect(blocks,r)-1)
        elif r<lay.rodata: refs.setdefault(a,{}).setdefault('d',set()).add(r)
        else: refs.setdefault(a,{}).setdefault('b',set()).add(r)
bad=[(hex(a),s) for a,s in use.items() if len(s)>1]; print('multi',bad)
seq=[(a,max(use[a])) for a in A if a in use]
# monotonic?
p=0
for a,b in seq:
    if b<p: print('order',hex(a),b,p)
    p=max(p,b)
first={};last={}
for a,b in seq: first.setdefault(b,a); last[b]=a
names={}
hand={0:'btmain',1:'bt2d',4:'btmission',9:'btdetail',10:'bt10',11:'btresult',12:'bt12',39:'btstudy',40:'btsnap',41:'btstatus',44:'btcounter',48:'btevfnc',49:'btdemoname',50:'btdemo',52:'btdemosk',54:'btinfo',55:'btkaworu',56:'btangelev',58:'btoperat',65:'btmove',66:'btunitst',73:'btisrafe',74:'btlaugh',79:'btknock',85:'btjapan',88:'btcmap',90:'btweapon',91:'btweapon2',93:'btdebug',95:'btwindow',97:'btwork',100:'btposlist',102:'bt102',106:'btcockpt',116:'btvunit',118:'btcross',119:'btdome',120:'btexplo',123:'btdamage',124:'btguide',125:'btbgtex',131:'btdummy',132:'btyesno',135:'btring',136:'btimtext',137:'btse',145:'btselect',146:'btchrsel'}
for i,b in enumerate(blocks):
    e=blocks[i+1] if i+1<len(blocks) else BASE+len(raw)
    m=re.search(rb'\0(bt\w+)\.c\0',raw[b-BASE:e-BASE])
    names[i]=m[1].decode() if m else hand.get(i,'bt%d'%i)
dup=[n for n in names.values() if list(names.values()).count(n)>1]; print('dupnames',set(dup))
start={0:A[0]}
used=sorted(first)
prev=0; 
def info(a): 
    r=refs.get(a,{}); return ' '.join(k+'%x'%min(v) for k,v in r.items())
gaps=[]
lastf=A[0]-1 if 0 not in last else last[0]
i=0
cur=0; curlast=last.get(0,A[0])
for u in used:
    if u==0: continue
    if u==cur: continue
    g=[a for a in A if curlast<a<first[u]]
    k=u-cur   # units to start: cur+1..u
    gaps.append((cur,u,g))
    cands=g+[first[u]]
    # hdr-only units: k-1 of them. spread by default: use data/bss breaks later
    if len(cands)<k: print('NOT ENOUGH',cur,u,len(g))
    cur=u; curlast=last[u]
    if '-v' in sys.argv:
        print(f'== {names[gaps[-1][0]]}#{gaps[-1][0]} .. {names[u]}#{u} hdr-only {k-1}  funcs {len(g)}')
        for a in g: print('   %x %s'%(a&0xfffff,info(a)))
print('after last', [hex(a) for a in A if a>curlast])
import pickle; pickle.dump((blocks,names,first,last,gaps,A,refs),open('/tmp/claude-1000/s/614999242243/scratchpad/lay.pkl','wb'))
