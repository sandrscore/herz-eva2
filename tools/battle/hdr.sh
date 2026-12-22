S=/tmp/claude-1000/s/614999242243/scratchpad; R=/home/deck/eva2-decomp; cd $S/au/w/battle; printf '#include "common.h"\n#include "btall.h"\n' > hdr.c
COMPILER_PATH=$R/tools/compilers/ee-gcc2.96/ee/bin $R/tools/compilers/ee-gcc2.96/bin/ee-gcc -S -O2 -G0 -I$S/au -I$R/build/esc/include -I$R/build/esc/src hdr.c -o hdr.s 2>&1 | grep -v warning | head -${1:-20}
