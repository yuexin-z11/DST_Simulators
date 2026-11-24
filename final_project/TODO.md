# Final project roadmap: PODEM

Due **Dec 3, 2026** (Canvas) + a live demo with faults given on the day. Work top to bottom; run `make -C final_project check` as checks come online.

## Core PODEM

- [x] **Step 1: Value helpers.** `src/logic5.cpp` → `to_char`, `from_bit`, `invert`, `controlling_value`, `is_inverting`.
- [x] **Step 2: Five-valued gate.** `evaluate`. Split into good/faulty parts. Write `check_logic5` in `tests/test_podem.cpp` alongside it.
  - Helpers: `good`/`faulty` split a value into 0/1/X halves; `and3`/`or3`/`not3`; `combine(g, f)`: (1,1) -> One, (0,0) -> Zero, (1,0) -> D, (0,1) -> Dbar, any X -> X.
  - Test rows: AND(D,1)=D, AND(D,D̄)=0, AND(D,X)=X, AND(D,0)=0, OR(D̄,0)=D̄, NAND(D,1)=D̄, NOR(D,D̄)=0.
- [x] **Step 3: Structure.** `Podem::Podem`: topological order (P2's `gate_order`, now public in `fault_simulator.hpp`), net → driver gate, net → fanout gates, PI/PO lookup.
- [x] **Step 4: Implication.** `imply`. Forward five-valued simulation with the fault injected as D / D̄ at its site. No need to reset gate outputs first; each is overwritten. A good value equal to the stuck value stays 0/1 (fault not activated).
- [x] **Step 5: Status tests.** `error_at_output`, `d_frontier`, `test_impossible` (X-path check optional).
- [ ] **Step 6: Objective.** Activate the fault first; otherwise pick a D-frontier gate and an X input at its non-controlling value.
- [ ] **Step 7: Backtrace.** Follow X inputs back to a PI, flipping the value at inverting gates.
- [ ] **Step 8: Search.** `search` (recursive decide / flip / reset to X, backtrack limit) and `generate` (reset all nets to X, `imply`, `search`, read PI values in `circuit.inputs` order).
  ```
  search():
    if error_at_output()  -> return true
    if test_impossible()  -> return false
    (net, v) = objective()
    (pi, pv) = backtrace(net, v)
    values[pi] = pv;  imply(); if search() return true
    values[pi] = !pv; imply(); if search() return true   (one backtrack)
    values[pi] = X;   imply(); return false
  ```
- [ ] **Step 9: Verification.** `fill_x`, `verify_test`: the Part 2 deductive simulator must detect the fault with both 0-fill and 1-fill. Write `check_small`: hand circuits like `p2/tests/small.net` where every fault's test passes `verify_test`, plus a redundant fault (e.g. OR(a, NOT a) output s-a-1) reported Undetectable.
- [ ] **Step 10: CLI.** `src/main.cpp`: `--fault NET SA` / `--faults FILE`, `--output FILE`, prints and writes each vector + verified / UNDETECTABLE. Steps: parse args (reuse `read_fault_list`), `Circuit::read` + `validate_fault_list`, one `Podem` object, `generate` per fault. Line format, e.g. `16 0 X0X10X0 verified` or `42 1 UNDETECTABLE`.
- [ ] **Step 11: Independent check.** `check_s27_exhaustive`: PODEM's Detected/Undetectable agrees with brute force over all 128 s27 vectors.
- [ ] **Hand check.** Derive tests by hand for a few s27 faults (brief requires this) and compare with PODEM + the sample table (`sample_PODEM.pdf`: s27 16/0 → `X0X10X0`, 18/1 → `11X101X`).

## Required runs

- [ ] `make -C final_project required` → `results/<circuit>_podem.txt` for the 32 faults in `faults/*.faults`. Every vector must say verified; undetectable faults must be reported as such.

| Circuit | Faults (net s-a-v) |
| --- | --- |
| s27 | 16/0, 10/1, 12/0, 18/1, 17/1, 13/0, 6/1, 11/0 |
| s298f_2 | 70/1, 73/0, 26/1, 92/0, 38/0, 46/1, 3/1, 68/0 |
| s344f_2 | 166/0, 71/1, 16/0, 91/1, 38/0, 5/1, 138/0, 91/0 |
| s349f_2 | 25/1, 51/0, 105/1, 105/0, 83/1, 92/0, 7/0, 179/0 |

## Deliverables

- [ ] **Report** titled "Report: PODEM" (PDF): short program flow, then the 32 vectors (bits in circuit-file input order) with the deductive-simulator verification for each.
- [ ] **Appendix on a new page**, "User Manual: Fault Simulator and PODEM":
  - (a) Deductive fault simulator: environment (C++17, g++, make, WSL/Linux), step-by-step README with a screenshot per step (setup, build, run with circuit + vectors/fault file, output file format).
  - (b) PODEM: same structure.
- [ ] **Zip for Canvas**: top level = PODEM report PDF + P2 report PDF (`p2/results/Yuexin_Zhang_P2_submission.pdf`); subfolders `Deductive_FS/` and `PODEM/` with code. Both depend on `p1/src/circuit.cpp`, and PODEM depends on `p2/src/fault_simulator.cpp`, so each folder must build standalone (copy the shared sources in and adjust the Makefile paths). Test the build from the unzipped copy.
- [ ] **Demo prep**: practice running both tools on an unseen circuit and fault list.
