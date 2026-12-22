"""objvar.py UNIT FUNC < VARIANTS [(old,new),..]: compile through the real build path, report misplaced functions"""
import subprocess,sys,re
S='/tmp/claude-1000/s/614999242243/scratchpad/'; sys.path.insert(0,S)
import objchk
R='/home/deck/eva2-decomp/'; u=sys.argv[1]; p=R+f'src/prog/free/{u}.c'; t=open(p,encoding='utf-8').read()
try:
    for k,(a,b) in enumerate([('','')]+eval(sys.stdin.read())):
        assert a in t,a
        open(p,'w',encoding='utf-8').write(t.replace(a,b,1) if a else t)
        r=subprocess.run(['tools/cc.sh','ee-gcc2.96','-O2 -G0',f'src/prog/free/{u}.c','build/objvar_t.o'],cwd=R,capture_output=True,text=True)
        print(k,r.returncode,objchk.chk(u,R+'build/objvar_t.o') or 'ok')
finally: open(p,'w',encoding='utf-8').write(t); subprocess.run(['rm','-f',R+'build/objvar_t.o',R+'build/npcedit_t.o'])
