#!/bin/bash
# full build check without stale OK files; exit status reflects the result
cd /home/deck/eva2-decomp && rm -f build/eva2.ok build/prog/*.ok && .venv/bin/ninja >build/ninja.log 2>&1 && [ -f build/eva2.ok ] \
    && echo "BUILD OK (eva2$(cd build/prog 2>/dev/null && printf ' %s' *.ok | sed 's/\.ok//g; s/ \*//'))" || { echo "BUILD FAILED (build/ninja.log)"; exit 1; }
