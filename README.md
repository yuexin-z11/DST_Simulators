# DST Simulators

C++17 tools for combinational circuits, built across the three ECE 6140 projects:

| Folder | Project | What it does |
| --- | --- | --- |
| [`p1/`](p1/README.md) | Part 1 | Boolean circuit simulator: parses a netlist and evaluates input vectors |
| [`p2/`](p2/README.md) | Part 2 | Deductive stuck-at fault simulator with random-vector coverage |
| [`final_project/`](final_project/README.md) | Final | PODEM test generator; each vector is verified with the Part 2 simulator |

Each project reuses the one before it: `p2` links the `p1` parser, and `final_project` links both.

## Quick start

From the repository root, with `g++` (C++17) and GNU Make installed:

```bash
make -C p1 && make -C p1 check
make -C p2 && make -C p2 check
make -C final_project && make -C final_project check
```

Examples:

```bash
./p1/build/simulator p1/tests/small.net 11 10
./p2/build/fault_simulator --all --output /dev/stdout p1/s27.txt 1101101
./final_project/build/podem --fault 16 0 --output /dev/stdout p1/s27.txt
```

## Circuit files

Circuit files declare `INPUT` and `OUTPUT` node IDs ending in `-1`, plus `INV`, `BUF`, `AND`, `OR`, `NAND`, or `NOR` gate records in any order. Input vectors have one bit per declared input, in declaration order. The four course benchmark circuits (`p1/s27.txt`, `p1/s298f_2.txt`, `p1/s344f_2.txt`, `p1/s349f_2.txt`) stay local and are not tracked in Git; the small test circuits under `p1/tests/` and `p2/tests/` are.

## Local-only folders (not in Git)

- `handouts/`: course project briefs and the PODEM sample sheet
- `notes/`: old session handoff notes
- `*/build/`, `*/results/`: build output, generated results, reports and the submission zip
