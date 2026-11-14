// PODEM test generator. Algorithm (Goel, 1981), as taught in class:
//
//   search():
//     if error_at_output()  -> return true
//     if test_impossible()  -> return false
//     (net, v)  = objective()
//     (pi, pv)  = backtrace(net, v)
//     values[pi] = pv; imply(); if search() return true
//     values[pi] = !pv; imply(); if search() return true   // one backtrack
//     values[pi] = X;   imply(); return false
#include "podem.hpp"

#include <stdexcept>

Podem::Podem(const Circuit& circuit, std::size_t max_backtracks)
    : circuit_(circuit), max_backtracks_(max_backtracks)
{
    // TODO Step 3: fill order_, driver_, fanout_, is_input_, is_output_.
    // order_ needs a topological gate order. Part 2 already has gate_order()
    // in the anonymous namespace of p2/src/fault_simulator.cpp; decide whether
    // to expose it in fault_simulator.hpp or write it here.
    throw std::logic_error("TODO Step 3: Podem constructor");
}

void Podem::imply()
{
    // TODO Step 4: evaluate every gate in order_ from the current PI values
    // (no need to reset gate outputs first; each one is overwritten). Apply the
    // fault where the faulty net gets its value; the site may be a PI or a gate output.
    throw std::logic_error("TODO Step 4: imply");
}

bool Podem::error_at_output() const
{
    // TODO Step 5
    throw std::logic_error("TODO Step 5: error_at_output");
}

std::vector<std::size_t> Podem::d_frontier() const
{
    // TODO Step 5
    throw std::logic_error("TODO Step 5: d_frontier");
}

bool Podem::test_impossible() const
{
    // TODO Step 5 (X-path check is optional but prunes a lot on big circuits)
    throw std::logic_error("TODO Step 5: test_impossible");
}

std::pair<int, int> Podem::objective() const
{
    // TODO Step 6
    throw std::logic_error("TODO Step 6: objective");
}

std::pair<int, int> Podem::backtrace(int net, int value) const
{
    // TODO Step 7: while net is not a PI, move to an X input of its driver;
    // flip value when the driver is inverting.
    (void)net; (void)value;
    throw std::logic_error("TODO Step 7: backtrace");
}

bool Podem::search()
{
    // TODO Step 8: recursion above. Count backtracks_ and stop (return false)
    // once max_backtracks_ is exceeded so generate() can report Aborted.
    throw std::logic_error("TODO Step 8: search");
}

PodemResult Podem::generate(const Fault& fault)
{
    // TODO Step 8: reset state (all nets X, backtracks_ = 0), imply(), search(),
    // then read the PI values in circuit_.inputs order into the vector string.
    (void)fault;
    throw std::logic_error("TODO Step 8: generate");
}

std::string fill_x(const std::string& vector, char fill)
{
    // TODO Step 9
    (void)fill;
    return vector;
}

bool verify_test(const Circuit& circuit, const Fault& fault, const std::string& vector)
{
    // TODO Step 9: detect_faults(circuit, fill_x(vector, c), {fault}) for c = '0', '1'.
    (void)circuit; (void)fault; (void)vector;
    throw std::logic_error("TODO Step 9: verify_test");
}
