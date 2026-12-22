"""prio.py UNIT FUNC [GROUPSFILE i,j,..] : global allocation order with priorities for a (variant of a) draft"""
import sys,re,subprocess,os,math
S='/tmp/claude-1000/s/614999242243/scratchpad/'; R='/home/deck/eva2-decomp/'
u,fn=sys.argv[1:3]
if not fn.startswith(('f_','func','fm','fv','free','_')): fn='func_free_01F'+fn
t=open(R+'src/prog/free/%s.c'%u,encoding='utf-8').read()
if len(sys.argv)>3:
    G=eval(open(sys.argv[3]).read())
    for (o,a),i in zip(G,map(int,sys.argv[4].split(','))):
        if i: assert o in t; t=t.replace(o,a[i-1])
sys.path.insert(0,S); import lab, tempfile
if fn.startswith('func_free_01F') is False: fn=lab.long(fn)
d=tempfile.mkdtemp(dir=S)
src=lab.ESC(t); open(d+'/%s.c'%u,'wb').write(src)
C=R+'tools/compilers/ee-gcc2.96/'
subprocess.run([C+'bin/ee-gcc','-S','-O2','-G0','-DNON_MATCHING','-da','-I'+R+'build/esc/src/prog/free','-I'+R+'build/esc/include','-I'+R+'build/esc/src',u+'.c','-o','a.s'],cwd=d,env=dict(os.environ,COMPILER_PATH=C+'ee/bin'),capture_output=True)
import glob,shutil
def part(ext):
    x=open(glob.glob(d+'/*.'+ext)[0],errors='replace').read()
    m=re.search(r'^;; Function '+fn+r'\b.*?(?=^;; Function |\Z)',x,re.S|re.M); return m[0]
l,g=part('lreg'),part('greg')
info={}
for m in re.finditer(r'^Register (\d+) used (\d+) times across (\d+) insns(.*)$',l,re.M):
    info[int(m[1])]=(int(m[2]),int(m[3]),m[4])
disp=dict((int(a),int(b)) for a,b in re.findall(r'(\d+) in (\d+)',g[g.index('dispositions'):].split('Hard regs')[0]))
N='zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp s8 ra'.split()
order=[int(x.split('(')[0].split('+')[0]) for x in re.search(r'regs to allocate:(.*)',g)[1].split()]
for r in order:
    n,k,z=info.get(r,(0,1,''))
    print(r,N[disp[r]] if disp.get(r,99)<32 else disp.get(r),'refs',n,'live',k,'prio %.4f'%((math.floor(math.log2(n)) if n else 0)*n/k),z.split(';')[1:3])
print('local:',' '.join('%d:%s'%(r,N[disp[r]] if disp[r]<32 else disp[r]) for r in sorted(disp) if r not in order and disp[r]>15 and disp[r]<24))
shutil.rmtree(d)
