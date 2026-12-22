import re
S='/tmp/claude-1000/s/614999242243/scratchpad/'
SZ={'int':4,'unsigned int':4,'float':4,'short':2,'unsigned short':2,'char':1,'unsigned char':1,'signed char':1,'long':8,'unsigned long':8,'BtPos':16,'HHObject':0,'BtPid':4,'BtCell':4,'BtPresent':4}
SCAL={'BtPid','int','unsigned int','float','short','unsigned short','char','unsigned char','signed char','long','unsigned long'}
FLAG={'BtUnit':0x14,'BtEnv':2}          # char flag[8]
ST=None
def load():
    global ST,G,PRT
    T=open(S+'types.h').read()
    ST={}
    for m in re.finditer(r'struct (\w+) \{(?:[^\n]*)\n(.*?)\n\};',T,re.S):
        F={}
        for l in m[2].split('\n'):
            q=re.match(r'    ([\w ]+?\**) ?(x|pad)(\w+)(\[(\w+)\])?;',l)
            if q: F[q[2]+q[3]]=(q[1].replace(' *','*').strip(),int(q[5],0) if q[5] else None)
            q=re.match(r'    [\w ]+\(\*x(\w+)\)',l)
            if q: F['x'+q[1]]=('FN*',None)
        ST[m[1]]=F
    def sz(n):
        if n in SZ: return SZ[n]
        F=ST[n]; end=0
        for k,(t,a) in F.items():
            o=int(re.sub('^(x|pad)','',k),16); s=4 if t.endswith('*') else sz(t); end=max(end,o+s*(a or 1))
        SZ[n]=(end+3)&~3; return SZ[n]
    for n in ST: sz(n)
    G={}
    for t,n,a in re.findall(r'^extern ([\w ]+?\**) ?(\w+)(\[[^;]*\])?;',open(S+'bglob.h').read(),re.M): G[n]=t.replace(' *','*').strip()+('*' if a else '')
def size(t):
    if t.endswith('*'): return 4
    return SZ.get(t,0)
def types(o):
    V=dict(G)
    h=o[:o.find('{')]
    for t,n in re.findall(r'[(,] *((?:unsigned )?\w+ \**)(\w+)(?=[,)])',h): V[n]=t.replace(' *','*').strip()
    for t,n,a in re.findall(r'^    ((?:unsigned )?\w+ \**)(\w+)(\[\w+\])?;',o,re.M): V[n]=t.replace(' *','*').strip()+('*' if a else '')
    return V
def path_t(p,V):
    k=re.split(r'->|\.',p); t=V.get(k[0])
    if t is None: return None
    for f in k[1:]:
        s=t.rstrip('*'); F=ST.get(s)
        if not F or f not in F: return None
        t=F[f][0]+('*' if F[f][1] else '')
    return t
def num(s): return int(s,0)
PATH=r'(?<![\w>.])(\w+(?:(?:->|\.)x[0-9A-F]+)*)'
OPT={'lb':'char','lbu':'unsigned char','lh':'short','lhu':'unsigned short','lw':'int','lwc1':'float','sb':'char','sh':'short','sw':'int','swc1':'float','lq':'BtPos','sq':'BtPos','ld':'long','sd':'long'}
def access(asm,k,store):
    c={}
    for m in re.finditer(rf'\s(l[bhwqd]u?|lwc1|s[bhwqd]|swc1)\s+\$\w+, 0x{k:X}\((\$\w+)\)',asm):
        if m[2]!='$sp' and (m[1][0]=='s')==store: c[m[1]]=c.get(m[1],0)+1
    if k==0:
        for m in re.finditer(r'\s(l[bhwqd]u?|lwc1|s[bhwqd]|swc1)\s+\$\w+, 0x0\((\$\w+)\)',asm): pass
    return OPT[max(c,key=c.get)] if c else None
