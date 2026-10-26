# Deductive fault simulator

This C++17 simulator finds stuck-at faults in combinational circuits using per-net fault lists. It supports all net faults or a list of requested faults. Each net has stuck-at-0 and stuck-at-1 candidates; fanout branches are not separate fault sites.

## Build

Prerequisites: `g++` with C++17 support and GNU Make. The build reuses the circuit parser in `../p1`, so both directories must be present. From the repository root:

```bash
make -C p2
make -C p2 check
./p2/build/fault_simulator --help
```

## Run

The command line accepts a circuit, one or more binary input vectors, an output file, and either all faults or a fault-list file:

```bash
mkdir -p p2/results
./p2/build/fault_simulator --all --output p2/results/small.txt p2/tests/small.net 11 10
./p2/build/fault_simulator --faults p2/tests/sample.faults --output p2/results/selected.txt p2/tests/small.net 11
```

The output file lists the union of faults detected across all supplied vectors and the detected-fault count. Gate order in the circuit file does not matter. Circuit syntax and input bit order follow the [Boolean circuit simulator](../p1/README.md). Fault-list entries must use `NET_ID 0` or `NET_ID 1`, one per line; an initial `Netno stuck-at-value` heading is accepted.

See [TODO.md](TODO.md) for remaining validation, benchmark, and coverage work.
