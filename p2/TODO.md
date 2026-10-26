# Implementation roadmap

- [x] Establish a C++17 build, CLI, fault representation, fault-file parser, and all-net enumeration.
- [x] Propagate deductive fault lists through each supported gate in topological order, including reconvergent fanout.
- [ ] Validate fault-file entries against circuit net IDs.
- [ ] Compare small-circuit results with a simple reference fault simulation. Focused gate and reconvergence checks are in `tests/test_fault_simulator.cpp`.
- [ ] Add a reproducible seeded random-vector runner and plot cumulative fault coverage against vector count.
- [ ] Report the first vector count exceeding 75% and 90% coverage, when reached.

For binary gates, the propagation rules depend on the two good input values. For AND, two `1` inputs pass the union of input fault lists; two `0` inputs pass their intersection; a `0` and `1` pair passes the `0` input's list minus the `1` input's list. OR uses the dual rules. NAND and NOR have the same propagated fault sets as AND and OR respectively because inversion preserves whether the output differs from its good value. Add the output net's local opposite-value stuck-at fault after propagation. Use a true topological schedule because circuit file gate order is not guaranteed.
