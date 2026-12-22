import re
t=open('build/prog/free.map').read()
prev=None
for m in re.finditer(r"^\s+0x0*(1f[0-9a-f]{5})\s+(\w+_free_01F[0-9A-F]{5})\s*$",t,re.M):
    a=int(m[1],16); b=int(m[2][-8:],16)
    if a-b!=prev:
        print(m[2],hex(a),a-b); prev=a-b
