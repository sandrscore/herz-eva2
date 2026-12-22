# svb.py UNIT FUNC PASS MARK : scheduler log lines of the block whose insns contain MARK
import re,sys
S='/tmp/claude-1000/s/614999242243/scratchpad/sv/'
u,f,p,mark=sys.argv[1:5]
t=open(f'{S}{u}.c.{p}',errors='replace').read()
i=t.index(';; Function '+f); j=t.find(';; Function ',i+20); t=t[i:j if j>0 else None]
k=[m.start() for m in re.finditer(r'^;;\s+=+\n;;\s+-- basic block',t,re.M)]
if not k: print(t[:3000]); sys.exit()
rtl={}
for m in re.finditer(r'^\((?:insn|call_insn|jump_insn)[^\n ]* (\d+) .*?(?=^\(|^;;|\Z)',t,re.M|re.S): rtl[m[1]]=re.sub(r'\s+',' ',m[0])[:170]
k.append(len(t))
for a,b in zip(k,k[1:]):
    B=t[a:b]; ids=re.findall(r'scheduling insn <<<(\d+)>>>',B)
    if (mark in ids if mark.isdigit() else any(mark in rtl.get(n,"") for n in ids)):
        print(B[:int(sys.argv[5]) if len(sys.argv)>5 else 9000]); print('\n'.join(rtl.get(n,n) for n in ids)); print('-----')
