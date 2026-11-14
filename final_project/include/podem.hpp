#pragma once

// PODEM test generation for single stuck-at faults on combinational circuits.
// Decisions are made only on primary inputs; every decision is followed by a
// forward five-valued implication of the whole circuit.
#include "circuit.hpp"
#include "fault_simulator.hpp" // Fault, FaultSet, detect_faults
#include "logic5.hpp"

#include <cstddef>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

enum class Status
{
    Detected,     // a test vector was found
    Undetectable, // the search space was exhausted: the fault is redundant
    Aborted       // the backtrack limit was reached before a decision
};

struct PodemResult
{
    Status status;
    // One character per primary input in declaration order: '0', '1', or 'X'
    // for inputs PODEM never had to assign. Empty unless status == Detected.
    std::string vector;
    std::size_t backtracks;
};

class Podem
{
public:
    // Precompute the circuit structure once; generate() can then be called for
    // many faults on the same circuit.
    explicit Podem(const Circuit& circuit, std::size_t max_backtracks = 100000);

    PodemResult generate(const Fault& fault);

private:
    const Circuit& circuit_;
    std::size_t max_backtracks_;

    // ---- Structure (filled once in the constructor) ----
    std::vector<std::size_t> order_;                          // gates, topological order
    std::unordered_map<int, std::size_t> driver_;             // net -> index of its driving gate
    std::unordered_map<int, std::vector<std::size_t>> fanout_; // net -> gates reading it
    std::unordered_map<int, bool> is_input_;                   // net -> primary input?
    std::unordered_map<int, bool> is_output_;                  // net -> primary output?

    // ---- Search state (reset at the start of every generate()) ----
    Fault fault_{};
    std::unordered_map<int, Value> values_; // current five-valued value per net
    std::size_t backtracks_ = 0;

    // Recursive PODEM: true when a test is found under the current PI values.
    bool search();

    // Forward-simulate the whole circuit from the current PI values. At the
    // fault site, a good value opposite to the stuck value becomes D or Dbar;
    // a good value equal to the stuck value stays 0/1 (fault not activated).
    void imply();

    // Success: some primary output carries D or Dbar.
    bool error_at_output() const;

    // Failure test: fault site already holds the stuck value, or the D-frontier
    // is empty (optionally: no X-path from any D-frontier gate to an output).
    bool test_impossible() const;

    // Gates whose output is X and that have D or Dbar on at least one input.
    std::vector<std::size_t> d_frontier() const;

    // Next (net, value) goal: activate the fault, else propagate through a
    // D-frontier gate by setting one of its X inputs to the non-controlling value.
    std::pair<int, int> objective() const;

    // Walk an objective back along X nets to a primary input, flipping the
    // value at every inverting gate. Returns the (PI net, value) to assign.
    std::pair<int, int> backtrace(int net, int value) const;
};

// Fill every 'X' in a PODEM vector with fill ('0' or '1') so the Part 2
// deductive simulator, which accepts only 0/1, can check it.
std::string fill_x(const std::string& vector, char fill);

// True when the deductive simulator detects fault with both the all-0 and the
// all-1 X fill. A correct PODEM test must detect the fault for any fill.
bool verify_test(const Circuit& circuit, const Fault& fault, const std::string& vector);
