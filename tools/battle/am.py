# am.py FILE : list every variant index that matches (one block)
import sys; sys.path.insert(0,'/tmp/claude-1000/s/614999242243/scratchpad'); A=sys.argv[1:]; sys.argv=['x']
import mv,re
from multiprocessing import Pool
t=re.sub(r'@([0-9A-F]{5})\b',r'func_battle_01F\1',open(A[0]).read())
a,s=re.findall(r'// (1f\w{5})\n(.*?)(?=// 1f|\Z)',t,re.S)[0]
J=[(a,k,x) for k,(c,x) in enumerate(mv.exp(s))]
with Pool(12) as p: print([k for a,k,s,r in p.map(mv.f,J) if r[0][:5]=='MATCH'])
