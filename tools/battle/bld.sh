cd /home/deck/eva2-decomp; .venv/bin/ninja > build/ninja.log 2>&1; grep -n "undefined ref\|FAILED\|undeclared\|parse error" build/ninja.log | head
.venv/bin/python tools/pcheck.py free | tail -${1:-1}
