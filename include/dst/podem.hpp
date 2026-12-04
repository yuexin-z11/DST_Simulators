// PODEM test generation for single stuck-at faults (decisions on PIs only)
#pragma once

#include "dst/circuit.hpp"
// Fault, FaultSet, detect_faults
#include "dst/fault_simulator.hpp"
#include "dst/logic5.hpp"

#include <cstddef>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

enum class Status
{
    // test vector found
    Detected,
    // search space exhausted: fault is redundant
    Undetectable,
    // backtrack limit hit first
    Aborted
};

struct PodemResult
{
    Status status;
    // one char per PI in declaration order ('0', '1', 'X'); empty unless Detected
    std::string vector;
    std::size_t backtracks;
};

class Podem
{
public:
    // build circuit structure once, then generate() per fault
    explicit Podem(const Circuit& circuit, std::size_t max_backtracks = 100000);

    PodemResult generate(const Fault& fault);

private:
    const Circuit& circuit_;
    std::size_t max_backtracks_;

    // structure, filled once in the constructor

    // gate indices in topological order
    std::vector<std::size_t> order_;
    // net -> index of its driving gate
    std::unordered_map<int, std::size_t> driver_;
    // net -> gates reading it
    std::unordered_map<int, std::vector<std::size_t>> fanout_;
    std::unordered_map<int, bool> is_input_;
    std::unordered_map<int, bool> is_output_;

    // search state, reset in every generate()

    Fault fault_{};
    // current five-valued value per net
    std::unordered_map<int, Value> values_;
    std::size_t backtracks_ = 0;

    // recursive PODEM: true once a test is found
    bool search();

    // forward-sim from PIs, injecting D/D-bar at the fault site
    void imply();

    // some PO carries D or D-bar
    bool error_at_output() const;

    // fault site holds the stuck value, or the D-frontier is empty
    bool test_impossible() const;

    // gates with output X and D/D-bar on an input
    std::vector<std::size_t> d_frontier() const;

    // activate the fault, else non-controlling value on a D-frontier input
    std::pair<int, int> objective() const;

    // walk X nets back to a PI, flipping at inverting gates -> (PI, value)
    std::pair<int, int> backtrace(int net, int value) const;
};

// replace every 'X' with fill so the deductive simulator can run it
std::string fill_x(const std::string& vector, char fill);

// deductive sim detects the fault with both 0-fill and 1-fill
bool verify_test(const Circuit& circuit, const Fault& fault, const std::string& vector);
