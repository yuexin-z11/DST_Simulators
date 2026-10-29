# ECE 6140 Project Part 2: Deductive Fault Simulator

Yuexin Zhang · Oct 28, 2026

## 1. Implementation

I wrote the simulator in C++17. It reuses the circuit parser from Project 1, so the netlist format and the input bit order are the same as before. The code has three pieces: a library with the deductive algorithm, a command-line program for Part (a), and a random-vector program for Part (b).

**Data structures**

- `Fault {net, stuck_at}` is one net stuck at 0 or 1. Faults sort by net number, then by value.
- `FaultSet` is a `std::set<Fault>`. Every fault list is one of these, so union, intersection and difference are short loops, and the lists stay sorted, which keeps the output files in a fixed order.
- `NetState {good, faults}` holds, for one net, its fault-free value under the current vector and its fault list (the faults that would flip that net). All of them live in an `unordered_map` keyed by net number.

**Fault universe.** Every primary input, primary output and gate output gets a stuck-at-0 and a stuck-at-1 fault. As the handout says, fanout branches are not separate fault sites. For s27 this is 20 nets and 40 faults.

**Gate order.** The circuit files don't list gates in dependency order (s27 starts with `INV 9 5`, and net 9 is made further down). Before simulating, I build a topological order with the same ready queue I used in Project 1. Each gate keeps a count of inputs it is still waiting on. Gates fed only by primary inputs start in the queue, and a gate joins the queue when its last input is produced. If a gate never gets in, the circuit has a loop or a missing net, and the program stops with an error.

**List processing.** Each primary input *i* with value *v* starts with the list { *i* s-a-(1−*v*) }. Then the gates are visited in order. INV and BUF pass their input list through unchanged. For a two-input gate with controlling value *c* (0 for AND/NAND, 1 for OR/NOR) and input lists La and Lb:

| Inputs at the controlling value | Output fault list |
| --- | --- |
| neither | La ∪ Lb |
| both | La ∩ Lb |
| only a | La − Lb |
| only b | Lb − La |

The reasoning for the mixed case: with a = c and b ≠ c, the output only changes if a flips and b doesn't, otherwise b would become controlling. After the rule, the gate's own fault, output s-a-(1−good), is added. NAND and NOR use the AND and OR rules, because the inverter changes the good value but not whether a fault flips the output. A fault is detected by a vector when it shows up in the list of at least one primary output.

**Two modes.** `--all` simulates the whole fault universe. `--faults FILE` reads a file in the `Netno stuck-at-value` format (the heading line is optional) and checks every entry against the circuit first. A net that isn't in the circuit is an error, so a typo can't quietly look like an undetected fault. Each fault moves through the lists independently, so the program filters down to the requested faults at the outputs.

**Output.** The program takes one or more vectors and writes the union of the detected faults, one `net value` pair per line, followed by `Number of faults detected: N`. The file is only written after the whole run succeeds, so an error never leaves a half-finished result behind.

```
fault_simulator (--all | --faults FILE) --output FILE CIRCUIT_FILE VECTOR [VECTOR ...]
```

## 2. Verification

I checked the library against small cases worked out by hand:

- every gate type with controlling and noncontrolling inputs;
- a reconvergent circuit (a BUF and an INV off the same input, feeding an OR), where the input fault reaches both OR inputs and cancels;
- gates listed before the gates that drive them;
- reading a fault file, and rejecting a net that isn't in the circuit;
- the union over two vectors.

All of these pass (`make -C p2 check`). The test program also has a plain serial fault simulator. For each fault it forces that net to its stuck value, simulates the whole circuit, and compares the outputs with the fault-free circuit. It shares no code with the deductive simulator, and the two agree exactly on all eight Part (a) vectors and on all 128 possible input vectors of s27. The serial version is far slower, since it runs the circuit once per fault (404 times per vector on s298f_2), which is the whole point of the deductive method.

## 3. Part (a): faults detected by the given vectors

