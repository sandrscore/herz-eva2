# al.py FILE k... : for 53648 variants (1-based k as fast.py prints; 0 = source): lengths, allocation, sched1 order
import sys,re,os,subprocess,math
R='/home/deck/eva2-decomp'; S='/tmp/claude-1000/s/614999242243/scratchpad/'; C=R+'/tools/compilers/ee-gcc2.96'
F='func_free_01F53648'
g=eval(open(S+'gg/'+sys.argv[1]).read())[0]; names=eval(open(S+'gg/'+sys.argv[1]+'n').read())
src=open(R+'/src/prog/free/fm3dctrl.c',encoding='utf-8').read()
def one(k):
    d=S+f'al/{sys.argv[1]}{k}'; os.makedirs(d+'/src',exist_ok=True)
    t=src if k==0 else src.replace(g[0],g[1][k-1]); open(d+'/src/fm3dctrl.c','w',encoding='utf-8').write(t)
    subprocess.run([R+'/.venv/bin/python',R+'/tools/sjis_src.py',d+'/src','-o',d+'/e'],cwd=d,capture_output=True)
    p=subprocess.run(['find',d+'/e','-name','fm3dctrl.c'],capture_output=True,text=True).stdout.split()
    f=p[0] if p else d+'/src/fm3dctrl.c'
    subprocess.run([C+'/bin/ee-gcc','-S','-O2','-G0','-DNON_MATCHING','-dS','-dl','-dg','-dR',f'-I{R}/build/esc/include',f'-I{R}/build/esc/src',f'-I{R}/build/esc/src/prog/free',f,'-o',d+'/a.s'],cwd=d,env=dict(os.environ,COMPILER_PATH=C+'/ee/bin'),capture_output=True)
    def sec(n):
        q=[x for x in os.listdir(d) if x.endswith(n)]; t=open(d+'/'+q[0],errors='replace').read(); i=t.index(';; Function '+F); j=t.find(';; Function ',i+20); return t[i:j if j>0 else None]
    l=sec('19.lreg'); gr=sec('20.greg'); i=gr.find(';; Register dispositions'); disp=dict(re.findall(r'(\d+) in (\d+)',gr[i:i+8000]))
    print('=====',k,names[k-1] if k else 'source')
    for m in re.finditer(r'^Register (\d+) used (\d+) times across (\d+) insns',l,re.M):
        if disp.get(m[1]) in ('55','56','57'): print('  reg',m[1],'f%d'%(int(disp[m[1]])-32),'refs',m[2],'len',m[3])
    # order of the loop's goal loads and subs before reload
    rt=sec('17.sched')if any(x.endswith('17.sched') for x in os.listdir(d)) else l
    for m in re.finditer(r'^\(insn[^ ]* (\d+) \d+ \d+ \(set \(reg[^ ]* (\d+)\)\s+(.*?)\) \d+ \{(\w+)\}',l,re.M|re.S):
        b=re.sub(r'\s+',' ',m[3])
        if m[4]=='movsf_internal1' and 'mem/s:SF' in b and ' 85)' in b or m[4]=='subsf3' and int(m[1])<235 or (m[4]=='addsi3_internal' and int(m[1])<235): print('   ',m[1],m[2],b[:95])
for k in map(int,sys.argv[2:]): one(k)
