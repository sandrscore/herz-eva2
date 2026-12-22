"""fast.py UNIT FUNC GROUPS REGEX : compile a reduced file per variant, keep those whose asm matches REGEX, score them fully"""
import sys,re,os,subprocess,tempfile,time
sys.path.insert(0,'/tmp/claude-1000/s/614999242243/scratchpad'); import lab
from concurrent.futures import ProcessPoolExecutor
u,f,gn,rx=sys.argv[1:5]; f=lab.long(f)
p=f'{lab.ROOT}/src/prog/free/{u}.c'; base=open(p,encoding='utf-8').read()
g=eval(open(lab.SCR+'/gg/'+gn).read()); old,new=g[0]
assert base.count(old)==1
a=base.index(old); pre=base[:a]
DEF=re.compile(r'^(?!static inline)((?:static |void |int |const |unsigned |float |char |short |[A-Z]\w+ )[^\n;=]*\))\n\{\n.*?^\}\n',re.M|re.S)
red=DEF.sub(lambda m:m[1]+';\n',pre)
red=re.sub(r'^#ifdef NON_MATCHING.*?\n','',red,flags=re.M) if 0 else red
D=f'{lab.ROOT}/tools/compilers/ee-gcc2.96'; E=f'{lab.ROOT}/build/esc'
def one(k):
    t=red+(old if k==0 else new[k-1])+'\n#endif\n'
    with tempfile.TemporaryDirectory(dir=lab.SCR) as td:
        open(f'{td}/{u}.c','wb').write(lab.ESC(t))
        r=subprocess.run([D+'/bin/ee-gcc','-S','-O2','-G0','-DNON_MATCHING',f'-I{E}/src/prog/free',f'-I{E}/include',f'-I{E}/src',u+'.c','-o',td+'/a.s'],cwd=td,env={**os.environ,'COMPILER_PATH':D+'/ee/bin'},capture_output=True,text=True,errors='replace')
        if r.returncode: return k,None,r.stderr[-300:]
        s=open(td+'/a.s',errors='replace').read()
    s=s[s.index('\n'+f+':'):]; s=s[:s.index('.end\t'+f)]
    n=len(re.findall(r'^\t[a-z]',s,re.M))
    return k,bool(re.search(rx,s)),(n,hash(re.sub(r'\$L\w+','L',s)))
def full(k):
    t=base.replace(old,new[k-1]) if k else base
    e=t.index(new[k-1] if k else old)+len(new[k-1] if k else old); t=t[:e]+'\n#endif\n'
    return lab.score(u,f,t)[0],k
if __name__=='__main__':
    lab.mirror(); T=time.time(); LIM=float(os.environ.get('LIM','55')); names=eval(open(lab.SCR+'/gg/'+gn+'n').read()) if os.path.exists(lab.SCR+'/gg/'+gn+'n') else None
    print('reduced to',len(red),'from',len(pre)); seen={}; done=0; bad=0; hits=[]
    from collections import Counter; c=Counter()
    with ProcessPoolExecutor(10) as ex:
        lo=int(os.environ.get('LO','0')); hi=int(os.environ.get('HI',len(new)+1))
        for k,ok,x in ex.map(one,range(lo,hi),chunksize=4):
            done+=1
            if ok is None: bad+=1; err=x; continue
            if x not in seen:
                seen[x]=k; c[x[0]]+=1
                if ok: hits.append(k)
            if time.time()-T>LIM: ex.shutdown(wait=False,cancel_futures=True); print('stopped at',k); break
        print(done,'done',bad,'failed',len(seen),'distinct outputs',len(hits),'pass the filter; %.0fs'%(time.time()-T))
        if bad: print(err)
        print('sizes',sorted(c.items()))
    with ProcessPoolExecutor(10) as ex:
        for n,k in sorted(ex.map(full,hits[:80]))[:14]: print(n,k,names[k-1] if names and k else '')
