# wrap.py ADDR...: whole body as an inline helper called by the exported function
import re,sys,os
S='/tmp/claude-1000/s/614999242243/scratchpad/'
o=''
for a in sys.argv[1:]:
    p=S+'bak2/hand_%s.t'%a
    if not os.path.exists(p): p=S+'hand_%s.t'%a
    if not os.path.exists(p): print('no',a); continue
    t=open(p).read().replace('func_battle_01F','@')
    A=a[2:].upper()
    m=re.search(r'^([a-zA-Z_][\w \*]*?)@%s\(([^)]*)\)\s*\n\{'%A,t,re.M)
    if not m: print('nohead',a); continue
    ret,ar=m[1],m[2]
    names=[re.findall(r'\w+',x)[-1] for x in ar.split(',')] if ar.strip()!='void' else []
    body=t[m.end():]
    inl='static inline %sinner(%s)\n{'%(ret,ar)+body
    call='inner(%s)'%', '.join(names)
    v=ret.strip()=='void'
    if v: W=['    %s;\n'%call]
    else: W=['    return %s;\n'%call,'    %sr = %s;\n    return r;\n'%(ret,call)]
    o+='// %s\n'%a+t[:m.start()]+inl.rstrip()+'\n%s@%s(%s)\n{{{\n'%(ret,A,ar)+'||'.join(W)+'}}\n}\n'
open(S+'wrap.c','w').write(o.replace(')\n{{{\n',')\n{\n{{'))
