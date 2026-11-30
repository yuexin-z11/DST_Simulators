# PODEM test generator

C++17 PODEM test generator for single stuck-at faults (ECE 6140 final project). Every generated vector is checked with the deductive fault simulator. The full user manual with screenshots is the appendix of the PODEM report PDF in the parent folder.

## Environment

Linux or WSL (Ubuntu) with `g++` (C++17) and GNU Make. Tested with g++ 15.2 and Make 4.4 on Ubuntu 26.04 (WSL2). On a fresh Ubuntu: `sudo apt install g++ make`.

## Layout

- `p1/`: circuit parser plus the four circuit files
- `p2/`: deductive fault simulator, used to verify each PODEM vector
- `podem/`: PODEM source, tests, fault lists (`podem/faults/`) and scripts

## Build and self-test

Run from this folder (`PODEM/`):

```bash
make -C podem
make -C podem check
```

## Run

One fault:

```bash
./podem/build/podem --fault 16 0 --output s27_16_0.txt p1/s27.txt
```

A fault-list file (`Netno stuck-at-value` lines):

```bash
./podem/build/podem --faults podem/faults/s27.faults --output s27_podem.txt p1/s27.txt
```

All 32 faults from the project brief (writes `podem/results/<circuit>_podem.txt`):

```bash
make -C podem required
```

Syntax: `podem (--fault NET STUCK_AT | --faults FILE) --output FILE CIRCUIT_FILE`

## Output

One line per fault, printed and written to the output file:

```
16 0 X0X10X0 verified
```

- `16 0`: net 16 stuck-at-0
- `X0X10X0`: test vector, one bit per primary input in the order of the circuit's `INPUT` line; `X` = don't care
- `verified`: the deductive fault simulator detects the fault with the X bits filled all-0 and all-1
- `UNDETECTABLE` instead of a vector: the fault is redundant (no test exists); `ABORTED`: backtrack limit reached
