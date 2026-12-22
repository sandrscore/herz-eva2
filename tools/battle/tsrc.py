# tsrc.py ADDR... : put hand_ADDR.t in place of the INCLUDE_ASM in the generated source and run match.py there
import sys,glob,re,subprocess
S='/tmp/claude-1000/s/614999242243/scratchpad/'
def test(a,text,f=None):
    n=f'func_battle_01{a[1:].upper()}'
    f=next(x for x in glob.glob('src/prog/battle/*.c') if re.search(rf'INCLUDE_ASM\([^\n]*{n}\);',open(x).read()))
    o=open(f).read()
    try:
        open(f,'w').write(re.sub(rf'INCLUDE_ASM\([^\n]*{n}\);',lambda m:text,o))
        r=subprocess.run(['.venv/bin/python','tools/match.py',f,n],capture_output=True,text=True)
        l=[x for x in r.stdout.split('\n') if n in x or 'error' in x.lower()] or [chr(10).join(x for x in r.stderr.split(chr(10)) if 'warning' not in x and 'In func' not in x)[-600:]]
        return f,l[0][:120],r.stdout
    finally: open(f,'w').write(o)
if __name__=='__main__':
    for a in sys.argv[1:]:
        f,l,out=test(a,open(S+f'hand_{a}.t').read()); print(a,f.split('/')[-1],l)
        if not l.startswith('MATCH'): print('\n'.join(x[:90] for x in out.split('\n') if x.startswith('!!'))[:900])
