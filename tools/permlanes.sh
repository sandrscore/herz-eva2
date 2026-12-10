#!/bin/bash
# Run the permuter over a list of guarded functions in turn.
# usage: tools/permlanes.sh LISTFILE SECONDS   (each line: "src/FILE.c FUNC")
# Logs go to build/permlanes/FUNC.log, one summary line per function to build/permlanes/out.txt.
# A score of 0 is a lead only: confirm with tools/match.py and the full build (notes/BUILD.md).
cd "$(dirname "$0")/.."
mkdir -p build/permlanes
while read src fn; do
  [ -z "$fn" ] && continue
  rm -rf build/permuter/$fn
  .venv/bin/python tools/permute_setup.py $src $fn > /dev/null 2>&1 || { echo "$fn SETUPFAIL" >> build/permlanes/out.txt; continue; }
  sed -i '/^static inline/d; s/^\(func_[0-9A-F]*(.*);\)$/int \1/' build/permuter/$fn/base.c
  timeout $2 tools/permute.sh $fn -j2 --stop-on-zero > build/permlanes/$fn.log 2>&1
  best=$(tr '\r' '\n' < build/permlanes/$fn.log | grep -a "new best" | tail -1 | sed 's/\x1b\[[0-9;]*m//g')
  base=$(tr '\r' '\n' < build/permlanes/$fn.log | grep -a "base score" | head -1)
  echo "$fn | $base | $best" >> build/permlanes/out.txt
done < $1
