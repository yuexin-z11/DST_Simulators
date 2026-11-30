# Deductive fault simulator

C++17 deductive stuck-at fault simulator (ECE 6140 Project Part 2). The full user manual with screenshots is the appendix of the PODEM report PDF in the parent folder.

## Environment

Linux or WSL (Ubuntu) with `g++` (C++17) and GNU Make. Tested with g++ 15.2 and Make 4.4 on Ubuntu 26.04 (WSL2). On a fresh Ubuntu: `sudo apt install g++ make`.

## Layout

- `p1/`: circuit parser shared with Project 1, plus the four circuit files (`s27.txt`, `s298f_2.txt`, `s344f_2.txt`, `s349f_2.txt`)
- `p2/`: the deductive fault simulator (source, tests, Makefile)

## Build and self-test

Run from this folder (`Deductive_FS/`):

```bash
make -C p2
make -C p2 check
```

## Run

```bash
./p2/build/fault_simulator --all --output s27_all.txt p1/s27.txt 1101101 0101001
./p2/build/fault_simulator --faults p2/tests/sample.faults --output selected.txt p2/tests/small.net 11
```

Syntax: `fault_simulator (--all | --faults FILE) --output FILE CIRCUIT_FILE VECTOR [VECTOR ...]`

- `--all` simulates every net stuck-at-0 and stuck-at-1; `--faults FILE` reads `Netno stuck-at-value` lines (e.g. `16 0`).
- Vector bits follow the order of the circuit's `INPUT` line.
- The output file lists every detected fault as `net stuck-at` (one per line), then `Number of faults detected: N`.

Random-vector coverage (Part 2b), arguments `CIRCUIT MAX_VECTORS SEED OUTPUT_CSV`:

```bash
./p2/build/random_coverage p1/s27.txt 1000 6140 s27_coverage.csv
```