def fallback(o,asm):
    # members the shared layout cannot express for this access
    V=types(o); i=o.find('{'); head,b=o[:i],o[i:]
    HP=r'(?<![\w>.])((?:\w+(?:\[[^\[\]]*\])?)(?:(?:->|\.)x[0-9A-F]+(?:\[[^\[\]]*\])?)*)(->|\.)unk([0-9A-F]+)\b(\s*(?:[-+|&]?=(?!=)))?'
    def r(m):
        k=int(m[3],16); st=bool(m[4]); base=re.sub(r'\[[^\[\]]*\]','',m[1])
        t=path_t(base,V); ty=access(asm,k,st) or access(asm,k,not st)
        if not ty or b[m.end():m.end()+1]=='(': return m[0]
        amp='' if m[2]=='->' else '&'
        F=ST.get(t.rstrip('*')) if t else None
        if F and f'x{k:X}' in F:
            cur=F[f'x{k:X}'][0]
            if not st and SZ.get(ty,4)<size(cur) and cur!='float': return f'({ty}) {m[1]}{m[2]}x{k:X}'
            return f'*({ty} *) &{m[1]}{m[2]}x{k:X}'+(m[4] or '')
        return f'*({ty} *) ((char *) {amp}{m[1]} + 0x{k:X})'+(m[4] or '')
    for _ in range(3):
        n=re.sub(HP,r,b)
        if n==b: break
        b=n
    # member of a parenthesised expression, and calls through a member
    for _ in range(12):
        m=re.search(r'(->|\.)unk([0-9A-F]+)\b(\s*(?:[-+|&^]?=(?!=)))?',b)
        if not m: break
        e=m.start(); i=e
        while i>0:
            ch=b[i-1]
            if ch in ')]':
                d=0
                while True:
                    i-=1; d+=(b[i] in ')]')-(b[i] in '([')
                    if d==0: break
            elif ch.isalnum() or ch=='_' or ch=='.': i-=1
            elif b[i-2:i]=='->': i-=2
            else: break
        x=b[i:e]; k=int(m[2],16); st=bool(m[3]); amp='&' if m[1]=='.' else ''
        if x.startswith('sizeof') or not x: break
        if b[m.end():m.end()+1]=='(':
            f=lambda q:re.sub(r'\s+',' ',q); void_=re.search(r'(?:^|\n) +$',b[:i]) is not None
            b=b[:i]+f'(*({"void" if void_ else "int"} (**)()) ((char *) {amp}{x} + 0x{k:X}))'+b[m.end():]; continue
        ty=access(asm,k,st) or access(asm,k,not st) or 'int'
        b=b[:i]+f'*({ty} *) ((char *) {amp}{x} + 0x{k:X})'+(m[3] or '')+b[m.end():]
    return fixups(head+b)
RP=None
ASM=['']
def fixups(o):
    global RP
    if RP is None: RP={m[2]:m[1].strip() for m in re.finditer(r'^extern ([\w ]+?\**) ?(\w+)\(',open(S+'au/btall.h').read(),re.M)}
    if ST is None: load()
    def p1(m):
        t=RP.get(m[1],''); k=num(m[3])
        if not t.endswith('*') or t=='void*' or t=='void *': return m[0]
        u=t[:-1].strip(); z=size(u)
        if u in SCAL: return m[0] if k%z else f'{m[1]}{m[2]} + {k//z}'
        F=ST.get(u) or {}
        return f'&{m[1]}{m[2]}->x{k:X}' if f'x{k:X}' in F else f'(void *) ((char *) {m[1]}{m[2]} + {m[3]})'
    o=re.sub(r'\b(func_\w+)(\((?:[^()]|\([^()]*\))*\)) \+ (0x[0-9A-F]+|\d+)(?=[;,)])',p1,o)
    o=re.sub(r'(\(\w+ \*\)) (\(\(char \*\) (?:[^()]|\((?:[^()]|\([^()]*\))*\))*)\) \+ (0x[0-9A-F]+|\d+)(?=[;,)])',r'\1 \2 + \3)',o)
    o=re.sub(r'(&[\w>.\-]+\[[^\[\]]*\]) \+ (0x[0-9A-F]+|\d+)(?=[;,)])',r'(void *) ((char *) \1 + \2)',o)
    m=re.search(r'^ +return \*\(float \*\)&\w+;\n',o,re.M)
    if m and re.match(r'float func_',o): o='void'+o[5:].replace(m[0],'')
    def p5(m):
        z=SZ.get(m[1],0); a,b=num(m[4]),num(m[5])
        return f'(({m[1]} *) {m[2]})[{m[3]}{" + "+str(b//z) if b else ""}]' if z and a==z and b%z==0 else m[0]
    o=flagfix(base0(o,ASM[0]))
    o=re.sub(r'\*\(((?:unsigned )?\w+) \*\) \(\(char \*\) \(([\w>.\-]+) \+ \((\w+) \* (0x[0-9A-F]+|\d+)\)\) \+ (0x[0-9A-F]+|\d+)\)',p5,o)
    return o
