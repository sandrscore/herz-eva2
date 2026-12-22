rows=[('red','r',"赤　  %4d",'func_free_01F5D1D8',1000),('green','g',"緑　  %4d",'func_free_01F5D240',1000),('blue','b',"青　  %4d",'func_free_01F5D2A8',1000),('power','',"距離 %5d",'func_free_01F5D310',99999)]
steps=['    func_0014C6B0(win, "%(l)s", light_level(*value));\n','    editor = func_0014F398(100, 100);\n','    func_0014F5E8(editor, 0);\n','    func_0014F610(editor, %(m)d);\n','    func_0014F638(editor, light_level(%(V)s));\n','    func_0014F730(editor, (void (*)(int, void *))%(f)s, %(E)s);\n','    func_0014F758(editor);\n','    func_0014F500(editor);\n']
H=[];R=[]
out=[]
for (i,j) in [(0,8),(0,7),(0,6),(1,8),(1,7),(1,6),(2,6),(5,6),(4,6),(5,8),(2,8),(2,7)]:
  for vis in (0,1):
    h='';r=''
    for n,c,l,f,m in rows:
        ref='&current.'+c if c else '&power'
        d=dict(l=l,m=m,f=f,V='*value',E='edit')
        body=''.join(s%d for s in steps[i:j])
        ret = i<=1 and j<8
        need_e = i>=2
        h+='static inline %s edit_%s(%sfloat *value, LightEdit *edit)\n{\n%s%s%s}\n'%('int' if ret else 'void',n,'int win, ' if i==0 else ('int editor, ' if need_e else ''),'' if need_e else '    int editor;\n',body,'    return editor;\n' if ret else '')
        d2=dict(l=l,m=m,f=f,V='*('+ref+')',E='&edit')
        pre=''.join(s.replace('*value','*(%s)'%ref)%d2 for s in steps[:i]); 
        if vis==1 and i>=1: pre=pre.replace(steps[0].replace('*value','*(%s)'%ref)%d2,'    show_level(win, "%s", light_level(*(%s)));\n'%(l,ref))
        call='edit_%s(%s%s, &edit);\n'%(n,'win, ' if i==0 else ('editor, ' if need_e else ''),ref)
        r+=pre+('    editor = ' if ret else '    ')+call+''.join(steps[j:])%() +('    func_0014C760(win);\n' if n!='power' else '')
    out.append(('static inline void show_level(int win, const char *label, int value) { func_0014C6B0(win, label, value); }\n'+h,r))
# pair as single group via marker trick: emit joined
print(repr(out))
