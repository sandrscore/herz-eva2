S=/tmp/claude-1000/s/614999242243/scratchpad; cd /home/deck/eva2-decomp
python3 $S/gen.py && python3 $S/mkctx.py && python3 $S/mkall.py && .venv/bin/python $S/brk.py