def base0(o,asm=''):
    """plain dereferences of structure and void pointers"""
    V=types(o); i=o.find('{'); head,b=o[:i],o[i:]
    b=re.sub(r'\((\w+) \*\) (\w+)->world\[0\]\[0\]',r'*(\1 **) \2',b)
    b=re.sub(r'(?<![\w>.\]])(\w+)->world\[0\]\[0\]',r'*(int *) \1',b)
    def acc(st):
        c={}
        for m in re.finditer(r'\s(l[bhw]u?|lwc1|s[bhw]|swc1)\s+\$\w+, 0x0\((\$\w+)\)',asm):
            if (m[1][0]=='s')==st: c[m[1]]=c.get(m[1],0)+1
        return OPT[max(c,key=c.get)] if c else 'int'
    def r(m):
        e=m[2]; t=path_t(re.sub(r'\[[^\[\]]*\]','',e),V)
        if t is None or not t.endswith('*'): 
            if t is None: return m[0]
            return f'{m[1]}*({acc(bool(m[3]))} *) {e}'+(m[3] or '') if t in('int','unsigned int') else m[0]
        u=t[:-1]
        if u in SCAL or u.endswith('*') or u=='BtPos': return m[0]
        F=ST.get(u) or {}
        if 'x0' in F: return f'{m[1]}{e}->x0'+(m[3] or '')
        return f'{m[1]}*({acc(bool(m[3]))} *) {e}'+(m[3] or '')
    for _ in range(3):
        b=re.sub(r'((?:^ +|[(,=!&|<>] ?|return |\) )(?:-)?)\*((?:\w+)(?:(?:->|\.)\w+(?:\[[^\[\]]*\])?)*)(?![\w(\[]|->|\.)(\s*(?:[-+|&^]?=(?!=)))?',lambda m:m[0] if m[1].endswith(') ') and re.search(r'\w\) $',m[1]) and 0 else r(m),b,flags=re.M)
    b=re.sub(r'(?<![\w>.])\*(\w+)->work\b',r'*(void **) \1->work',b)
    D_=dict((n,t.strip()) for t,n in re.findall(r'^    ((?:unsigned )?\w+ \**)(\w+);',o,re.M))
    def e4(m):
        t=D_.get(m[2]); 
        return f'{m[1]}{m[2]} = *({t}{"" if t[-1]=="*" else " "}*) ({m[3]});' if t and (t.endswith('*') or t in SCAL) else m[0]
    b=re.sub(r'^( +)(\w+) = \*\((?:\(\w+ \*\) )?\((\(char \*\) .*)\)\);$',e4,b,flags=re.M)
    def fl(m):
        k=int(m[2],16); t=path_t(m[1],V); u=(t or '').rstrip('*')
        return f'&{m[1]}->flag[{k-FLAG[u]}]' if u in FLAG and FLAG[u]<=k<FLAG[u]+8 else m[0]
    b=re.sub(r'&([\w>.\-]+)->x([0-9A-F]+)\b(?![\[.])',fl,b)
    b=re.sub(r'\(int\) \((\w+) - (\w+)\) >> 2',r'((char *) \1 - (char *) \2) >> 2',b)
    b=re.sub(r'\*\(void \*\)0x([0-9A-F]{6})\b',lambda m:'D_00'+m[1],b)
    b=re.sub(r'\(\*\)\(\?\)','(*)(int)',b); b=re.sub(r'(?<=[(,])\?(?=[,)])','int',b)
    b=re.sub(r'BW\(BW\(int\) (func_\w+\(.*\))\);',r'\1;',b); b=re.sub(r'BW\((?:float|int)\) ',r'',b)
    b=b.replace('(unaligned int) ','')
    return head+b
