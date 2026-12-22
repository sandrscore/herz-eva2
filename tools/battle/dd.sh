cd /home/deck/eva2-decomp; S=/tmp/claude-1000/s/614999242243/scratchpad
for a in "$@"; do f=$S/hand_$a.t; [ -f $f ] || f=$S/au/c/$a.c; echo $a $f; done | xargs -P 10 -L1 sh -c '.venv/bin/python '$S'/dv.py -f $0 $1 > '$S'/dd_$0.o 2>/dev/null'
.venv/bin/python - "$@" <<'P'
import sys,re,difflib
S='/tmp/claude-1000/s/614999242243/scratchpad/'
def n(x,pc):
    x=re.sub(r'\s+',' ',x.strip()); m=re.search(r'^(b\w*|j) .*?0x(1f\w{5})$',x)
    if m: x=x.replace('0x'+m[2],'%+d'%((int(m[2],16)-pc)//4))
    x=re.sub(r'\bzero\b','0',x)
    x=re.sub(r'^(lui \w+),0x1f[567]$',r'\1,~',x); x=re.sub(r'^(lui \w+),\S+ fuzzy %hi.*',r'\1,~',x)
    x=re.sub(r'^((?:addiu|lw|lwc1) \S+?,(?:\w+,)?)-?\d+(\(\w+\))? fuzzy.*',r'\1~\2',x)
    x=re.sub(r'^((?:addiu|lw|lwc1) \S+?,(?:\w+,)?)-?\d{4,}(\(\w+\))?$',r'\1~\2',x)
    return x
for a in sys.argv[1:]:
    A=[];B=[];hd=''
    for l in open(f'{S}dd_{a}.o'):
        m=re.match(r'(?:!!|  )\s*(0?1f\w{5})\s+(.*?)\s+\|\s+(.*)$',l)
        if l.startswith('=='): hd=l.strip()[:90]
        if not m: continue
        pc=int(m[1],16)
        if 'past end' not in m[2]: A.append(n(m[2],pc))
        if 'missing' not in m[3]: B.append(n(m[3],pc))
    print(hd,len(A),len(B))
    for g in difflib.SequenceMatcher(None,A,B,False).get_grouped_opcodes(1):
        out=[]
        for t,i,j,k,l in g:
            if t=='equal': out+=['  '+x for x in A[i:j]]
            else: out+=['- '+x for x in A[i:j]]+['+ '+x for x in B[k:l]]
        print(' ; '.join(out))
P
