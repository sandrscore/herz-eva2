S='/tmp/claude-1000/s/614999242243/scratchpad/'
p=S+'auto.py'; s=open(p).read()
s=s.replace("from prep import prep,nice\n","from prep import prep,nice\nfrom post import post\n",1)
a="    r=comp(a,o); open(f,'w').write(o)\n"; assert a in s
s=s.replace(a,"    q=post(o); r=comp(a,q)\n    if r[0][:5]!='MATCH':\n        r0=comp(a,o)\n        if r0[0][:5]=='MATCH' or r[0]=='CERR' and r0[0]!='CERR': q,r=o,r0\n    o=q; open(f,'w').write(o)\n",1)
open(p,'w').write(s)
p=S+'mkall.py'; s=open(p).read()
s=s.replace("; st=set(re","\nT=re.sub(r'(struct BtUnit \\{.*?)    char x14;.*?    char x1B;[^\\n]*\\n',r'\\1    char flag[8];                   /* +0x14 */\\n',T,flags=re.S)\nT=re.sub(r'(struct BtEnv \\{.*?)    char x2;.*?    char x9;[^\\n]*\\n',r'\\1    char flag[8];                   /* +0x2 */\\n',T,flags=re.S)\nst=set(re",1)
assert "+main+T+ov" in s
s=s.replace("+main+T+ov","+main+T+open(S+'flags.inc').read()+ov",1)
open(p,'w').write(s)