def flagfix(o):
    o=re.sub(r'btFlagMask\(&([\w>.\-]+), (0x[0-9A-F]{2})\)',lambda m:m[0] if bin(0xFF^int(m[2],16)).count('1')!=1 else f'({m[1]} & ~{0xFF^int(m[2],16):#x})'.replace('0x','0x'),o)
    def r(m):
        n,c,v,a,b_,P=m[1],m[2],m[3],m[4],m[5],m[6]
        if len(re.findall(rf'\b{v}\b',o))!=4: return m[0]
        A=re.fullmatch(r'\(unsigned char\) '+re.escape(P)+r' \| (\w+)',a); B=re.fullmatch(r'(?:\(unsigned char\) )?\('+re.escape(P)+r' & ~(\w+)\)',b_)
        A2=re.fullmatch(r'\(unsigned char\) '+re.escape(P)+r' \| (\w+)',b_); B2=re.fullmatch(r'(?:\(unsigned char\) )?\('+re.escape(P)+r' & ~(\w+)\)',a)
        if A and B: x,y=f'{P} |= {A[1]};',f'{P} &= ~{B[1]};'
        elif A2 and B2: x,y=f'{P} &= ~{B2[1]};',f'{P} |= {A2[1]};'
        else: x,y=f'{P} = {a};',f'{P} = {b_};'
        return f'{n}if ({c}) {{\n{n}    {x}\n{n}}} else {{\n{n}    {y}\n{n}}}\n'
    o=re.sub(r'^( +)if \((.*)\) \{\n +(\w+) = (.*);\n +\} else \{\n +\3 = (.*);\n +\}\n +([\w>.\-]+) = \3;\n',r,o,flags=re.M)
    o=re.sub(r'\*\(char \*\) \(\(char \*\) \((\w+) \+ \((\w+) >> 3\)\) \+ (0x\w+|\d+)\) & \(1 << \(\2 & 7\)\)',r'btFlagGet((char *) \1 + \3, \2)',o)
    return o
