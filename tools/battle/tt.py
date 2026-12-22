"""tt.py ADDR : read alternatives from stdin separated by lines of ----; print score and diffs"""
import sys,subprocess; a=sys.argv[1]; V='-v' in sys.argv; sys.argv=['x']; sys.path.insert(0,'/tmp/claude-1000/s/614999242243/scratchpad')
import auto
for k,o in enumerate(sys.stdin.read().split('----\n')):
    r=auto.comp(int(a,16),o,'q'); print(k,r)
    if r[0][:5]=='MATCH': open(f'{auto.S}hand/{a}.c','w').write(o); print('saved'); break
