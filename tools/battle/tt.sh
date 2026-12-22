S=/tmp/claude-1000/s/614999242243/scratchpad; bash $S/t.sh $1 > $S/o; cat $S/o; L=$(tail -1 $S/o | sed 's/.*left *//'); [ -n "$L" ] && bash $S/dd.sh $L | cut -c1-${2:-700}
