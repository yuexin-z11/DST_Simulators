# Deductive fault simulator

A C++17 deductive stuck-at fault simulator for combinational circuits, using per-net fault lists. Each net has stuck-at-0 and stuck-at-1 faults; fanout branches are not separate fault sites. **Work in progress:** see [TODO.md](TODO.md).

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

Circuit syntax and input bit order follow the [Boolean circuit simulator](../p1/README.md).
