import sys
for x in sys.argv[1:]:
    u,f=x.split(':'); f=f if len(f)!=5 else "func_free_01F"+f
    p=f'src/prog/free/{u}.c'; t=open(p,encoding='utf-8').read()
    a=f'#else\nINCLUDE_ASM("asm/prog/free/nonmatchings/{u}", {f});\n#endif\n'
    j=t.index(a); i=t.rindex('#ifdef NON_MATCHING',0,j); e=t.index('\n',i)+1
    t=t[:i]+t[e:j]+t[j+len(a):]; open(p,'w',encoding='utf-8').write(t); print('ok',f)
