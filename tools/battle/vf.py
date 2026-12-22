"""vd.py UNIT FUNC GROUPSFILE i,j,..: aligned diff of one sweep combination with context (does not write the source)"""
import sys,runpy
sys.path.insert(0,'/tmp/claude-1000/s/614999242243/scratchpad')
import io,contextlib,shutil,os,subprocess
u,f,g,c=sys.argv[1:5]; MX=int(sys.argv[5]) if len(sys.argv)>5 else 40
sys.argv=['sweep.py',u,f]; sys.stdin=open(g)
ns=runpy.run_path('/tmp/claude-1000/s/614999242243/scratchpad/sweep.py',run_name='x')
t=ns['build'](tuple(int(x) for x in c.split(',')))
lab=ns['lab']; lab.mirror()
lab.run(u,[f] if isinstance(f,str) else f,text=t,full=True,mx=MX)
