#!/usr/bin/env bash
# build the Canvas submission folder and zip from the repo
# usage: final_project/packaging/package.sh [PODEM_REPORT_PDF]
set -euo pipefail
repo="$(cd "$(dirname "$0")/../.." && pwd)"
pack="$repo/final_project/packaging"
out="$repo/final_project/results/submission"
name="Yuexin_Zhang_Final_Project"
podem_pdf="${1:-$repo/final_project/results/report/Yuexin_Zhang_PODEM_Report.pdf}"
p2_pdf="$repo/p2/results/Yuexin_Zhang_P2_submission.pdf"

rm -rf "$out"
mkdir -p "$out/$name"
dest="$out/$name"

# shared parser and circuit files, copied into one code folder
copy_p1() {
    mkdir -p "$1/p1/include" "$1/p1/src"
    cp "$repo/p1/include/circuit.hpp" "$1/p1/include/"
    cp "$repo/p1/src/circuit.cpp" "$1/p1/src/"
    for c in s27 s298f_2 s344f_2 s349f_2; do
        cp "$repo/p1/$c.txt" "$1/p1/"
    done
}

# deductive fault simulator source tree (no build output or results)
copy_p2() {
    mkdir -p "$1/p2"
    cp -r "$repo"/p2/{Makefile,README.md,include,src,tests,scripts} "$1/p2/"
}

# Deductive_FS: p1 + p2
copy_p1 "$dest/Deductive_FS"
copy_p2 "$dest/Deductive_FS"
cp "$pack/Deductive_FS.README.md" "$dest/Deductive_FS/README.md"

# PODEM: p1 + p2 + podem (keeps the ../p1 and ../p2 paths working)
copy_p1 "$dest/PODEM"
copy_p2 "$dest/PODEM"
mkdir -p "$dest/PODEM/podem"
cp -r "$repo"/final_project/{Makefile,include,src,tests,faults,scripts} "$dest/PODEM/podem/"
cp "$pack/PODEM.README.md" "$dest/PODEM/README.md"

# drop caches and stray build output
find "$dest" \( -name build -o -name __pycache__ \) -type d -prune -exec rm -rf {} +

# reports at the top level
for pdf in "$podem_pdf" "$p2_pdf"; do
    if [ -f "$pdf" ]; then cp "$pdf" "$dest/"; else echo "warning: missing $pdf" >&2; fi
done

# zip with python (no zip tool needed)
(cd "$out" && python3 -m zipfile -c "$name.zip" "$name")
echo "wrote $out/$name.zip"