Each vector was run on its own in `--all` mode. The table gives the number of faults each one detects, out of the circuit's full fault universe (2 × number of nets). The complete fault lists are in the appendix, written as `net/stuck-at value`.

| Circuit | Vector | Faults detected | Fault universe | Share detected |
| --- | --- | --- | --- | --- |
| s27 | 1101101 | 9 | 40 | 22.5% |
| s27 | 0101001 | 13 | 40 | 32.5% |
| s298f_2 | 10101011110010101 | 87 | 404 | 21.5% |
| s298f_2 | 11101110101110111 | 53 | 404 | 13.1% |
| s344f_2 | 101010101010111101111111 | 82 | 380 | 21.6% |
| s344f_2 | 111010111010101010001100 | 132 | 380 | 34.7% |
| s349f_2 | 101000000010101011111111 | 97 | 378 | 25.7% |
| s349f_2 | 111111101010101010001111 | 137 | 378 | 36.2% |

For s27 the two lists are short enough to show here:

- **1101101** (9): 1/0, 3/1, 5/0, 7/0, 9/1, 11/0, 12/0, 13/0, 15/1
- **0101001** (13): 1/1, 3/1, 5/0, 7/1, 8/1, 9/1, 11/0, 12/1, 14/0, 15/1, 16/1, 19/1, 20/1

Used together, the two vectors for each circuit detect 17 faults on s27, 121 on s298f_2, 174 on s344f_2 and 202 on s349f_2.

## 4. Part (b): random-vector fault coverage

Coverage goes above 75% within 7 to 12 random vectors on all four circuits, and above 90% within 11 to 47. s298f_2 is clearly the slowest of the four.

**Method.** The `random_coverage` program draws one random bit per primary input from a `std::mt19937` generator with a fixed seed (6140), so a run can be repeated exactly. After each vector it simulates all faults, adds the new detections to a running set, and writes one CSV row: vector count, faults detected so far, total faults, and coverage. Each circuit got 1000 vectors. Coverage is measured against the full fault universe (every net stuck-at-0 and stuck-at-1). I did not remove faults that might be undetectable, since the handout doesn't ask for that, so 100% is not guaranteed.

Figures 1 to 4 show cumulative fault coverage against the number of applied random vectors (seed 6140). The dashed lines are at 75% and 90%. The x axis is logarithmic, because almost all of the rise happens in the first 50 vectors.

![Fault coverage versus number of random vectors for s27](results/s27_coverage.png)

*Figure 1. s27.*

![Fault coverage versus number of random vectors for s298f_2](results/s298f_2_coverage.png)

*Figure 2. s298f_2.*

![Fault coverage versus number of random vectors for s344f_2](results/s344f_2_coverage.png)

*Figure 3. s344f_2.*

![Fault coverage versus number of random vectors for s349f_2](results/s349f_2_coverage.png)

*Figure 4. s349f_2.*

| Circuit | Faults | Vectors for > 75% | Vectors for > 90% | Coverage after 1000 vectors |
| --- | --- | --- | --- | --- |
| s27 | 40 | 7 | 11 | 100% (reached at 80) |
| s298f_2 | 404 | 12 | 47 | 100% (reached at 436) |
| s344f_2 | 380 | 7 | 12 | 100% (reached at 184) |
| s349f_2 | 378 | 7 | 13 | 99.7% (377 of 378) |

A few things stood out:

- On s27, coverage lands on exactly 90% (36 of 40) at vector 7 and stays there until vector 11. The handout asks for *more than* 90%, so the answer is 11, not 7.
- One fault on s349f_2 was still undetected after 1000 vectors. It may be redundant, or just very hard to hit with random patterns. I didn't try to prove which.
- These counts depend on the random seed; the table reports the reproducible run with seed 6140.

## Appendix: detected-fault lists for Part (a)

Each list is copied from the simulator's output file and written as `net/stuck-at value`.

**s27, vector 1101101** (9 faults)

1/0, 3/1, 5/0, 7/0, 9/1, 11/0, 12/0, 13/0, 15/1

