"""auto.py [FROM-TO|FUNC...] : m2c draft -> compile -> compare; results in au/res.pkl, drafts in au/c/ADDR.c"""
import sys,os,re,glob,pickle,subprocess,tempfile,io,struct
R='/home/deck/eva2-decomp'; S='/tmp/claude-1000/s/614999242243/scratchpad/'
sys.path.insert(0,R+'/tools'); os.chdir(R)
import pasm,match
from pdraft import with_tables
from prog_split import Layout
from multiprocessing import Pool
from contextlib import redirect_stdout,redirect_stderr
match.disasm=lambda w,a:'%x'%(w>>26)
lay=Layout('battle'); F=pasm.functions('battle')
RO=''.join(open(p,encoding='utf-8').read() for p in sorted(glob.glob('build/prog/scan/battle/data/*.rodata.s')))
D=R+'/tools/compilers/ee-gcc2.96'
OUT=S+'au/c'; os.makedirs(OUT,exist_ok=True); W=S+'au/w'; os.makedirs(W+'/battle',exist_ok=True)
def lit(v):
    if v<0x1f64700 or v>=0x1f78f00 or v%8: return None
    raw=lay.raw[v-0x1f00000:]; e=raw.find(b'\0'); b=raw[:e]
    if e==0: return '""'
    try: s=b.decode('cp932')
    except: return None
    if len(b)<3 and not (s.isprintable() or s.strip()==''): return None
    if any(ord(c)<32 and c not in '\n\t\r\x1b\x01\x02\x03\x04\x05\x06\x16\x17\x0e\x0f' or ord(c)==127 for c in s): return None
    if len(b)<8 and sum(ord(c)<32 for c in s)>1 and not s.endswith('\n') and not any(ord(c)>255 for c in s): return None
    E={'\\':'\\\\','"':'\\"','\n':'\\n','\t':'\\t','\r':'\\r'}
    return '"'+''.join(E.get(c) or (c if ord(c)>=32 else '\\%03o'%ord(c)) for c in s)+'"'
sys.path.insert(0,R+'/tools/m2c'); sys.path.insert(0,S)
from prep import prep,nice
import post as post_mod
from post import post,fallback
import m2c.main as MM, contextlib
from m2c.arch_mips import MipseeArch as _A
_fa=_A.function_abi
def _abi(self,fn_sig,likely_regs,*,for_call):
    r=_fa(self,fn_sig,likely_regs,for_call=for_call)
    if for_call and fn_sig.params_known and not fn_sig.is_variadic: r.possible_slots.clear()
    return r
_A.function_abi=_abi
import m2c.translate as _T
_T.StackInfo.in_subroutine_arg_region=lambda self,loc: False
def m2c(sfile,extra=()):
    o=MM.parse_flags(['-t','mipsee-gcc-c','--globals','used','--knr','--comment-style','none','--context',S+'au/ctx.c',*extra,sfile])
    b=io.StringIO()
    with redirect_stdout(b),redirect_stderr(io.StringIO()): r=MM.run(o)
    return b.getvalue() if not r else None
def draft(a,extra=()):
    sym,text=F[a]; d=f'{W}/{a:x}.m.s'
    open(d,'w',encoding='utf-8').write(with_tables('battle',prep(text),RO))
    try: return m2c(d,extra)
    except BaseException as e: return None
    finally: os.remove(d)
