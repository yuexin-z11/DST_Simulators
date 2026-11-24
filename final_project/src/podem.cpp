// PODEM test generator (Goel 1981); search outline is in TODO.md Step 8
#include "podem.hpp"

#include <stdexcept>

Podem::Podem(const Circuit& circuit, std::size_t max_backtracks)
    : circuit_(circuit), max_backtracks_(max_backtracks)
{
    // gates in topological order (P2)
    order_ = gate_order(circuit);

    // net -> index of the gate that drives it
    for (std::size_t i = 0; i < circuit.gates.size(); ++i)
    {
        driver_[circuit.gates[i].destination] = i;
    }
}

void Podem::imply()
{
    // TODO Step 4: eval every gate in order_; fault site may be a PI or a gate output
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
    // TODO Step 5 (X-path check optional, prunes big circuits)
    throw std::logic_error("TODO Step 5: test_impossible");
}

std::pair<int, int> Podem::objective() const
{
    // TODO Step 6
    throw std::logic_error("TODO Step 6: objective");
}

std::pair<int, int> Podem::backtrace(int net, int value) const
{
    // TODO Step 7: follow X inputs to a PI, flip value at inverting gates
    (void)net; (void)value;
    throw std::logic_error("TODO Step 7: backtrace");
}

bool Podem::search()
{
    // TODO Step 8: decide / flip / reset to X; stop past max_backtracks_
    throw std::logic_error("TODO Step 8: search");
}

PodemResult Podem::generate(const Fault& fault)
{
    // TODO Step 8: reset nets to X, imply(), search(), read PIs in input order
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
    // TODO Step 9: detect_faults with {fault} for fill '0' and fill '1'
    (void)circuit; (void)fault; (void)vector;
    throw std::logic_error("TODO Step 9: verify_test");
}