**s27, vector 0101001** (13 faults)

1/1, 3/1, 5/0, 7/1, 8/1, 9/1, 11/0, 12/1, 14/0, 15/1, 16/1, 19/1, 20/1

**s298f_2, vector 10101011110010101** (87 faults)

3/0, 5/0, 6/1, 7/0, 8/0, 9/0, 10/0, 11/1, 12/1, 15/0, 18/1, 19/1, 20/1, 21/1, 22/1, 23/1, 24/0, 25/0, 26/0, 27/0, 28/1, 29/1, 30/1, 31/1, 32/0, 33/1, 34/0, 35/0, 36/1, 37/0, 39/1, 41/1, 45/1, 48/0, 49/0, 50/0, 51/0, 52/1, 53/1, 54/1, 55/1, 56/0, 58/0, 64/1, 66/0, 67/1, 68/1, 95/0, 102/0, 103/0, 104/0, 107/1, 108/1, 109/1, 110/1, 111/1, 113/1, 115/1, 116/1, 118/0, 119/0, 121/0, 122/0, 132/0, 133/0, 135/0, 138/0, 143/1, 144/1, 145/1, 149/0, 152/0, 158/0, 159/0, 161/0, 163/0, 166/1, 167/1, 168/1, 169/1, 170/1, 173/0, 182/1, 183/1, 186/1, 187/1, 188/1

**s298f_2, vector 11101110101110111** (53 faults)

1/0, 6/0, 7/0, 8/1, 9/0, 10/1, 11/0, 12/0, 15/0, 18/1, 19/1, 20/1, 21/1, 22/1, 23/1, 24/1, 25/1, 26/1, 27/1, 28/1, 29/1, 30/1, 31/1, 32/0, 33/0, 34/0, 35/1, 36/0, 37/1, 43/0, 45/1, 47/1, 49/1, 51/1, 53/0, 55/0, 57/0, 59/0, 63/1, 64/0, 65/1, 66/1, 67/1, 68/1, 102/1, 152/1, 166/0, 168/0, 170/0, 172/0, 173/0, 174/0, 182/0

**s344f_2, vector 101010101010111101111111** (82 faults)

1/0, 2/1, 3/0, 4/1, 5/0, 6/1, 7/0, 8/1, 9/0, 10/1, 11/0, 12/1, 13/0, 14/0, 15/0, 16/0, 25/1, 26/1, 27/1, 28/0, 29/0, 30/0, 31/0, 32/1, 33/0, 34/1, 35/0, 36/1, 37/0, 38/0, 39/0, 40/1, 41/0, 42/1, 43/0, 44/1, 45/0, 46/1, 47/0, 48/0, 49/1, 50/0, 54/1, 60/0, 61/1, 62/1, 64/0, 65/1, 66/1, 67/0, 68/1, 69/1, 70/1, 71/1, 72/1, 73/1, 76/1, 77/1, 78/1, 91/0, 92/1, 95/1, 96/1, 97/0, 99/0, 101/0, 105/1, 106/0, 108/0, 109/1, 110/1, 111/1, 112/0, 114/0, 115/1, 116/1, 144/0, 145/0, 146/0, 188/1, 189/1, 190/1

**s344f_2, vector 111010111010101010001100** (132 faults)