TY={'s32':'int','u32':'unsigned int','s16':'short','u16':'unsigned short','s8':'char','u8':'unsigned char','f32':'float','s64':'long','u64':'unsigned long','f64':'double'}
def clean(o):
    o=re.sub(r'\b('+'|'.join(TY)+r')\b',lambda m:TY[m[1]],o)
    # M2C placeholders
    o=re.sub(r'^(static|extern) \?[^;]*;\n','',o,flags=re.M)
    o=re.sub(r'\(bitwise (\w+ ?\**)\) ?',r'BW(\1) ',o)
    o=re.sub(r'\((?:s|u|un)?128\) ?','',o); o=re.sub(r'\*\((?:s|u)128 \*\) ?&?','',o)
    o=re.sub(r'\(\? \(\*\)','(void (*)',o)
    o=re.sub(r'(^|[(,]) ?\? \*',r'\1void *',o,flags=re.M)
    o=re.sub(r'(^ *|[(,] ?)\?(?= \**\w)',r'\1int',o,flags=re.M)
    o=re.sub(r'(?<![\w.])(\d+\.\d+)f\b',lambda m:nice(m[1])+'f',o)
    o=re.sub(r'\(float\) (\(\(\([^;]*? \+ 0x8000\) & 0xFFFF\) - 0x8000\)) \* 3\.14159\d*f \* 0\.0000305\d*f',r'\1 * PI / 32768.0f',o)
    o=re.sub(r'\* 3\.14159\d*f \* 0\.0000305\d*f','* PI / 32768.0f',o); o=re.sub(r'\b3\.14159\d*f','PI',o)
    o=re.sub(r'\*\((?:unsigned )?(?:int|short|char|float) \*\)0x([0-9A-F]{6})\b',lambda m:'D_00'+m[1],o)
    o=re.sub(r'\b(sinf)\b','func_001B51E8',o)
    o=re.sub(r'^(extern|static) (?!inline)[^;{]*;(\s*/\*.*?\*/)?\n','',o,flags=re.M)
    def s_(m):
        l=lit(int(m[1],16)); return l if l else m[0]
    o=re.sub(r'&D_battle_([0-9A-F]{8})\b(?!\[)',s_,o)
    # arrays declared with [] : &D -> D
    o=re.sub(r'\*0x([0-9A-F]{6})\b',lambda m:'D_00'+m[1],o)
    o=re.sub(r'^( +)\? \(\*(\w+)\)\(',r'\1void (*\2)(',o,flags=re.M)
    o=re.sub(r'^( +)[\w ]*128 (\w+);',r'\1BtPos \2;',o,flags=re.M)
    o=re.sub(r'BW\((\w+ \*+)\) ?',r'(\1) ',o)
    LV=r'((?:\w+(?:->|\.))+\w+(?:\[\w+\])*|\w+)(?![\w(])'
    o=re.sub(r'BW\(([\w ]+)\) \(?:int|float\) (?=BW)','',o)
    o=re.sub(r'BW\(([\w ]+)\) '+LV,lambda m:f'*({m[1]} *)&{m[2]}',o)
    LH=r'([\w>.\-\[\]]+?)'
    o=re.sub(r'^( +)(\S+) = \((?:unsigned )?char\) \((?:\(unsigned char\) )?\2 ([|&^+-]) ([^()]+)\);',r'\1\2 \3= \4;',o,flags=re.M)
    o=re.sub(r'^( +)(\S+) = \(unsigned char\) \2 ([|&^+-]) ([^()]+);',r'\1\2 \3= \4;',o,flags=re.M)
    o=re.sub(r'^( +)(\S+) = \((?:unsigned )?short\) \((?:\(unsigned short\) )?\2 ([|&^+-]) ([^()]+)\);',r'\1\2 \3= \4;',o,flags=re.M)
    o=re.sub(r'&= 0x(DF|FE|FD|FB|F7|EF|BF|7F);',lambda m:f'&= ~0x{0xFF^int(m[1],16):X};',o)
    o=re.sub(r'^( +)(\S+) = \2 ([|&^+-]) ([^()]+);',r'\1\2 \3= \4;',o,flags=re.M)
    return o.strip()+'\n'
def frame(a):
    t=F[a][1]; m=re.search(r'addiu +\$sp, \$sp, -0x(\w+)',t)
    if not m: return 0
    sv=[int(x,16) for x in re.findall(r's[dqw](?:c1)? +\$(?:ra|s\d|fp|f2\d|f30), 0x(\w+)\(\$sp\)',t)]
    return min(sv+[int(m[1],16)])
