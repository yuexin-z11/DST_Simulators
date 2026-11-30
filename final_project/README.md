# PODEM test generator

A C++17 PODEM automatic test pattern generator for single stuck-at faults on combinational circuits. Every generated vector is checked with the [deductive fault simulator](../p2/README.md). See [TODO.md](TODO.md) for status and what is left.

## Build

Prerequisites: `g++` with C++17 support and GNU Make. The build reuses `../p1` (circuit parser) and `../p2` (fault simulator). From the repository root:

```bash
make -C final_project
make -C final_project check
```

## Run

```bash
mkdir -p final_project/results
./final_project/build/podem --fault 16 0 --output final_project/results/one.txt p1/s27.txt
./final_project/build/podem --faults final_project/faults/s27.faults --output final_project/results/s27_podem.txt p1/s27.txt
make -C final_project required   # all 32 faults from the brief
```

Each output line is `NET STUCK_AT VECTOR verified` (or `UNDETECTABLE` / `ABORTED`). Vector bits follow the `INPUT` order of the circuit file; `X` marks an input PODEM left unassigned. Fault files use the Part 2 format, `Netno stuck-at-value`.

## Submission

```bash
./final_project/packaging/package.sh
```

Builds `final_project/results/submission/Yuexin_Zhang_Final_Project.zip` with both report PDFs and two self-contained code folders, `Deductive_FS/` and `PODEM/`. Their READMEs are in `packaging/`.

## Layout

- `include/`, `src/`: five-valued logic (`logic5`), the `Podem` class, and the CLI
- `tests/`: self-checks run by `make check`
- `faults/`: the four required fault lists
- `scripts/run_required.sh`: runs the required fault lists
- `packaging/`: zip builder and the READMEs shipped in the zip
- `results/` (not in Git): generated results, the report, and the submission zip
