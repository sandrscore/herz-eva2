# sto.py VARFILE IDX ADDR : reindent one variant (drop unused inlines) and store it in hand/
import sys,re
S='/tmp/claude-1000/s/614999242243/scratchpad/'
v,i,a=sys.argv[1:4]
t=re.sub(r'@([0-9A-F]{5})\b',r'func_battle_01F\1',open(v).read().split('\n====\n')[int(i)])
hd=re.search(r'(?m)^(?!static)[^\n]*func_battle_01F%s\('%a[2:].upper(),t).start(); pre,b=t[:hd],t[hd:]
keep=[l for l in pre.split('\n') if l and re.search(r'\b(\w+)\(',l) and re.search(r'\b%s\('%re.search(r'\b(\w+)\(',l)[1],b)]
out=[];d=0
for l in b.split('\n'):
    l=l.strip()
    if not l: continue
    d2=d-(l[0]=='}'); ind=d2-(1 if re.match(r'(case\b.*|default):$',l) else 0)
    out.append('    '*max(ind,0)+l); d+=l.count('{')-l.count('}')
r='\n'.join(keep+out)+'\n'; open(S+f'hand/{a}.c','w').write(r); print(r)
