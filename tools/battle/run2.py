import subprocess,sys,re
S='/tmp/claude-1000/s/614999242243/scratchpad/'
p='/home/deck/eva2-decomp/src/prog/free/fvmaplgt.c'; t=open(p,encoding='utf-8').read()
outs=eval(open(S+'out2.py').read())
best=None
for k,(h,r) in enumerate(outs):
    u=t.replace('@@H@@',h).replace('    @@R@@\n','@@C@@'+r)
    u=u.replace("@@C@@",'').replace("    int win@@","    int win@@")
    if '    int win, editor;\n    edit.light' not in u: u=u.replace("    int win;\n    edit.light","    int win, editor;\n    edit.light")
    open(p,'w',encoding='utf-8').write(u)
    o=subprocess.run(['.venv/bin/python',S+'lab.py','fvmaplgt','5D350','-5'],capture_output=True,text=True).stdout.split('\n')[0]
    m=re.search(r'aligned (\d+)',o); n=int(m.group(1)) if m else 9999
    print(k,n,o[:150])
    if best is None or n<best[0]: best=(n,u,k)
open(p,'w',encoding='utf-8').write(best[1]); print('wrote',best[2])
