#!/bin/bash
# dump.sh UNIT OUTDIR : all RTL dumps
R=/home/deck/eva2-decomp; mkdir -p $2; cp $R/build/esc/src/prog/free/$1.c $2/; cd $2
COMPILER_PATH=$R/tools/compilers/ee-gcc2.96/ee/bin $R/tools/compilers/ee-gcc2.96/bin/ee-gcc -S -O2 -G0 -DNON_MATCHING -da -I$R/build/esc/src/prog/free -I$R/build/esc/include -I$R/build/esc/src $1.c -o a.s 2>/dev/null; ls
