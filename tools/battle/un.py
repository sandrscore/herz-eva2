import re,sys
S='/tmp/claude-1000/s/614999242243/scratchpad/'
for a in sys.argv[1:]:
    try: o=open(f'{S}au/c/{a}.c').read()
    except Exception as e: print(a,'none'); continue
    o=o.replace('func_battle_01F','@').replace('(char *) ','').replace('D_battle_01F','D@')
    o='\n'.join(re.sub('    ',' ',l) for l in o.split('\n') if l.strip() and not re.match(r'^    (?!return)[\w ]+?[ *]+(temp|var)_\w+;$',l))
    print('// '+a); print(o)
