import pickle,sys
S='/tmp/claude-1000/s/614999242243/scratchpad/'
res=pickle.load(open(S+'au/res.pkl','rb'))
for a in sys.argv[1:]:
    o=open(S+f'hand_{a}.t').read(); res[int(a,16)]=(('MATCH(fuzzy)',0,1),o); open(S+f'au/c/{a}.c','w').write(o)
pickle.dump(res,open(S+'au/res.pkl','wb'))
