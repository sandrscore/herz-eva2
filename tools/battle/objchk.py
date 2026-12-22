"""objchk.py UNIT...: check built objects' function offsets against names (sizes), quick"""
import sys,re,subprocess
R='/home/deck/eva2-decomp/'; O=R+'tools/bin/mips-ps2-decompals-objdump'
def chk(u,obj=None):
    o=subprocess.run([O,'-t',obj or f'{R}build/src/prog/free/{u}.o'],capture_output=True,text=True).stdout
    s=sorted((int(m[1],16),int(m[2],16)) for m in re.finditer(r'^([0-9a-f]{8}) .*?F? \.text\s.*?func_free_(01F[0-9A-F]{5})$',o,re.M))
    d=None; bad=[]
    for a,b in s:
        if d is not None and b-a!=d: bad.append('%X'%b)
        d=b-a
    return bad
if __name__=='__main__':
    for u in sys.argv[1:]: print(u,chk(u) or 'ok')
