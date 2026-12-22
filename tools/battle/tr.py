# tr.py SRC FUNC FILE: try text replacements (FILE: old ==== new1 ---- new2 ...) in the real unit and report match.py's first line
import sys,subprocess,re
src,fn,vf=sys.argv[1:]
o=open(src).read(); old,rest=open(vf).read().split('\n====\n'); vs=rest.split('\n----\n'); assert o.count(old)==1,o.count(old)
try:
    for i,v in enumerate(vs):
        open(src,'w').write(o.replace(old,v.rstrip('\n')))
        r=subprocess.run(['.venv/bin/python','tools/match.py',src,fn],capture_output=True,text=True); print(i,(r.stdout or r.stderr).split('\n')[0][:150])
finally: open(src,'w').write(o)
