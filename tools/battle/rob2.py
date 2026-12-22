import sys
sys.argv=['x','dbgmenu','func_free_01F226C0']
exec(open('/tmp/claude-1000/s/614999242243/scratchpad/rob.py').read().split("if __name__")[0])
if __name__=='__main__':
    lab.mirror()
    with ProcessPoolExecutor(8) as p: r=list(p.map(one,range(120)))
    ks=[k for k,s in r if s[0]==0]; print(ks)
    if ks:
        k=ks[0]; open('/home/deck/eva2-decomp/src/prog/free/dbgmenu.c','w',encoding='utf-8').write(''.join(f'struct pad_{"x"*(k%9)}_{i};\n' for i in range(k))+src)