PR=None
LZ=[]
def sploc(a,o):
    # stack buffers the drafter could not size
    global PR
    if PR is None and not o: o='x'
    if PR is None: PR={m[1]:[x.strip() for x in m[2].split(',')] for m in re.finditer(r'(\w+)\(([^()]*)\);',open(S+'au/ctx.c').read())}
    names=set(re.findall(r'(?<![\w>.])&?(?:unk)?(sp[0-9A-F]*)\b(?!\()',o))
    decl=set(re.findall(r'^    [\w ]+[ *](sp[0-9A-F]*)(?:\[\w+\])*;',o,re.M))
    und=sorted((int(n[2:] or '0',16),n) for n in names-decl)
    # an address-taken first slot with sibling slots is one buffer
    und+=[(int(n[2:] or '0',16),n) for n in decl if n not in names and 0]
    if not und: return o
    top=frame(a); allo=sorted({int(n[2:] or '0',16) for n in names|decl}|{top}); D=[]
    for off,n in und:
        size=min([x for x in allo if x>off] or [off+16])-off; ty=None
        nn=f'sp{off:X}'
        dd=re.search(rf'^    ([\w ]+?[ *]){nn}(\[\w+\])?;\n',o,re.M)
        if dd and n=='sp':
            # merge the scalar slots after it
            o=o.replace(dd[0],''); base=dd[1].strip(); u={'int':4,'float':4,'unsigned int':4,'short':2,'unsigned short':2,'char':1,'unsigned char':1}.get(base)
            if not u or dd[2]: D.append(dd[0].rstrip('\n')); o=re.sub(rf'(?<![\w>.&]){n}\b(?!\()',nn if dd[2] else '&'+nn,o); continue
            sl=[]
            for m in re.finditer(rf'^    {re.escape(base)} sp([0-9A-F]+);\n',o,re.M): sl.append(int(m[1],16))
            end=off+u
            stop=min([int(x,16) for x in re.findall(r'^    (?!'+re.escape(base)+r' sp)[\w ]+[ *]sp([0-9A-F]+)[;\[]',o,re.M) if int(x,16)>off]+[top])
            for q in sorted(sl):
                if q<stop: o=re.sub(rf'^    {re.escape(base)} sp{q:X};\n','',o,flags=re.M); o=re.sub(rf'&sp{q:X}\b',f'&@@[{(q-off)//u}]',o); o=re.sub(rf'(?<![\w>.])sp{q:X}\b',f'@@[{(q-off)//u}]',o)
            if stop-off>u:
                o=re.sub(rf'(?<![\w>.&]){nn}\b(?!\()',f'@@[0]',o); o=re.sub(rf'&{nn}\b','@@',o); o=re.sub(rf'(?<![\w>.&@]){n}\b(?!\()','@@',o)
                D.append(f'    {base} {nn}[{(stop-off)//u}];'); o=o.replace('@@',nn)
            else: D.append(f'    {base} {nn};'); o=re.sub(rf'(?<![\w>.&]){n}\b(?!\()','&'+nn,o)
            continue
        for m in re.finditer(r'\b(\w+)\(',o):
            d=1;i=m.end();args=['']
            while d and i<len(o):
                ch=o[i]
                if ch=='(':d+=1
                if ch==')':d-=1
                if ch==',' and d==1: args.append('')
                elif d: args[-1]+=ch
                i+=1
            for k,x in enumerate(args):
                if re.fullmatch(rf'(\([\w *()\[\]]+\) ?)?&?(unk)?{n}',x.strip()) and m[1] in PR and k<len(PR[m[1]]):
                    q=re.match(r'(?:const )?(?:struct )?([\w ]+?) ?\*',PR[m[1]][k])
                    if q and q[1]!='void': ty=ty or q[1]
                    if 'sceVu0FMATRIX' in PR[m[1]][k]: ty='sceVu0FMATRIX'
                    elif 'sceVu0FVECTOR' in PR[m[1]][k]: ty='sceVu0FVECTOR'
        nn=f'sp{off:X}'; 
        o=re.sub(rf'&unk{n}\b(?!\()|(?<![\w>.&]){n}\b(?!\()','@@',o); 
        if ty in('sceVu0FMATRIX','sceVu0FVECTOR'): D.append(f'    {ty} {nn};'); o=o.replace('@@',nn)
        elif ty and ty[0]=='B': D.append(f'    {ty} {nn};' if ty=='BtPos' and size<32 else f'    {ty} {nn}[1];'); LZ.append((ty,size)); o=o.replace('@@','&'+nn if ty=='BtPos' and size<32 else nn)
        else:
            z={'int':4,'float':4,'unsigned int':4,'short':2,'unsigned short':2}.get(ty,1); ty=ty if z>1 or ty in('unsigned char',) else 'char'
            D.append(f'    {ty} {nn}[{max(1,size//z)}];'); o=o.replace('@@',nn)
    return re.sub(r'\)\n\{\n',lambda m:m[0]+'\n'.join(D)+'\n',o,count=1)
