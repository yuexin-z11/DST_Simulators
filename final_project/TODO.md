# Final project status: PODEM

Due **Dec 3, 2026** on Canvas, plus a live demo where faults (and possibly new circuits) are given on the day.

## Done

- [x] **Steps 1-11: PODEM implementation.** Five-valued logic (`src/logic5.cpp`), `Podem` class (`src/podem.cpp`: structure, `imply`, D-frontier, `objective`, `backtrace`, `search`, `generate`, `verify_test`), CLI (`src/main.cpp`) and tests (`tests/test_podem.cpp`: logic5 rows, small circuits + a redundant fault, s27 brute force over 128 vectors).
- [x] **Required runs.** `make -C final_project required`: all 32 faults detected; every vector verified by the P2 `fault_simulator` CLI with X = 0 and X = 1.
- [x] **Hand check.** s27 16/0 -> `X0X10X0` and 10/1 -> `X00XXX0` derived by hand, both match PODEM (written up in the report, Section 2).
- [x] **Every fault, all four circuits.** 1,201 of 1,202 detected and verified; s349f_2 net 179 s-a-1 is undetectable (net 179 is constant 1, confirmed over all 2^24 vectors).
- [x] **Report + appendix.** `results/report/Yuexin_Zhang_PODEM_Report.docx` and `.pdf` (9 pages, Times New Roman like the P2 report, your own screenshots).
- [x] **Canvas zip.** `packaging/package.sh` -> `results/submission/Yuexin_Zhang_Final_Project.zip`. Tested from a fresh unzip: both folders build, all checks pass, 32/32 verified.

## Left for you

- [x] **Report reviewed** against the brief and the sample sheet; zip rebuilt and tested from a fresh unzip.
- [ ] **Upload** `results/submission/Yuexin_Zhang_Final_Project.zip` to Canvas by Dec 3 (after any report edit: export the PDF, then `./final_project/packaging/package.sh`).
- [ ] **Demo prep.** Practise: build both tools from the unzipped folder, run PODEM on a fault you are given, verify the vector with `fault_simulator`, and explain an UNDETECTABLE result (s349f_2 179/1 is a ready example).

## Required faults

| Circuit | Faults (net s-a-v) |
| --- | --- |
| s27 | 16/0, 10/1, 12/0, 18/1, 17/1, 13/0, 6/1, 11/0 |
| s298f_2 | 70/1, 73/0, 26/1, 92/0, 38/0, 46/1, 3/1, 68/0 |
| s344f_2 | 166/0, 71/1, 16/0, 91/1, 38/0, 5/1, 138/0, 91/0 |
| s349f_2 | 25/1, 51/0, 105/1, 105/0, 83/1, 92/0, 7/0, 179/0 |
