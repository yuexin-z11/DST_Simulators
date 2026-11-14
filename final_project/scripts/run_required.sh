#!/usr/bin/env bash
# Run PODEM on the four required fault lists and save one result file per
# circuit under final_project/results/. Run from anywhere.
set -euo pipefail
here="$(cd "$(dirname "$0")/.." && pwd)"
mkdir -p "$here/results"
for c in s27 s298f_2 s344f_2 s349f_2; do
    "$here/build/podem" --faults "$here/faults/$c.faults" \
        --output "$here/results/${c}_podem.txt" "$here/../p1/$c.txt"
    echo "== $c"; cat "$here/results/${c}_podem.txt"
done
