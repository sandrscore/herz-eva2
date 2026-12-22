import sys; A=sys.argv[1:]; sys.argv=['x']; sys.path.insert(0,'/tmp/claude-1000/s/614999242243/scratchpad')
import vary,auto
for x in A:
    a=int(x,16); o=open(f'{auto.OUT}/{a:x}.c').read(); h,L=vary.split(o)
    print(x,vary.comp(a,o))
    for f in vary.ALL:
        try: V=list(f(h,L))
        except Exception as e: print(f.__name__,'EXC',repr(e)); continue
        for n,h2,L2 in V: 
            s=vary.join(h2,L2); print('  ',n,vary.comp(a,s,'t')); 
            if '-p' in A: print(s)
