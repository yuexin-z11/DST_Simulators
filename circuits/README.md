# Benchmark circuits

Put benchmark netlists here (for example `s27.txt`, `s298f_2.txt`, `s344f_2.txt`, `s349f_2.txt`). The `.txt` files are kept out of Git, so this folder only tracks this note.

`make check` uses them for the cross-checks against a serial fault simulator and against exhaustive simulation of `s27.txt`. Any circuit in the format described in the main [README](../README.md#circuit-format) works with every tool.
