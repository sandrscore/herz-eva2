import pickle
S='/tmp/claude-1000/s/614999242243/scratchpad/'
r=pickle.load(open(S+'au/res.pkl','rb'))
print({lim:sum(1 for x,o in r.values() if x[0] in('DIFF','SHAPE') and x[1]<=lim) for lim in(1,2,3,4,6,10)})
z=sorted((x[1],a) for a,(x,o) in r.items() if x[0] in('DIFF','SHAPE'))
print(' '.join(f'{a:x}:{n}' for n,a in z[:150]))
