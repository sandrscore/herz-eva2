S=/tmp/claude-1000/s/614999242243/scratchpad; P=/home/deck/eva2-decomp/.venv/bin/python
$P -W ignore $S/rs.py -t ${1:-5} | tail -2; $P $S/sw.py | tail -1; $P $S/vary.py -m ${2:-30} -t 4 | tail -1
