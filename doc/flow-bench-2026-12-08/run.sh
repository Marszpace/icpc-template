#!/bin/bash
# Runs every family with both algorithms on seeds 1-3, one process each, 60 s limit, unlimited stack.
# Usage: ./run.sh <bench binary>    (output: family algo seed flow ms, or TIMEOUT / CRASH)
B=${1:-./bench}
for f in sparse dense layered matching grid closure timeline staircase gomoryhu deep; do
  for seed in 1 2 3; do
    for a in dinic pr; do
      out=$(ulimit -s unlimited; timeout 60 "$B" $f $a $seed 2>/dev/null); rc=$?
      if [ $rc -eq 124 ]; then out="- TIMEOUT"; elif [ $rc -ne 0 ]; then out="- CRASH($rc)"; fi
      echo "$f $a $seed $out"
    done
  done
done
