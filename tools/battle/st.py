import pickle,sys
r=pickle.load(open('/tmp/claude-1000/s/614999242243/scratchpad/au/res.pkl','rb'))
lo,hi=[int(x,16) for x in sys.argv[1].split('-')]
for a,(x,o) in sorted(r.items()):
    if lo<=a<hi and x[0] not in('MATCH','MATCH(fuzzy)') and (len(sys.argv)<3 or x[0] in sys.argv[2:]): print(f'{a:x}',str(x).replace('/tmp/claude-1000/s/614999242243/scratchpad/au/w/battle/','')[:170])
