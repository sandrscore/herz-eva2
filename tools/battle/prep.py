import re,struct
INS=re.compile(r'^(\s*/\*[^*]*\*/\s+)(\S+)(?:\s+(.*?))?\s*$')
def f32(d):
    """the EE compiler truncates constants"""
    from fractions import Fraction
    v=struct.unpack('<f',struct.pack('<f',d))[0]
    if abs(Fraction(v))>abs(Fraction(repr(d)) if not isinstance(d,str) else Fraction(d)):
        b=struct.unpack('<I',struct.pack('<f',v))[0]-1; v=struct.unpack('<f',struct.pack('<I',b))[0]
    return v
def nice(s):
    v=struct.unpack('<f',struct.pack('<f',float(s)))[0]
    if v==0 or abs(v)<1e-20: return s
    b=struct.unpack('<I',struct.pack('<f',abs(v)))[0]
    w=struct.unpack('<f',struct.pack('<I',b+1))[0]
    from fractions import Fraction
    lo,hi=Fraction(abs(v)),Fraction(w)
    for p in range(1,10):
        for x in (abs(v),(float(lo)+float(hi))/2,w):
            t=f'{x:.{p}g}'
            if lo<=Fraction(t)<hi:
                t=format(float(t),'.12f').rstrip('0') if abs(float(t))>=1e-6 else t
                if t.endswith('.'): t+='0'
                return ('-' if v<0 else '')+t
    return s
def prep(text):
    L=text.split('\n'); 
    P=[INS.match(l) for l in L]
    ins=lambda i:(P[i][2],[a.strip() for a in (P[i][3] or '').split(',')]) if P[i] else (None,[])
    idx=[i for i in range(len(L)) if P[i]]
    # cvt.w.s words, sqrt
    for k,i in enumerate(idx):
        op,a=ins(i)
        if op=='.word' and (m:=re.match(r'(0x46\w{6})',a[0])):
            w=int(m[1],16)
            if w&0x3f==0x24: L[i]=f'{P[i][1]}cvt.w.s    $f{(w>>6)&31}, $f{(w>>11)&31}'
        if op=='c1':
            w=int(a[0],16)
            if w&0x3f==4:
                # drop the inline attempt, keep the library call
                L[i]=''
                j=k+1; n=0
                while j<len(idx) and n<6:
                    o,b=ins(idx[j])
                    if o=='c.eq.s' and b[0]==b[1]: L[idx[j]]=''
                    elif o in('bc1t','bc1tl'):
                        L[idx[j]]=''
                        if o=='bc1tl': L[idx[j+1]]=''
                        break
                    j+=1;n+=1
    P=[INS.match(l) for l in L]
    idx=[i for i in range(len(L)) if P[i]]
    # unaligned 16-byte copies -> lq/sq
    MEM=re.compile(r'(-?(?:0x)?[0-9A-Fa-f]*)\((\$\w+)\)|(\S+)\((\$\w+)\)')
    def mem(s):
        m=re.match(r'(-?(?:0x[0-9A-Fa-f]+|\d+)?)\((\$\w+)\)$',s)
        if m: return int(m[1] or '0',0),m[2],''
        m=re.match(r'%lo\((\w+?)(?: \+ (0x\w+|\d+))?\)\((\$\w+)\)$',s)
        if m: return int(m[2] or '0',0),m[3],m[1]
        return None
    def fmt(o,b,s): return (f'%lo({s}'+(f' + 0x{o:X}' if o else '')+f')({b})') if s else (f'{"-" if o<0 else ""}0x{abs(o):X}({b})')
    halves=[]  # (kind, reg, off, base, sym, lines)
    k=0; used=set()
    for k,i in enumerate(idx):
        if i in used: continue
        op,a=ins(i)
        if op in('ldl','sdl','ldr','sdr'):
            m=mem(a[1]); 
            if not m: continue
            other={'ldl':'ldr','ldr':'ldl','sdl':'sdr','sdr':'sdl'}[op]
            for j in idx[k+1:k+9]:
                o,b=ins(j)
                if o==other and b[0]==a[0]:
                    n=mem(b[1])
                    if n and n[1]==m[1] and abs(n[0]-m[0])==7: 
                        used|={i,j}; halves.append([op[0],a[0],min(m[0],n[0]),m[1],m[2],i,j]); break
        elif op in('ld','sd') and a[0] not in('$ra','$s0','$s1','$s2','$s3','$s4','$s5','$s6','$s7','$fp','$gp','$zero'):
            m=mem(a[1])
            if m: halves.append([op[0],a[0],m[0],m[1],m[2],i,i])
    halves.sort(key=lambda h:h[5])
    done=set()
    for x,h in enumerate(halves):
        if x in done or h[0]!='l': continue
        # partner load
        for y in range(x+1,min(x+6,len(halves))):
            g=halves[y]
            if y in done or g[0]!='l' or g[3]!=h[3] or g[4]!=h[4] or abs(g[2]-h[2])!=8 : continue
            lo,hi=(h,g) if h[2]<g[2] else (g,h)
            sl=[(z,s) for z,s in enumerate(halves) if z not in done and s[0]=='s' and s[1]==lo[1] and s[5]>lo[5]][:2]
            sh=[(z,s) for z,s in enumerate(halves) if z not in done and s[0]=='s' and s[1]==hi[1] and s[5]>hi[5]][:2]
            hit=None
            for z,s in sl:
                for w,t in sh:
                    if s[3]==t[3] and s[4]==t[4] and t[2]-s[2]==8: hit=hit or (z,s,w,t)
            if not hit: continue
            z,s,w,t=hit; done|={x,y,z,w}
            for q in (h,g,s,t): 
                for l in q[5:7]: L[l]=''
            first=min(h[5],g[5]); last=max(s[6],t[6])
            L[first]=f'{P[first][1]}lq         {lo[1]}, {fmt(lo[2],lo[3],lo[4])}'
            L[last]=f'{P[last][1]}sq         {lo[1]}, {fmt(s[2],s[3],s[4])}'
            break
    return '\n'.join(L)
