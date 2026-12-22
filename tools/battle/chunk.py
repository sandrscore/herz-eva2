# chunk.py FILE ADDR VARFILE IDXFILE : roba.py in chunks of 63, ranked
import subprocess,sys
S='/tmp/claude-1000/s/614999242243/scratchpad/'
f,a,v,ix=sys.argv[1:5]
V=open(S+v).read().split('\n====\n'); L=open(S+ix).read().split('\n'); R=[]
for i in range(0,len(V),63):
    open(S+'ch.t','w').write('\n====\n'.join(V[i:i+63]))
    o=subprocess.run(['.venv/bin/python',S+'roba.py',f,a,S+'ch.t','1'],capture_output=True,text=True).stdout
    for l in o.split('\n'):
        if l: p,b=l.split()[:2]; R.append((0 if b=='Y' else 999 if b=='E' else int(b),i+int(p)))
open(S+'chunk.res','w').write('\n'.join(f'{d} {j} {L[j]}' for d,j in R)); R.sort(); print([(d,j,L[j]) for d,j in R[:14]]); print(len(R),'E',sum(d==999 for d,_ in R),'Y',sum(d==0 for d,_ in R))
