# tidy.py ADDR... : reindent the stored match and drop unused struct lines/inlines -> $S/tidy.c (run mv.py on it)
import os; os.path.exists("/tmp/claude-1000/s/614999242243/scratchpad/tidy.c") and os.remove("/tmp/claude-1000/s/614999242243/scratchpad/tidy.c")
import sys,re
S='/tmp/claude-1000/s/614999242243/scratchpad/'
o=''
for a in sys.argv[1:]:
    t=open(S+f'hand/{a}.c').read(); f=f'func_battle_01{a[1:].upper()}'
    L=[x.strip() for x in t.split('\n') if x.strip()]
    out=[];d=0
    for x in L:
        if x.startswith('}'): d-=1
        k=d-1 if x.startswith(('case ','default:')) else d
        if re.fullmatch(r'\w+:',x) and x!='default:': k=0
        out.append('    '*max(k,0)+x); d+=x.count('{')-x.count('}')+(1 if x.startswith('}') else 0)
    t='\n'.join(out)+'\n'
    # split top-level chunks
    ch=re.findall(r'(?:^(?:static|struct|enum|typedef|union)[^\n]*;\n|^[^\n]*\n\{\n.*?^\}\n|^(?:typedef )?struct[^\n]*\{\n.*?^\}[^\n]*;\n)',t,re.S|re.M)
    assert ''.join(ch)==t,(a,len(''.join(ch)),len(t))
    keep=[ch[-1]] if f in ch[-1] else sys.exit(a+' last chunk')
    for c in ch[-2::-1]:
        m=re.search(r'(\w+)\(',c.split('\n')[0]) if '\n{\n' in c and not c.startswith(('struct','enum')) else None
        nm=[m[1]] if m else re.findall(r'(?:struct|enum|union) (\w+) \{',c)+re.findall(r'\} (\w+);$',c.strip())+re.findall(r'\b(E\d[a-z])\b',c)
        body=''.join(keep)
        if any(re.search(rf'\b{n}\b',body) for n in nm): keep.insert(0,c)
    o+=f'// {a}\n'+''.join(keep)
open(S+'tidy.c','w').write(o)
