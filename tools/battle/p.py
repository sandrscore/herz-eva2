"""p.py UNIT < multi: sections '@@FUNC' followed by code; puts each then labs all. Extra '@@TOP' text replaced? no"""
import sys,re,subprocess
S='/tmp/claude-1000/s/614999242243/scratchpad/'
u=sys.argv[1]; t=sys.stdin.read(); parts=re.split(r'^@@(\w+)\n',t,flags=re.M)[1:]
fs=[]
for f,c in zip(parts[::2],parts[1::2]):
    subprocess.run(['python3',S+'put.py',u,f],input=c,text=True,check=True); fs.append(f)
subprocess.run(['.venv/bin/python','tools/pgen.py','free'],stdout=subprocess.DEVNULL,cwd='/home/deck/eva2-decomp')
subprocess.run(['.venv/bin/python',S+'lab.py',u,*fs,*sys.argv[2:]],cwd='/home/deck/eva2-decomp')
