# DST Simulators

A small C++17 toolkit for **digital system testing** on gate-level combinational circuits. It reads a netlist and provides four command-line tools on one shared library:

| Tool | What it does |
| --- | --- |
| `logicsim` | Logic simulation: computes the output vector for each input vector |
| `faultsim` | Deductive stuck-at fault simulation: lists every fault a set of vectors detects |
| `coverage` | Random-pattern fault coverage: applies seeded random vectors and records coverage after each one |
| `atpg` | Automatic test pattern generation with **PODEM**; every generated test is verified by `faultsim`'s engine |

No third-party libraries are needed.

## Build and test

You need `g++` with C++17 support and GNU Make.

```bash
make            # builds build/logicsim, build/faultsim, build/coverage, build/atpg
make check      # runs the unit tests and benchmark cross-checks
```

The benchmark checks read circuit files from `circuits/` (see [circuits/README.md](circuits/README.md)).

## Usage

### logicsim
```bash
./build/logicsim CIRCUIT INPUT_VECTOR [INPUT_VECTOR ...]
./build/logicsim tests/data/nand.net 11 10
```
Prints one row per vector: the circuit, the input vector and the output vector.

### faultsim
```bash
./build/faultsim (--all | --faults FILE) --output FILE CIRCUIT VECTOR [VECTOR ...]
./build/faultsim --all --output out.txt circuits/s27.txt 1101101 0101001
./build/faultsim --faults tests/data/sample.faults --output out.txt tests/data/nand.net 11
```
`--all` simulates every net stuck-at-0 and stuck-at-1; `--faults` reads a fault list (one `net stuck-at-value` pair per line, with an optional `Netno stuck-at-value` heading). The output file lists the faults detected by at least one vector, then `Number of faults detected: N`.

### coverage
```bash
./build/coverage CIRCUIT MAX_VECTORS SEED OUTPUT_CSV
./build/coverage circuits/s27.txt 1000 6140 results/s27_coverage.csv
python3 scripts/plot_coverage.py results/*_coverage.csv     # needs matplotlib
```
Writes one CSV row per vector (vectors applied, faults detected, total faults, coverage %) and prints how many vectors were needed to pass 75% and 90%.

### atpg
```bash
./build/atpg (--fault NET STUCK_AT | --faults FILE) --output FILE CIRCUIT
./build/atpg --fault 15 0 --output out.txt circuits/s27.txt
```
Each output line is `NET STUCK_AT VECTOR verified`, or `UNDETECTABLE` / `ABORTED`. Vector bits follow the circuit's `INPUT` order and `X` marks a don't-care input. `verified` means the deductive fault simulator detected the fault with the X bits filled all-0 and all-1.

## Circuit format

One record per line, gates in any order:

```text
INPUT 1 2 -1
OUTPUT 4 -1
AND 1 2 3
INV 3 4
```

`INPUT` and `OUTPUT` list net IDs and end with `-1`. Gates are `OP source destination` for `INV`/`BUF` and `OP source1 source2 destination` for `AND`, `OR`, `NAND`, `NOR`. Input vectors have one bit per `INPUT` net, in declaration order.

## Project layout

```text
include/dst/   public headers: circuit, fault_simulator, logic5, podem
src/           library: parser + logic simulation, deductive fault simulation,
               five-valued logic, PODEM
src/tools/     one main() per command-line tool
tests/         unit tests and benchmark cross-checks; tests/data/ holds small inputs
circuits/      benchmark netlists (local, not tracked)
scripts/       coverage plotting
docs/          design notes
```

See [docs/design.md](docs/design.md) for how each algorithm is implemented.