SSZ=None
KR=set()
def callargs(o,st=0):
    """yield (name, open paren index, [(start,end) of each argument], close index)"""
    for m in re.finditer(r'(?<![\w>.])(\w+)\(',o):
        if m[1] in('if','while','for','switch','return','sizeof','M2C_ERROR'): continue
        d=1;i=m.end();A=[i];E=[];q=False
        while d and i<len(o):
            ch=o[i]
            if ch=='"' and o[i-1]!='\\': q=not q
            elif not q:
                if ch in '([': d+=1
                elif ch in ')]': d-=1
                elif ch==',' and d==1: E.append(i); A.append(i+1)
            i+=1
        E.append(i-1); yield m[1],m.end(),list(zip(A,E)),i-1
def trim(o):
    """drop trailing arguments the caller never sets"""
    if PR is None: sploc(0,'')
    for _ in range(200):
        for n,b,A,e in callargs(o):
            if n in PR and '...' not in PR[n] and len(PR[n])>=len(A) and n not in KR: continue
            k=[j for j,(x,y) in enumerate(A) if o[x:y].strip().startswith('M2C_ERROR(/* Read from unset')]
            if k:
                x=k[0]
                if all('Read from unset' in o[p:q] for p,q in A[x:]):
                    o=o[:A[x][0]-(1 if x else 0)]+o[e:]; break
        else: return o
    return o
def merge(o):
    o=merge0(o)
    for m in re.finditer(r'^    BtPos sp([0-9A-F]*);$',o,re.M):
        n=int(m[1] or '0',16)
        for d,f in((8,'z'),(12,'w'),(4,'y')):
            k=f'{n+d:X}'
            if re.search(rf'^    char sp{k}\[\d+\];\n',o,re.M) or f'unksp{k}' in o:
                o=re.sub(rf'^    char sp{k}\[\d+\];\n','',o,flags=re.M); o=re.sub(rf'\bunksp{k}\b',f'sp{m[1]}.{f}',o)
    i=o.find('{\n'); j=o.find('\n\n',i)
    if i>0 and j>0:
        L=o[i+2:j].split('\n'); N=set(); K=[]
        for l in L:
            q=re.match(r'    .*?\b(sp[0-9A-F]*)(\[\d+\])?;$',l)
            if q and q[1] in N: continue
            if q: N.add(q[1])
            K.append(l)
        o=o[:i+2]+'\n'.join(K)+o[j:]
    return o
