import sys; a=int(sys.argv[1],16); sys.argv=['x']; sys.path.insert(0,'/tmp/claude-1000/s/614999242243/scratchpad')
import auto,io
d=auto.S+'au/t.s'; open(d,'w').write(auto.with_tables('battle',auto.prep(auto.F[a][1]),auto.RO))
o=auto.MM.parse_flags(['-t','mipsee-gcc-c','--globals','used','--knr','--comment-style','none','--context',auto.S+'au/ctx.c',d]); auto.MM.run(o)
