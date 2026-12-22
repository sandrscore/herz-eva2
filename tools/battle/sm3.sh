S=/tmp/claude-1000/s/614999242243/scratchpad
ls $S/hand_*.t | sed 's/.*hand_//;s/.t$//' | tr '\n' ' ' >> $S/skip.txt
cd /home/deck/eva2-decomp
.venv/bin/python $S/sm2.py $1 $2 0 > $S/lst; wc $S/lst; cut -c1-150 $S/lst | head -3
