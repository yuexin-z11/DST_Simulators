// Step-by-step checks. Each section reports PASS, FAIL, or NOT YET, so the
// suite is useful while later steps are still stubs.
#include "fault_simulator.hpp"

#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {
void expect_faults(const Circuit& circuit, const std::string& vector,
                   const FaultSet& expected) {
    const FaultSet actual = detect_faults(circuit, vector, all_net_faults(circuit));
    if (actual != expected) {
        throw std::runtime_error("Wrong detected faults for vector " + vector);
    }
}

Circuit two_input(const std::string& kind) {
    Circuit circuit;
    circuit.inputs = {1, 2};
    circuit.outputs = {3};
    circuit.gates = {{kind, {1, 2}, 3}};
    return circuit;
}

// Hand-derived expectations for single gates and a reconvergent circuit.
void check_gates() {
    expect_faults(two_input("AND"), "11", {{1, 0}, {2, 0}, {3, 0}});
    expect_faults(two_input("AND"), "01", {{1, 1}, {3, 1}});
    expect_faults(two_input("AND"), "00", {{3, 1}});
    expect_faults(two_input("OR"), "11", {{3, 0}});
    expect_faults(two_input("OR"), "00", {{1, 1}, {2, 1}, {3, 1}});
    expect_faults(two_input("NAND"), "11", {{1, 0}, {2, 0}, {3, 1}});
    expect_faults(two_input("NOR"), "11", {{3, 1}});

    // Gates are listed before their drivers. An input fault reaches both OR
    // inputs and must cancel there.
    Circuit reconvergent;
    reconvergent.inputs = {1};
    reconvergent.outputs = {4};
    reconvergent.gates = {{"OR", {2, 3}, 4}, {"INV", {1}, 3}, {"BUF", {1}, 2}};
    expect_faults(reconvergent, "0", {{3, 0}, {4, 0}});
    expect_faults(reconvergent, "1", {{2, 0}, {4, 0}});
}

void check_enumeration() {
    const FaultSet faults = all_net_faults(two_input("AND"));
    if (faults.size() != 6) throw std::runtime_error("Expected 6 faults for 3 nets");
}

// tests/sample.faults has a heading row and three faults.
void check_fault_file() {
    const FaultSet faults = read_fault_list("tests/sample.faults");
    if (faults != FaultSet{{1, 0}, {3, 1}, {4, 0}}) {
        throw std::runtime_error("Wrong faults read from tests/sample.faults");
    }
}

// Real nets must be accepted; net 99 does not exist and must be rejected.
void check_validation() {
    const Circuit circuit = two_input("AND");
    validate_fault_list(circuit, {{1, 0}, {3, 1}});
    try {
        validate_fault_list(circuit, {{99, 0}});
    } catch (const std::exception&) {
        return;
    }
    throw std::runtime_error("Fault on missing net 99 was accepted");
}

void check_selection() {
    const FaultSet filtered = detect_faults(two_input("AND"), "11", {{1, 0}, {3, 0}});
    if (filtered != FaultSet{{1, 0}, {3, 0}}) throw std::runtime_error("Selection failed");
}

// STEP 8 TODO: write an independent serial fault simulator here: for each
// fault, simulate the circuit with that net forced to the stuck value and
// compare outputs to the good circuit. Then compare it with detect_faults on
// every s27 input vector (all 128) and some random vectors of larger circuits.
void check_against_serial() {
    throw std::logic_error("Not implemented yet: serial reference");
}

int run(const std::string& name, const std::function<void()>& check) {
    try {
        check();
        std::cout << "PASS     " << name << '\n';
        return 0;
    } catch (const std::exception& error) {
        // Stubs throw "Not implemented yet: ..."; anything else is a failure.
        if (std::string(error.what()).rfind("Not implemented yet", 0) == 0) {
            std::cout << "NOT YET  " << name << " (" << error.what() << ")\n";
            return 0;
        }
        std::cout << "FAIL     " << name << " (" << error.what() << ")\n";
        return 1;
    }
}
} // namespace

int main() {
    int failures = 0;
    failures += run("step 1: all-net enumeration", check_enumeration);
    failures += run("step 2: read fault file", check_fault_file);
    failures += run("step 2: validate fault list", check_validation);
    failures += run("steps 3-5: gate rules and reconvergence", check_gates);
    failures += run("step 5: selected-fault filtering", check_selection);
    failures += run("step 8: serial reference comparison", check_against_serial);
    return failures == 0 ? 0 : 1;
}
