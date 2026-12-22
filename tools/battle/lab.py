"""lab: compile an overlay unit text in isolation and diff one function against the original, aligned."""
import os,re,sys,subprocess,tempfile,difflib,shutil,struct
ROOT='/home/deck/eva2-decomp'; sys.path.insert(0,ROOT+'/tools'); os.chdir(ROOT)
import match as M
exec(open(ROOT+'/tools/sjis_src.py',encoding='utf-8').read().split('def main')[0])
def mirror(): subprocess.run([sys.executable,'tools/sjis_src.py','include','src','-o','build/esc'],check=True)
_ls=M.load_symbols
_c={}
def _load(o=None):
    if o not in _c:
        d={}
        for f in ('config/undefined_syms.txt','config/symbol_addrs.txt'):
            for m in re.finditer(r'^(\w+)\s*=\s*(0x[0-9A-Fa-f]+)',open(f).read(),re.M): d[m[1]]=int(m[2],16)
        d.update(_ls(o)); _c[o]=d
    return _c[o]
M.load_symbols=_load
SCR=os.path.dirname(os.path.abspath(__file__))
OBJD=ROOT+'/tools/bin/mips-ps2-decompals-objdump'
def dis(ws,addr):
    with tempfile.NamedTemporaryFile(dir=SCR) as t:
        t.write(struct.pack(f'<{len(ws)}I',*ws)); t.flush()
        o=subprocess.run([OBJD,'-D','-b','binary','-m','mips:5900','-EL','-M','no-aliases',f'--adjust-vma={addr:#x}',t.name],capture_output=True,text=True).stdout
    r=[]
    for l in o.splitlines():
        m=re.match(r'\s*[0-9a-f]+:\s+[0-9a-f]{8}\s+(.*)',l)
        if m: r.append(m[1].replace('\t',' '))
    return r
def compile_text(text,unit,obj,name='free',keep=None,extra=()):
    D=f'{ROOT}/tools/compilers/ee-gcc2.96'
    env={**os.environ,'COMPILER_PATH':D+'/ee/bin'}
    with tempfile.TemporaryDirectory(dir=SCR) as td:
        esc=ESC(text)
        open(f'{td}/{unit}.c','wb').write(esc)
        E=f'{ROOT}/build/esc'
        r=subprocess.run([D+'/bin/ee-gcc','-S','-O2','-G0','-DNON_MATCHING',*extra,f'-I{E}/src/prog/{name}',f'-I{E}/include',f'-I{E}/src',unit+'.c','-o',td+'/a.s'],cwd=td,env=env,capture_output=True,text=True,errors='replace')
        if r.returncode: raise SystemExit(r.stderr[-3000:]) if keep is None else RuntimeError(r.stderr[-1500:])
        if keep and keep!=1: shutil.copy(td+'/a.s',keep)
        subprocess.run([ROOT+'/.venv/bin/python',ROOT+'/tools/fix_sections.py',td+'/a.s',td+'/b.s'],check=True)
        r2=subprocess.run([D+'/bin/ee-gcc','-c','-O2','-G0',f'-Wa,-I{E}','-x','assembler',td+'/b.s','-o',obj],cwd=td,env=env,capture_output=True,text=True)
        if r2.returncode: raise RuntimeError(r2.stderr[-1500:])
        return r.stderr