1/0, 2/0, 3/0, 4/1, 5/0, 6/1, 7/0, 8/0, 9/0, 10/1, 11/0, 12/1, 13/0, 14/1, 15/0, 16/1, 25/1, 26/1, 27/1, 28/0, 29/1, 30/0, 31/1, 32/0, 33/0, 34/0, 35/1, 36/1, 37/0, 38/1, 39/0, 40/1, 41/0, 42/1, 43/0, 44/1, 45/0, 46/1, 47/1, 48/1, 49/0, 50/1, 51/0, 52/0, 53/1, 55/0, 56/1, 57/0, 58/1, 59/1, 60/1, 61/1, 62/1, 63/1, 64/1, 65/0, 67/0, 68/1, 69/0, 70/1, 71/0, 72/0, 73/1, 76/0, 78/0, 79/0, 80/0, 82/0, 85/0, 86/0, 88/0, 91/1, 92/0, 93/0, 94/0, 95/1, 96/1, 97/0, 99/1, 100/1, 101/0, 103/0, 104/1, 117/0, 118/1, 119/1, 120/1, 122/0, 123/0, 124/1, 125/1, 126/0, 127/1, 128/1, 130/0, 131/0, 132/1, 133/1, 134/1, 136/0, 137/1, 138/1, 139/1, 140/1, 142/0, 144/0, 146/0, 147/1, 148/1, 149/0, 153/1, 154/1, 155/0, 156/0, 162/1, 163/1, 164/1, 165/0, 169/1, 170/0, 171/0, 173/1, 174/1, 175/0, 179/0, 181/1, 182/1, 183/1, 184/1, 186/1, 188/0, 189/0

**s349f_2, vector 101000000010101011111111** (97 faults)

1/0, 2/1, 3/0, 4/1, 5/1, 6/1, 7/1, 8/1, 9/1, 10/1, 11/0, 12/1, 13/0, 14/1, 15/0, 16/1, 25/0, 26/1, 27/0, 28/1, 29/1, 30/1, 31/1, 32/1, 33/1, 34/1, 35/0, 36/1, 37/0, 38/1, 39/0, 40/1, 41/0, 42/0, 43/1, 44/0, 45/0, 46/0, 47/0, 48/0, 49/0, 50/0, 51/1, 52/0, 53/1, 54/1, 55/1, 56/1, 57/1, 58/0, 60/0, 62/0, 64/1, 65/1, 66/0, 67/1, 68/0, 69/1, 70/1, 71/1, 72/1, 73/1, 74/1, 109/0, 111/0, 113/0, 115/0, 116/1, 118/1, 120/0, 121/1, 123/0, 124/1, 126/0, 127/0, 128/1, 129/1, 130/1, 131/1, 133/0, 134/1, 135/1, 137/0, 138/1, 171/0, 173/0, 174/1, 176/0, 177/1, 178/1, 179/0, 180/0, 181/0, 183/0, 187/1, 188/1, 189/1

**s349f_2, vector 111111101010101010001111** (137 faults)

1/0, 2/0, 3/0, 4/0, 5/0, 6/0, 7/0, 8/1, 9/0, 10/1, 11/0, 12/1, 13/0, 14/1, 15/0, 25/1, 26/1, 27/1, 28/0, 29/0, 30/0, 31/0, 32/0, 33/1, 34/0, 35/1, 36/1, 37/0, 38/1, 39/0, 40/0, 41/1, 42/1, 43/1, 44/0, 45/1, 46/0, 47/1, 48/1, 49/1, 50/1, 51/0, 52/0, 53/0, 54/0, 55/0, 56/0, 57/0, 58/1, 59/1, 61/0, 62/1, 63/1, 65/0, 66/0, 67/1, 68/0, 69/1, 70/0, 71/0, 72/0, 74/0, 75/0, 76/1, 77/1, 78/0, 79/1, 80/1, 81/0, 82/1, 83/1, 84/0, 85/1, 86/1, 87/0, 88/1, 89/1, 90/0, 91/1, 92/1, 93/0, 94/0, 95/0, 96/1, 97/0, 99/0, 102/0, 103/0, 105/0, 108/1, 109/1, 110/1, 111/1, 112/1, 113/1, 114/1, 115/1, 116/0, 117/0, 130/1, 131/1, 133/0, 134/1, 135/1, 137/0, 138/1, 143/1, 144/1, 145/1, 150/1, 151/1, 152/1, 157/1, 158/1, 159/1, 162/1, 163/1, 164/1, 165/1, 166/1, 167/0, 168/1, 169/0, 171/0, 173/0, 174/0, 175/0, 177/0, 180/1, 181/1, 182/1, 183/1, 184/1, 185/1, 186/1, 187/0, 188/0
