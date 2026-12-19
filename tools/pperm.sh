#!/bin/bash
# tools/pperm.sh SRC SECONDS FUNC...: run the permuter on each function in turn; print the best score
# and, for a zero, the changed source. Results stay in build/permuter/FUNC/output-*.
src=$1; secs=$2; shift 2
for f in "$@"; do
    .venv/bin/python tools/permute_setup.py "$src" "$f" > /dev/null 2>&1 || { echo "$f: setup failed"; continue; }
    timeout "$secs" tools/permute.sh "$f" -j6 --stop-on-zero > "build/permuter/$f/log" 2>&1
    best=$(ls -d build/permuter/$f/output-* 2>/dev/null | sed 's/.*output-//' | sort -n | head -1)
    echo "$f: best ${best:-none}"
done
