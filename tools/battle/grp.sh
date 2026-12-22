#!/bin/bash
# grp.sh UNIT FUNC NAME FROM TO REGEX N : group variants by lines of ours matching REGEX
S=/tmp/claude-1000/s/614999242243/scratchpad; cd /home/deck/eva2-decomp
seq 1 $5 | xargs -P 4 -I{} bash -c "echo \"\$(timeout 14 .venv/bin/python $S/vd.py $1 $2 $S/gg/$3 {} 900 2>/dev/null | cut -c40-90 | grep -E '$4' | tr -s ' ' | head -${6:-8} | tr '\n' ';') #{}\"" | sort | awk -F'#' '{if($1!=p){printf "\n%s #%s",$1,$2;p=$1}else printf ",%s",$2}' | cut -c1-280; echo
