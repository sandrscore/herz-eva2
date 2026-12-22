"""app.py UNIT FUNC GROUPS i,j,.. : write a sweep combination into the source"""
import sys,runpy
u,f,g,c=sys.argv[1:5]; sys.argv=['sweep.py',u,f]; sys.stdin=open('/tmp/claude-1000/s/614999242243/scratchpad/gg/'+g)
ns=runpy.run_path('/tmp/claude-1000/s/614999242243/scratchpad/sweep.py',run_name='x')
t=ns['build'](tuple(int(x) for x in c.split(','))); open(f'/home/deck/eva2-decomp/src/prog/free/{u}.c','w',encoding='utf-8').write(t); print('applied')