ESC=escape
IMG=None
MISS=[]
def patch(func,obj,src,mine):
    global IMG
    if IMG is None: IMG=open(ROOT+'/build/prog/free.img','rb').read()
    MISS.clear()
    with open(obj,'rb') as f:
        e=M.ELFFile(f); st=e.get_section_by_name('.symtab'); s=next(x for x in st.iter_symbols() if x.name==func)
        off,size=s['st_value'],s['st_size']; td=e.get_section_by_name('.text').data(); ro=e.get_section_by_name('.rodata')
        if ro is None: return
        rd=ro.data(); hi=[]
        for r in e.get_section_by_name('.rel.text').iter_relocations():
            y=st.get_symbol(r['r_info_sym'])
            if not(y['st_info']['type']=='STT_SECTION' and e.get_section(y['st_shndx']).name=='.rodata'): continue
            o,k=r['r_offset'],r['r_info_type']; w=struct.unpack_from('<I',td,o)[0]
            if k==5: hi.append((o,w&0xffff))
            if k==6:
                if not hi: continue
                lo=(w&0xffff)-(0x10000 if w&0x8000 else 0); a=(hi[-1][1]<<16)+lo
                if a>=len(rd): continue
                z=rd[a:rd.index(0,a)] if 0 in rd[a:] else rd[a:]
                q=IMG.find(b'\0'+z+b'\0',0x20000) if z else -1
                if q<0 and len(z)>3:
                    q=IMG.find(z+b'\0',0x20000)-1
                    if q%4!=3: q=-1
                if q<0 or len(z)<1:
                    if off<=o<off+size: MISS.append(repr(z.decode('shift_jis','replace')))
                    continue
                v=0x1f00000+q+1
                if off<=o<off+size: mine[(o-off)//4]=(w&0xffff0000)|(v&0xffff)
                for h,_ in hi:
                    if off<=h<off+size: mine[(h-off)//4]=(struct.unpack_from('<I',td,h)[0]&0xffff0000)|((v+0x8000)>>16)
                HL=hi[-1]; hi=[HL]
def get(func,obj,src):
    cap=[]; ow,od=M.words,M.disasm
    M.words=lambda b:(cap.append(ow(b)),cap[-1])[1]; M.disasm=lambda w,a:str(w)
    import io,contextlib
    b=io.StringIO()
    try:
        with contextlib.redirect_stdout(b): M.match(src,func,'','',False,obj=obj,summary=True)
    finally: M.words,M.disasm=ow,od
    line=b.getvalue().splitlines()[0]
    patch(func,obj,src,cap[0])
    return line,cap[0],cap[1]
def norm(ls,addr):
    out=[]
    for i,l in enumerate(ls):
        m=re.match(r'(b\w+ .*?)(0x[0-9a-f]+)$',l)
        if m and not l.startswith('break'):
            t=int(m[2],16); out.append((m[1],(t-addr)//4))
        else: out.append((l,None))
    return out
def adiff(a,b,addr,full=False,ctx=2):
    A,B=norm(a,addr),norm(b,addr)
    sm=difflib.SequenceMatcher(None,[x[0] for x in A],[x[0] for x in B],autojunk=False)
    mp={}
    for t,i,i2,j,j2 in sm.get_opcodes():
        if t=='equal':
            for k in range(i2-i): mp[i+k]=j+k
    mp[len(A)]=len(B)
    sh=lambda x:x[0] if x[1] is None else f'{x[0]}{addr+4*x[1]&0xfffff:x}'
    rows=[];n=0
    for t,i,i2,j,j2 in sm.get_opcodes():
        if t=='equal':
            for k in range(i2-i):
                x,y=A[i+k],B[j+k]; bad=x[1] is not None and mp.get(x[1])!=y[1]
                # targets inside a changed hunk are only counted when the mapping disagrees
                n+=bad; rows.append(('*' if bad else ' ',i+k,sh(x),sh(y)))
        else:
            for k in range(max(i2-i,j2-j)):
                n+=1
                rows.append(('!',i+k if i+k<i2 else None,sh(A[i+k]) if i+k<i2 else '',sh(B[j+k]) if j+k<j2 else ''))
    lines=[]
    show=set()
    for q,r in enumerate(rows):
        if full or r[0]!=' ': show|=set(range(q-ctx,q+ctx+1))
    last=-1
    for q,r in enumerate(rows):
        if q in show:
            if last>=0 and q!=last+1: lines.append('   ..')
            last=q
            lines.append(f"{r[0]} {'' if r[1] is None else format(addr+4*r[1]&0xfffff,'x'):5} {r[2]:32}| {r[3]}")
    return n,lines
def long(f): return f'func_free_01F{f}' if re.fullmatch('[0-9A-F]{5}',f) else f
def run(unit,func,text=None,full=False,mx=45):
    src=f'{ROOT}/src/prog/free/{unit}.c'
    text=text or open(src,encoding='utf-8').read()
    with tempfile.NamedTemporaryFile(dir=SCR,suffix='.o') as o:
        w=compile_text(text,unit,o.name)
        for l in w.splitlines():
            if 'warning' in l and re.search('implicit|without a cast|int.*pointer|too (few|many)',l): print(l[:160])
        for f in func:
            line,mine,theirs=get(long(f),o.name,src)
            ad=int(re.search(r'@ (0x\w+)',line)[1],16)
            n,ls=adiff(dis(theirs,ad),dis(mine,ad),ad,full)
            print(line.split(' [')[0],'aligned',n)
            if MISS: print('  not in original:',*MISS[:8])
            if n or full or 'DIFF' in line: print('\n'.join(ls[:mx]))
def score(unit,func,text):
    src=f'{ROOT}/src/prog/free/{unit}.c'
    with tempfile.NamedTemporaryFile(dir=SCR,suffix='.o') as o:
        try: compile_text(text,unit,o.name,keep=1)
        except RuntimeError as e: return 9999,str(e)[-300:]
        line,mine,theirs=get(long(func),o.name,src)
        if line.startswith('MATCH'): return 0,line
        ad=int(re.search(r'@ (0x\w+)',line)[1],16)
        n,_=adiff(dis(theirs,ad),dis(mine,ad),ad)
        return n or 1,line
if __name__=='__main__':
    mirror(); a=sys.argv[1:]; full='-v' in a; mx=45
    for x in a:
        if re.fullmatch(r'-\d+',x): mx=int(x[1:])
    a=[x for x in a if not x.startswith('-')]
    run(a[0],a[1:],full=full,mx=mx)