def post(o):
    if ST is None: load()
    V=types(o); i=o.find('{'); head,b=o[:i],o[i:]
    ptr={v:t[:-1] for v,t in V.items() if t.endswith('*') and t!='void*'}
    def fieldat(t,k):
        F=ST.get(t)
        return F and f'x{k:X}' in F
    # v += K
    def r1(m):
        t=path_t(m[2],V)
        if not t or not t.endswith('*'): return m[0]
        s=size(t[:-1]); k=num(m[4])
        if s and k%s==0: return f'{m[1]}{m[2]} {m[3]}= {k//s};'
        return f'{m[1]}{m[2]} = ({t[:-1]} *) ((char *) {m[2]} {m[3]} {m[4]});'
    b=re.sub(r'^( +)'+PATH+r' ([+-])= (0x[0-9A-F]+|\d+);',r1,b,flags=re.M)
    # P + E
    def r2(m):
        pre,p,e=m[1],m[2],m[3]
        t=path_t(p,V)
        if not t or not t.endswith('*') or t=='void*': return m[0]
        u=t[:-1]; s=size(u)
        if re.fullmatch(r'0x[0-9A-F]+|\d+',e):
            k=num(e)
            if fieldat(u,k): return f'{pre}&{p}->x{k:X}'
            if s and k%s==0 and u!='char': return f'{pre}{p} + {k//s}'
            return f'{pre}({u} *) ((char *) {p} + {e})' if s!=1 else m[0]
        q=re.fullmatch(r'\((.+) \* (0x[0-9A-F]+|\d+)\)',e)
        if q:
            k=num(q[2])
            if s and k%s==0: return f'{pre}&{p}[{q[1]}]' if k==s else f'{pre}&{p}[{q[1]} * {k//s}]'
        if s==1: return m[0]
        return f'{pre}({u} *) ((char *) {p} + {e})'
    E=r'(0x[0-9A-F]+|\d+|\((?:[^()]|\([^()]*\))+ \* (?:0x[0-9A-F]+|\d+)\)|\w+)(?!\w|->|\.|\(|\[| \*)'
    b=re.sub(r'((?:^|[(,=] ?|return ))'+PATH+r' \+ '+E,r2,b,flags=re.M)
    # E + P  -> same
    def r3(m):
        t=path_t(m[3],V)
        if not t or not t.endswith('*') or t=='void*': return m[0]
        return r2(re.match(r'()(.*?)\0(.*)$',f'{m[3]}\0{m[2]}') and _M([m[0],m[1],m[3],m[2]]))
    class _M:
        def __init__(s,a): s.a=a
        def __getitem__(s,i): return s.a[i]
    b=re.sub(r'([(,=] ?)(\((?:[^()]|\([^()]*\))+ \* (?:0x[0-9A-F]+|\d+)\)|\w+) \+ '+PATH+r'(?=[,);])',r3,b)
    b=re.sub(r'\(&([\w>.\-]+)\[([^\[\]]+)\]\)->',r'\1[\2].',b)
    b=re.sub(r'\*\(&([\w>.\-]+)\[([^\[\]]+)\]\)',r'\1[\2]',b)
    b=re.sub(r'\*\((\w+) \+ (\d+)\)',r'\1[\2]',b)
    # scalar pointer with a field: element
    def r8(m):
        t=path_t(m[1],V)
        if not t or not t.endswith('*') or t[:-1] not in SCAL: return m[0]
        z=SZ[t[:-1]]; k=int(m[2],16)
        return m[0] if k%z else f'{m[1]}[{k//z}]'
    b=re.sub(PATH+r'->unk([0-9A-F]+)\b',r8,b)
    def r9(m):
        t=path_t(m[1],V)
        if not t or not t.endswith('*') or t[:-1] not in SCAL: return m[0]
        z=SZ[t[:-1]]; k=int(m[3],16)
        return m[0] if k%z else f'{m[1]}[{m[2]} + {k//z}]' if k else f'{m[1]}[{m[2]}]'
    b=re.sub(PATH+r'\[((?:[^\[\]]|\[[^\[\]]*\])+)\]\.unk([0-9A-F]+)\b',r9,b)
    def r10(m):
        t=V.get(m[1]); z=SZ.get(t,0) if t else 0; k=num(m[3])
        return f'(&{m[1]})[{m[2]} * {k//z}]' if z and k%z==0 else m[0]
    b=re.sub(r'\*\(&(D_\w+) \+ \(((?:[^()]|\([^()]*\))+) \* (0x[0-9A-F]+|\d+)\)\)',r10,b)
    def r11(m):
        t=V.get(m[3]); k=num(m[2])
        if not t or not t.endswith('*') or m[4]!=m[2]: return m[0]
        u=t[:-1]
        if SZ.get(u)==k: return f'&{m[3]}[{m[1]} - 1]'
        r=re.match(r'\s*(\w+) \*',head); return f'({r[1] if r else "void"} *) ((char *) {m[3]} + ({m[1]} - 1) * {k:#x})'.replace('0x','0x')
    b=re.sub(r'\((\w+) \* (0x[0-9A-F]+|\d+)\) \+ \((D_\w+) - (0x[0-9A-F]+|\d+)\)',r11,b)
    # flag bits
    def reg(p):
        q=re.fullmatch(r'(.*?)(->|\.)x([0-9A-F]+)',p)
        if not q: return None
        t=path_t(q[1],V)
        if not t: return None
        u=t.rstrip('*'); k=int(q[3],16)
        if u in FLAG and FLAG[u]<=k<FLAG[u]+8: return q[1]+q[2]+'flag',k-FLAG[u]
        return None
    def bit(k): return k.bit_length()-1 if k and k&(k-1)==0 else None
    def r4(m):
        p=m[1]; t=path_t(p,V); k=num(m[2])
        if t!='char' or not ('->' in p or '.' in p): return m[0]
        g=reg(p)
        if bit(k) is None: return f'btFlagMask({g[0]+f" + {g[1]}" if g and g[1] else g[0] if g else "&"+p}, {m[2]})'
        if g: return f'btFlagGet({g[0]}, {g[1]*8+bit(k)})'
        return f'btFlagGet(&{p}, {bit(k)})'
    b=re.sub(PATH+r' & (0x[0-9A-F]+|\d+)',r4,b)
    def r5(m):
        g=reg(m[2])
        if not g: return m[0]
        k=num(m[4])
        if m[3]=='|=' and bit(k) is not None: return f'{m[1]}btFlagOn({g[0]}, {g[1]*8+bit(k)});'
        return m[0]
    b=re.sub(r'^( +)'+PATH+r' (\|=) (0x[0-9A-F]+|\d+);',r5,b,flags=re.M)
    def r6(m):
        g=reg(m[2])
        if not g: return m[0]
        return f'{m[1]}btFlagOff({g[0]}, {g[1]*8+bit(num(m[3]))});'
    b=re.sub(r'^( +)'+PATH+r' &= ~(0x[0-9A-F]+|\d+);',r6,b,flags=re.M)
    def r7(m):
        g=reg(m[1]); return m[0] if not g else f'{g[0]}[{g[1]}]'
    b=re.sub(PATH+r'(?![\w>.\-])',r7,b); b=b.replace('->flag[0]','->flag[0]'); b=re.sub(r'&([\w>.\-]+)\[0\](?!\w)',r'\1',b)
    b=re.sub(r'!\((btFlag\w+\([^()]*\))\)',r'!\1',b); b=re.sub(r'\((btFlagGet\([^()]*\))\) (&&|\|\|)',r'\1 \2',b)
    return fixups(head+b)
