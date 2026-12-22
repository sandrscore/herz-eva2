# am2.py FILE [N]: rank variants of every block by aligned difference (third number) and store the best as hand_ADDR.t; shows top N labels
import sys; sys.path.insert(0,'/tmp/claude-1000/s/614999242243/scratchpad'); A=sys.argv[1:]; sys.argv=['x']
import mv,re
from multiprocessing import Pool
t=re.sub(r'@([0-9A-F]{5})\b',r'func_battle_01F\1',open(A[0]).read())
for a,s in re.findall(r'// (1f\w{5})\n(.*?)(?=// 1f|\Z)',t,re.S):
    E=list(mv.exp(s)); J=[(a,k,x) for k,(c,x) in enumerate(E)]
    with Pool(12) as p: R=p.map(mv.f,J)
    L=sorted((r[3] if len(r)>3 and isinstance(r[3],int) else 999,k) for _,k,_,r in R if r[0] in('SHAPE','DIFF'))
    M=[E[k][0] for _,k,_,r in R if r[0].startswith('MATCH')]
    if M: print(a,'*** MATCH',M[:6])
    print(a,[(d,E[k][0]) for d,k in L[:int(A[1]) if len(A)>1 else 5]])
    if L: open(mv.auto.S+f'hand_{a}.t','w').write(E[L[0][1]][1])