def merge0(o):
    o=re.sub(r'^    int (sp[0-9A-F]+)\[1\];\n(?=(?:.*\n)*?    [\w ]+[ *]\1(?:\[\w+\])?;\n)','',o,flags=re.M)
    """neighbouring stack locals that belong to a structure passed by address"""
    global SSZ,PR
    if SSZ is None:
        if post_mod.ST is None: post_mod.load()
        SSZ=dict(post_mod.SZ); SSZ['Event']=0x80; SSZ['BtPos']=16
    if PR is None: sploc(0,'')
    o=re.sub(r'^    [^\n;=]*\(\*+(sp[0-9A-F]*)\)\(.*\);$',r'    void *\1;',o,flags=re.M)
    for _ in range(8):
        D={int(m[3] or '0',16):(m[1].strip(),m[4],m[0]) for m in re.finditer(r'^    ([\w ]+?[ *]+)(sp([0-9A-F]*))(\[\w+\])?;\n',o,re.M)}
        hit=None
        for n,b,A,e in callargs(o):
            for k,(x,y) in enumerate(A):
                q=re.fullmatch(r'\s*(?:\([\w *]+\) ?)?&?sp([0-9A-F]*)',o[x:y])
                if not q or n not in PR or k>=len(PR[n]): continue
                t=re.match(r'(?:const )?(?:struct )?(\w+) ?\*',PR[n][k]); off=int(q[1] or '0',16)
                if not t or t[1] not in SSZ or t[1] in post_mod.SCAL or off not in D or D[off][0]==t[1]: continue
                z=SSZ[t[1]]; ins=[w for w in D if off<w<off+z]
                if z<8 or (not ins and t[1] not in('Event','BtUlist')) or any(D[w][0].endswith('Pos') for w in ins): continue
                if t[1] not in('Event','BtUlist') and D[off][1] and int(D[off][1][1:-1],0)*post_mod.SZ.get(D[off][0],1)>=z and not ins: continue
                hit=(off,t[1],z,ins); break
            if hit: break
        if not hit:
            for n,b,A,e in callargs(o):
                for k,(x,y) in enumerate(A):
                    q=re.fullmatch(r'\s*(?:\([\w *]+\) ?)?&sp([0-9A-F]*)',o[x:y])
                    if not q: continue
                    off=int(q[1] or '0',16)
                    if off not in D or D[off][1] or D[off][0] not in post_mod.SCAL|{'void *'} : continue
                    ins=[]; w=off+post_mod.SZ.get(D[off][0],4)
                    while w in D and not D[w][1] and (D[w][0] in post_mod.SCAL or D[w][0].endswith('*')) and not re.search(rf'&sp{w:X}\b',o): ins.append(w); w+=post_mod.SZ.get(D[w][0],4)
                    if not ins or any(len(re.findall(rf'(?<![\w>.])sp{w:X}\b',o))!=2 for w in ins): continue
                    for w in [off]+ins: o=o.replace(D[w][2],'',1)
                    fl=' '.join(f'{D[w][0]}{"" if D[w][0][-1]=="*" else " "}x{w-off:X};' for w in [off]+ins)
                    for w in ins: o=re.sub(rf'(?<![\w>.])sp{w:X}\b(?!\()',f'@@.x{w-off:X}',o)
                    for v in ([f'sp{off:X}']+(['sp'] if off==0 else [])):
                        o=re.sub(rf'(?<![\w>.])&{v}\b(?!\()','&@@',o); o=re.sub(rf'(?<![\w>.&]){v}\b(?!\()','@@.x0',o)
                    o=re.sub(r'\)\n\{\n',lambda m:m[0]+f'    struct {{ {fl} }} @@;\n',o,count=1).replace('@@',f'sp{off:X}')
                    return o
            return o
        off,t,z,ins=hit
        for w in [off]+ins: o=o.replace(D[w][2],'',1)
        F=post_mod.ST.get(t,{})
        PX={0:'x',4:'y',8:'z',12:'w'}
        for w in sorted(ins,reverse=True):
            nm=f'sp{w:X}'; ty=D[w][0]; k=w-off
            fld=PX.get(k) if t=='BtPos' else f'x{k:X}' if f'x{k:X}' in F else None
            if fld is None: r_=f'*({ty} *) ((char *) &@@ + 0x{k:X})'
            else:
                ft='float' if t=='BtPos' else F[fld][0]
                r_=f'@@.{fld}' if ft==ty or {ft,ty}<={'int','unsigned int'} else f'*({ty} *) &@@.{fld}'
            o=re.sub(rf'(?<![\w>.]){nm}\b(?!\()',lambda m:r_,o)
        n0=f'sp{off:X}'; old=D[off]
        alt=['sp'] if off==0 else []
        first='x' if t=='BtPos' else 'x0'
        for v in [n0]+alt:
            if old[1]: o=re.sub(rf'(?<![\w>.])&?{v}\b(?![\[(])','&@@',o); o=re.sub(rf'(?<![\w>.]){v}\[(\w+)\]',rf'(({old[0]} *) &@@)[\1]',o)
            else:
                o=re.sub(rf'(?<![\w>.])&{v}\b(?!\()','&@@',o)
                o=re.sub(rf'(?<![\w>.&]){v}\b(?!\()',f'@@.{first}' if (t=='BtPos' or 'x0' in F) else f'*({old[0]} *) &@@',o)
        o=re.sub(r'\([\w *]+\) ?&@@(?!\.)','&@@',o) if 0 else o
        o=re.sub(r'\)\n\{\n',lambda m:m[0]+f'    {t} @@;\n',o,count=1).replace('@@',f'sp{off:X}')
    return o
