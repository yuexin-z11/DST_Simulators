// Focused checks for deductive fault propagation and gate scheduling.
#include "fault_simulator.hpp"

#include <iostream>
#include <stdexcept>
#include <string>

namespace {
// Compare both membership and count without depending on Fault equality.
void expect_faults(const Circuit& circuit, const std::string& vector,
                   const FaultSet& expected) {
    const FaultSet actual = detect_faults(circuit, vector, all_net_faults(circuit));
    if (actual.size() != expected.size()) {
        throw std::runtime_error("Wrong detected-fault count for vector " + vector);
    }
    for (const Fault& fault : expected) {
        if (!actual.count(fault)) {
            throw std::runtime_error("Missing detected fault for vector " + vector);
        }
    }
}
} // namespace

int main() {
    try {
        // AND propagation changes with controlling and noncontrolling inputs.
        Circuit and_gate;
        and_gate.inputs = {1, 2};
        and_gate.outputs = {3};
        and_gate.gates = {{"AND", {1, 2}, 3}};
        expect_faults(and_gate, "11", {{1, 0}, {2, 0}, {3, 0}});
        expect_faults(and_gate, "01", {{1, 1}, {3, 1}});
        expect_faults(and_gate, "00", {{3, 1}});

        // OR is dual to AND; NAND and NOR invert the good output.
        Circuit other_gate = and_gate;
        other_gate.gates[0].kind = "OR";
        expect_faults(other_gate, "11", {{3, 0}});
        expect_faults(other_gate, "00", {{1, 1}, {2, 1}, {3, 1}});
        other_gate.gates[0].kind = "NAND";
        expect_faults(other_gate, "11", {{1, 0}, {2, 0}, {3, 1}});
        other_gate.gates[0].kind = "NOR";
        expect_faults(other_gate, "11", {{3, 1}});

        // The gate records deliberately put the output before its drivers.
        // An input fault traverses both paths but cancels at the OR output.
        Circuit reconvergent;
        reconvergent.inputs = {1};
        reconvergent.outputs = {4};
        reconvergent.gates = {{"OR", {2, 3}, 4}, {"INV", {1}, 3},
                             {"BUF", {1}, 2}};
        expect_faults(reconvergent, "0", {{3, 0}, {4, 0}});
        expect_faults(reconvergent, "1", {{2, 0}, {4, 0}});

        // File mode must only report requested faults after propagation.
        const FaultSet selected = {{1, 0}, {3, 0}};
        const FaultSet filtered = detect_faults(and_gate, "11", selected);
        if (filtered.size() != 2 || !filtered.count({1, 0}) ||
            !filtered.count({3, 0})) {
            throw std::runtime_error("Fault selection failed");
        }

        std::cout << "Deductive propagation checks passed\n";
    } catch (const std::exception& error) {
        std::cerr << "Check failed: " << error.what() << '\n';
        return 1;
    }
}
