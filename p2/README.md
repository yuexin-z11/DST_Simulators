# Deductive fault simulator prototype

This C++17 prototype is structured to find stuck-at faults in combinational circuits using per-net fault lists. It supports selecting all net faults or reading a list of requested faults. Each net has stuck-at-0 and stuck-at-1 candidates; fanout branches are not modeled as separate fault sites.

## Build

Prerequisites: `g++` with C++17 support and GNU Make. The build reuses the circuit parser in `../p1`, so both directories must be present. From the repository root:

```bash
make -C p2
make -C p2 check
./p2/build/fault_simulator --help
```

## Run

The planned command line accepts a circuit, one or more binary input vectors, an output file, and either all faults or a fault-list file:

```bash
mkdir -p p2/results
./p2/build/fault_simulator --all --output p2/results/small.txt p2/tests/small.net 11 10
./p2/build/fault_simulator --faults p2/tests/sample.faults --output p2/results/selected.txt p2/tests/small.net 11
```

**Fault propagation is not implemented yet.** These simulation commands validate input, then exit with an error without creating a result file. The CLI, fault representation, fault-file parser, and all-net enumeration are in place. Circuit syntax and input bit order follow the [Boolean circuit simulator](../p1/README.md).

See [TODO.md](TODO.md) for the remaining implementation and verification work.
