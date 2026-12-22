# wrapf.py IN OUT: wrap every block of a variants file
import re,sys
t=open(sys.argv[1]).read(); o=''
for b in re.split(r'(?m)^(?=// 1f)',t):
    if not b.strip(): continue
    a=b[3:10]; A=a[2:].upper()
    m=re.search(r'^([a-zA-Z_][\w \*]*?)@%s\(([^)]*)\)\s*\n\{'%A,b,re.M)
    ret,ar=m[1],m[2]
    names=[re.findall(r'\w+',x)[-1] for x in ar.split(',')] if ar.strip()!='void' else []
    call='inner(%s)'%', '.join(names)
    o+=b[:m.start()]+'static inline %sinner(%s)\n{'%(ret,ar)+b[m.end():].rstrip()+'\n%s@%s(%s)\n{\n    return %s;\n}\n'%(ret,A,ar,call)
open(sys.argv[2],'w').write(o)
