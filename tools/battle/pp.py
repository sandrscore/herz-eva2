import re,sys
S='/tmp/claude-1000/s/614999242243/scratchpad/'
b={}; order=[]
def load(*fs):
    for f in fs:
        t=open(S+f).read()
        for m in re.finditer(r'// (1f\w{5})\n.*?(?=\n// 1f|\Z)',t,re.S): b[m.group(1)]=m.group(0).rstrip()
def r(a,*p):
    s=b[a]
    for o,n in p:
        if o not in s: print('MISSING',a,o[:60])
        s=s.replace(o,n)
    b[a]=s; 
    if a not in order: order.append(a)
def new(txt):
    for m in re.finditer(r'// (1f\w{5})\n.*?(?=\n// 1f|\Z)',txt,re.S):
        b[m.group(1)]=m.group(0).rstrip(); order.append(m.group(1))
def out(f): open(S+f,'w').write('\n'.join(b[a] for a in order)+'\n')