HDR='#include "common.h"\n#include "btall.h"\n'
FIX=compile(open(R+'/tools/fix_sections.py').read(),'fix_sections.py','exec')
_rec=[]; _ow=match.words
def _words(b):
    w=_ow(b); _rec.append(w); return w
match.words=_words
def _lev(a,b):
    """bit-parallel edit distance"""
    if not a or not b: return len(a)+len(b)
    m=len(a); P={}
    for i,x in enumerate(a): P[x]=P.get(x,0)|1<<i
    M=(1<<m)-1; pv=M; mv=0; d=m; top=1<<(m-1)
    for y in b:
        e=P.get(y,0); xv=e|mv; xh=(((e&pv)+pv)^pv)|e; ph=(mv|~(xh|pv))&M; mh=pv&xh
        if ph&top: d+=1
        elif mh&top: d-=1
        ph=((ph<<1)|1)&M; mh=(mh<<1)&M; pv=(mh|~(xv|ph))&M; mv=ph&xv
    return d
def _tok(w):
    o=w>>26
    if o==0: k=w&0x3f
    elif o in(0x11,0x1c,0x12): k=w&0x3f|(w>>21&31)<<6
    elif o==1: k=w>>16&31
    else: k=0
    f=w&0xffff0000 if o in(1,4,5,6,7,0x14,0x15,0x16,0x17,0x0f) or o==0x11 and (w>>21&31)==8 else w
    return (o,k),f
def edist():
    if len(_rec)<2: return 9999
    x=[_tok(w) for w in _rec[-2]]; y=[_tok(w) for w in _rec[-1]]
    return max(1,2*_lev([t[0] for t in x],[t[0] for t in y])+_lev([t[1] for t in x],[t[1] for t in y]))
