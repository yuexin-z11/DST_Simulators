# Deductive fault simulator

A C++17 deductive stuck-at fault simulator for combinational circuits, using per-net fault lists. Each net has stuck-at-0 and stuck-at-1 faults; fanout branches are not separate fault sites. See [TODO.md](TODO.md) for status.

## Build

Prerequisites: `g++` with C++17 support and GNU Make. The build reuses the circuit parser in `../p1`. From the repository root:

```bash
make -C p2
make -C p2 check
```

## Run

```bash
mkdir -p p2/results
./p2/build/fault_simulator --all --output p2/results/small.txt p2/tests/small.net 11 10
./p2/build/fault_simulator --faults p2/tests/sample.faults --output p2/results/selected.txt p2/tests/small.net 11
```

Random-vector coverage for Part (b), with arguments `CIRCUIT MAX_VECTORS SEED OUTPUT_CSV`:

```bash
./p2/build/random_coverage p1/s27.txt 1000 6140 p2/results/s27_coverage.csv
```

Plot the coverage CSVs (requires matplotlib):

```bash
python3 p2/scripts/plot_coverage.py p2/results/*_coverage.csv
```

Circuit syntax and input bit order follow the [Boolean circuit simulator](../p1/README.md).
