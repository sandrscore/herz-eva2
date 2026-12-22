"""rtl.py DUMPFILE FUNC : print the function's part"""
import sys,re
t=open(sys.argv[1],errors='replace').read(); f=sys.argv[2]; f=f'func_free_01F{f}' if re.fullmatch('[0-9A-F]{5}',f) else f
p=t.index(f';; Function {f}'); q=t.find(';; Function ',p+5); print(t[p:q if q>0 else None])
