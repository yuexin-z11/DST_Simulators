# Part 2 roadmap

Work top to bottom. Each step names the file and function to fill in; run `make -C p2 check` after each one.

## Core simulator: Part (a)

- [x] **Step 1: Fault universe.** `src/fault_simulator.cpp` → `all_net_faults`. Every net gets s-a-0 and s-a-1.
- [x] **Step 2: Fault file input.** `read_fault_list` and `validate_fault_list`. Format is `Netno stuck-at-value`.
- [x] **Step 3: Gate schedule.** `gate_order` in the anonymous namespace. It gives a topological order reusing the P1 ready-queue idea.
- [x] **Step 4: List-processing rule.** `propagate_gate`. Uses the controlling-value set rules from class: ∪, ∩, and −, then adds the local output fault.
- [x] **Step 5: One-vector simulation.** `detect_faults`. Seeds the primary input lists, propagates them in order, and collects the output lists filtered by the selected faults.
- [x] **Step 6: Vector set.** `detect_over_vectors`. Takes the union over the vectors.
- [x] **Step 7: CLI.** `src/main.cpp`. Handles `--all` / `--faults FILE` and `--output FILE`, and writes the results file.
- [x] **Step 8: Independent check.** `tests/test_fault_simulator.cpp` → `check_against_serial`. A serial stuck-at simulator matches `detect_faults` on the eight Part (a) vectors and all 128 s27 vectors.
- [x] **Part (a) runs.** Run the eight required vectors and save the outputs under `p2/results/`.

## Random coverage: Part (b)

- [x] **Step 9: Coverage runner.** `src/random_coverage.cpp`. Seeded random vectors, a per-vector cumulative coverage CSV, and the 75% / 90% thresholds.
- [x] **Step 10: Plots.** `scripts/plot_coverage.py`. One coverage curve per circuit.
- [x] **Step 11: Report.** A concise typed report covering the data structures, algorithm, Part (a) faults, Part (b) plots and thresholds, the seed, and the denominator.

## Required Part (a) vectors

| Circuit | Vectors |
| --- | --- |
| s27 | `1101101`, `0101001` |
| s298f_2 | `10101011110010101`, `11101110101110111` |
| s344f_2 | `101010101010111101111111`, `111010111010101010001100` |
| s349f_2 | `101000000010101011111111`, `111111101010101010001111` |