def score(r): return 0 if r[0][:5]=='MATCH' else (r[3] if len(r)>3 else r[1]) if r[0] in('DIFF','SHAPE') else 9999
def comp(a,body,tag=''):
    n=f'{W}/battle/{a:x}{tag}'; 
    f0=F[a][0]; s=f'#define {f0} {f0}_hdr\n'+HDR+f'#undef {f0}\n'+body
    out=[]
    for ch in s:
        if ord(ch)<128: out.append(ch)
        else: out.append(''.join('\\%03o'%b for b in ch.encode('cp932','replace')))
    open(n+'.c','w').write(''.join(out))
    env=dict(os.environ,COMPILER_PATH=D+'/ee/bin'); I=['-I'+S+'au','-I'+R+'/build/esc/include','-I'+R+'/build/esc/src','-I'+R+'/build/esc/src/prog/battle']
    r=subprocess.run([D+'/bin/ee-gcc','-S','-O2','-G0',*I,n+'.c','-o',n+'.s'],capture_output=True,text=True,env=env,cwd=W+'/battle')
    if r.returncode: 
        cl(n); return ('CERR',[l for l in r.stderr.splitlines() if re.search(r'\.c:\d+: (?!warning)',l)][:4])
    av=sys.argv; sys.argv=['x',n+'.s',n+'.f.s']
    try: exec(FIX,{'__name__':'__main__'})
    except SystemExit: pass
    finally: sys.argv=av
    r=subprocess.run([D+'/bin/ee-gcc','-c','-O2','-G0','-x','assembler',n+'.f.s','-o',n+'.o'],capture_output=True,text=True,env=env)
    b=io.StringIO(); warn=''; _rec.clear()
    try:
        with redirect_stdout(b),redirect_stderr(io.StringIO()): st=match.match(R+'/src/prog/battle/x.c',F[a][0],'ee-gcc2.96','-O2 -G0',False,obj=n+'.o',summary=True)
    except SystemExit as e: cl(n); return ('ERR',str(e))
    cl(n); m=re.search(r'diff=(\d+) fuzzy=(\d+)',b.getvalue())
    return (st,int(m[1]),int(m[2])) if st[:5]=='MATCH' else (st,int(m[1]),int(m[2]),edist())
def cl(n):
    for x in ('.c','.s','.f.s','.o'):
        try: os.remove(n+x)
        except: pass
def variants(a,o):
    yield '',o
    if 'goto' in o or 1:
        pass
def one(a):
    f=f'{OUT}/{a:x}.c'
    o=draft(a)
    if o is None: return a,('M2C',),None,[]
    X=[]
    for m in re.finditer(r'^typedef struct (\w+) \{\n(.*?)^\} \1;\n',o,re.M|re.S):
        X+=[(m[1],int(q[1],16),q[2],q[3] or '') for q in re.finditer(r'/\* 0x(\w+) \*/ ([^;]*?)unk\w+(\[[^;]*\])?;',m[2])]
    EXTRA=X
    o=re.sub(r'^typedef struct (\w+) \{\n(.*?)^\} \1;\n','',o,flags=re.M|re.S)
    LZ.clear(); o=merge(sploc(a,trim(clean(o))))
    X+=[(n,-1,str(z),'') for n,z in LZ]
    u=[int(x) for x in re.findall(r'unset register \$a(\d)',o)]
    if u: open(f,'w').write(o); return a,('UNSET',max(u)),o,X
    # float arguments handed through from the caller
    q=sorted(set(re.findall(r'Read from unset register \$f(1[2-9])',o)))
    if q and re.search(r'^\w.*\(.*\)\n\{',o,re.M):
        for k in range(12,int(q[-1])+1): o=o.replace(f'M2C_ERROR(/* Read from unset register $f{k} */)',f'g{k-12}')
        h=re.search(r'^(\w.*\()(.*)\)\n\{',o,re.M); a0='' if h[2]=='void' else h[2]
        if 'float' not in a0: o=o.replace(h[0],h[1]+', '.join([x for x in [a0]+[f'float g{k}' for k in range(int(q[-1])-11)] if x])+')\n{',1)
    if 'M2C_ERROR' in o: open(f,'w').write(o); return a,('M2CERR',),o,X
    post_mod.ASM[0]=prep(F[a][1]); q=post(o); r=comp(a,q)
    if r[0][:5]!='MATCH':
        r0=comp(a,o)
        if r0[0][:5]=='MATCH' or r[0]=='CERR' and r0[0]!='CERR': q,r=o,r0
    import sw
    if r[0]!='CERR' and r[0][:5]!='MATCH' and re.search(r'goto|switch|case|&&|\|\|',q):
        sc=score
        for d in range(3):
            imp=False
            for n in sw.candidates(q):
                r2=comp(a,n)
                if sc(r2)<sc(r): q2,r=n,r2; imp=True
                if sc(r)==0: break
            if not imp: break
            q=q2
            if sc(r)==0: break
    if r[0]=='CERR' and 'unk' in q:
        q2=fallback(q,prep(F[a][1])); r2=comp(a,q2)
        q,r=q2,r2
    o=q; open(f,'w').write(o)
    return a,r,o,X
