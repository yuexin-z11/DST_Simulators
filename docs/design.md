# Design notes

All four tools share one library (`include/dst/`, `src/`). Each layer builds on the one below it.

```text
circuit          parse netlist, topological gate order, logic simulation
   |
fault_simulator  deductive stuck-at fault simulation
   |
logic5 + podem   five-valued D-algebra and PODEM test generation
```

## Circuit model and logic simulation (`circuit`)

A `Circuit` holds its input nets, output nets (both in declaration order) and its gates. Netlists may list gates in any order, so simulation uses a ready queue: each gate counts the inputs it is still waiting on, gates fed only by primary inputs start ready, and finishing a gate releases the gates that read its output. A gate that never becomes ready means a cycle or a missing net, which is reported as an error.

## Deductive fault simulation (`fault_simulator`)

The fault universe is every net stuck-at-0 and stuck-at-1; fanout branches are not separate fault sites. For one vector, each net carries its good value and a fault list (the faults that would flip it). A primary input with value `v` starts with `{net s-a-(1-v)}`. Gates are processed in topological order with controlling value `c` (0 for AND/NAND, 1 for OR/NOR):

| Inputs at `c` | Output fault list |
| --- | --- |
| none | union of the input lists |
| all | intersection of the input lists |
| some | lists of the inputs at `c` minus lists of the others |

The gate's own output fault is then added. NAND and NOR use the AND and OR rules, because the inverter changes the good value but not whether a fault flips the output. A fault is detected when it appears in any primary output's list. Fault lists are `std::set`s, so the set operations are direct and results come out sorted.

The tests check this engine against an independent serial fault simulator (one full simulation per fault) on the benchmark circuits and on all 128 vectors of `s27`.

## Five-valued logic (`logic5`)

Values are 0, 1, X, D (good 1 / faulty 0) and D̄ (good 0 / faulty 1). Each value is treated as a pair of three-valued halves: a gate is evaluated with ordinary three-valued logic on the good halves and on the faulty halves, then the pair is recombined. This gives the full D-algebra without a hand-written 5x5 table.

## PODEM (`podem`)

PODEM only makes decisions on primary inputs:

1. **Implication:** simulate the whole circuit forward in five-valued logic from the current input values. At the fault site, a good value opposite to the stuck value becomes D (s-a-0) or D̄ (s-a-1).
2. **Termination:** success when any primary output holds D or D̄; failure when the fault site holds the stuck value, or the fault is activated but the D-frontier (gates with an X output and a D/D̄ input) is empty.
3. **Objective:** activate the fault (site = opposite of the stuck value), otherwise set an X input of the first D-frontier gate to that gate's non-controlling value.
4. **Backtrace:** walk from the objective net through X inputs to a primary input, inverting the target value at INV, NAND and NOR.
5. **Search:** assign the input, imply and recurse; on failure try the opposite value; if both fail, reset the input to X and backtrack.

Exhausting every branch proves the fault undetectable. A limit of 100,000 backtracks reports `ABORTED` instead. When the fault is on a primary input, the vector reports that input's good value. Every test is checked with the deductive simulator, with the don't-care bits filled all-0 and all-1.
