#!/bin/bash
# full build check without a stale OK file; exit status reflects the result
cd /home/deck/eva2-decomp && rm -f build/eva2.ok && .venv/bin/ninja >/dev/null 2>&1; if [ -f build/eva2.ok ]; then echo "BUILD OK"; else echo "BUILD FAILED"; exit 1; fi
