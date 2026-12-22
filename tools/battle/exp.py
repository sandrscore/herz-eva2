import sys; sys.path.insert(0,'/tmp/claude-1000/s/614999242243/scratchpad'); import lab
lab.mirror()
u='fmchmove'; t=open('src/prog/free/fmchmove.c',encoding='utf-8').read()
t=t.replace(t[t.rindex("#ifdef NON_MATCHING",0,t.index("int fmCharaMoveSync(int cid)\n{")):t.index("int fmCharaMoveSync(int cid)\n{")],"")
i=t.index("int fmCharaMoveSync(int cid)\n{"); j=t.index("\n}\n",i)+3; b=t[i:j]
L="    while (from = func_free_01F4D128(cid), fmCharaMoveCheck(cid)) {\n"
def show(name,nb):
    import subprocess,os
    d=lab.SCR+'/exp.s'
    try: lab.compile_text(t[:i]+nb+"\n#if 0\n"+"\n#endif\n",u,lab.SCR+'/exp.o',keep=d)
    except RuntimeError as e: print(name,'ERR',str(e)[-200:]); return
    s=open(d,errors='replace').read(); k=s.index('fmCharaMoveSync:'); x=[l for l in s[k:].splitlines() if l.strip()]
    q=[n for n,l in enumerate(x) if 'jal\tfmCharaMoveCheck' in l][0]
    print(name,'|',' ; '.join(l.strip() for l in x[q:q+9] if '.set' not in l))
show('base',b)
A="        if (func_free_01F4C2B8(cid) == 5 && env->move.state == MOVE_ORDER)\n            fm_chara_automove_task_level(cid);\n"
B="        if (env->move.state == MOVE_START || env->move.state == MOVE_CHANGE)\n            fm_chara_automove_task_level(cid);\n"
C=b[b.index("        if (cid == func_00159D20()) {"):b.index("    return func_free")-0].rsplit("    }\n",1)[0]
for n,x in(('noA',A),('noB',B),('noC',C)): assert x in b; show(n,b.replace(x,''))
show('noABC',b.replace(A,'').replace(B,'').replace(C,''))
show('simplecond',b.replace(L,"    while (fmCharaMoveCheck(cid)) {\n        from = 0;\n"))
show('ret0',b.replace("return func_free_01F30240(cid, __FUNCTION__)->result","return 5"))
show('x=v',b.replace("== 5 &&","> 5 &&"))