if __name__=='__main__':
    sel=[]
    for x in [y for y in sys.argv[1:] if y[0]!='-']:
        lo,_,hi=x.partition('-'); lo=int(lo,16); hi=int(hi,16) if hi else lo+1; sel+=[a for a in F if lo<=a<hi]
    sel=sel or list(F)
    res=pickle.load(open(S+'au/res.pkl','rb')) if os.path.exists(S+'au/res.pkl') else {}
    if '-r' in sys.argv: sel=[a for a in sel if a not in res or not res[a][0][0].startswith('MATCH')]
    m2cwarm=draft(sel[0])
    os.makedirs(W,exist_ok=True)
    XS={}; LS={}
    with Pool(12,maxtasksperchild=1) as p:
        for a,r,o,x in p.imap_unordered(one,sel,1):
            res[a]=(r,o)
            for n,k,t,ar in x:
                if k==-1: LS[n]=min(LS.get(n,1<<20),int(t)); continue
                XS.setdefault((n,k),[]).append((t.strip(),ar))
    pickle.dump(res,open(S+'au/res.pkl','wb'))
    import collections,json
    U=json.load(open(S+'unset.json')) if os.path.exists(S+'unset.json') else {}
    OWN=json.load(open(S+'own.json')); CAP=json.load(open(S+'cap.json')) if os.path.exists(S+'cap.json') else {}
    MW=json.load(open(S+'mw.json')) if os.path.exists(S+'mw.json') else {}
    def calls(t):
        for q in re.finditer(r'(?<![\w>.])(\w+)\(',t):
            d=1;i=q.end();A=['']
            while d and i<len(t):
                ch=t[i]; d+=(ch=='(')-(ch==')')
                if ch==',' and d==1: A.append('')
                elif d: A[-1]+=ch
                i+=1
            yield q[1],[x for x in A if x.strip()]
    seen={}
    for a in res:
        if not res[a][1] : continue
        b=res[a][1]; b=b[b.find('{'):]
        for f,A in calls(b): seen.setdefault(f,[]).append(len(A))
        if a not in sel or res[a][0][0]!='UNSET': continue
        me=F[a][0]
        for f,A in calls(b):
            for k,x in enumerate(A):
                if 'unset register $a' in x and x.count('(')<=2:
                    if f in OWN and k>OWN[f] or 'battle' not in f: CAP[f]=min(CAP.get(f,9),k-1)
                    else:
                        r_=int(re.search(r'\$a(\d)',x)[1]); U[me]=max(U.get(me,-1),r_)
    for a in sel:
        if res[a][0][0]!='CERR': continue
        for l in res[a][0][1]:
            m=re.search(r"too many arguments to function `(\w+)'",l)
            if m:
                n=min(seen.get(m[1],[0]))
                n=max(seen.get(m[1],[0]))
                if 0: U[m[1]]=max(U.get(m[1],-1),n-1)
                else: pass
    L0=json.load(open(S+'lsz.json')) if os.path.exists(S+'lsz.json') else {}
    for n,z in LS.items(): L0[n]=min(z,L0.get(n,1<<20))
    json.dump(L0,open(S+'lsz.json','w'))
    json.dump(CAP,open(S+'cap.json','w')); json.dump(MW,open(S+'mw.json','w'))
    json.dump(U,open(S+'unset.json','w'))
    c=collections.Counter(res[a][0][0] for a in sel); print(c, 'total match',sum(r[0][0].startswith('MATCH') for r in res.values())); print('close',sum(1 for a in sel if res[a][0][0] in('DIFF','SHAPE') and res[a][0][1]<=4))
