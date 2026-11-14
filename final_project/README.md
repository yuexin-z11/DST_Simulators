# PODEM test generator

A C++17 PODEM automatic test pattern generator for single stuck-at faults on combinational circuits. Each generated vector is checked with the [deductive fault simulator](../p2/README.md). See [TODO.md](TODO.md) for status.

## Build

Prerequisites: `g++` with C++17 support and GNU Make. The build reuses `../p1` (circuit parser) and `../p2` (fault simulator). From the repository root:

```bash
make -C final_project
make -C final_project check
```

## Run

```bash
./final_project/build/podem --fault 16 0 --output final_project/results/one.txt p1/s27.txt
./final_project/build/podem --faults final_project/faults/s27.faults --output final_project/results/s27_podem.txt p1/s27.txt
make -C final_project required   # all 32 faults from the brief
```

Vector bits follow the `INPUT` order of the circuit file; `X` marks an input PODEM left unassigned. Fault files use the Part 2 format, `Netno stuck-at-value`.
