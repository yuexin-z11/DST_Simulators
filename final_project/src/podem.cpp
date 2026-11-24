// PODEM test generator (Goel 1981); search outline is in TODO.md Step 8
#include "podem.hpp"

#include <stdexcept>

namespace
{
// value on the fault site: good 1 with s-a-0 -> D, good 0 with s-a-1 -> Dbar
Value with_fault(Value good, int stuck_at)
{
    if (good == Value::One && stuck_at == 0) return Value::D;
    if (good == Value::Zero && stuck_at == 1) return Value::Dbar;
    // X, or good value already equals the stuck value
    return good;
}
}  // namespace

Podem::Podem(const Circuit& circuit, std::size_t max_backtracks)
    : circuit_(circuit), max_backtracks_(max_backtracks)
{
    // gates in topological order (P2)
    order_ = gate_order(circuit);

    // driver and fanout maps
    for (std::size_t i = 0; i < circuit.gates.size(); ++i)
    {
        driver_[circuit.gates[i].destination] = i;

        // net -> gates reading it
        for (int source : circuit.gates[i].sources)
        {
            fanout_[source].push_back(i);
        }
    }

    // PI and PO lookup
    for (int net : circuit.inputs)
    {
        is_input_[net] = true;
    }
    for (int net : circuit.outputs)
    {
        is_output_[net] = true;
    }
}

void Podem::imply()
{
    // fault on a PI: inject into its assigned value
    if (is_input_.count(fault_.net))
    {
        values_[fault_.net] = with_fault(values_[fault_.net], fault_.stuck_at);
    }

    // evaluate gates in topological order
    for (std::size_t index : order_)
    {
        const Gate& gate = circuit_.gates[index];
        const Value a = values_[gate.sources[0]];
        // INV/BUF have one source
        const Value b = gate.sources.size() > 1 ? values_[gate.sources[1]] : Value::X;

        Value out = evaluate(gate.kind, a, b);
        // fault on this gate's output
        if (gate.destination == fault_.net) out = with_fault(out, fault_.stuck_at);
        values_[gate.destination] = out;
    }
}

bool Podem::error_at_output() const
{
    for (int net : circuit_.outputs)
    {
        // D or Dbar on a PO = fault seen at the output
        const Value v = values_.at(net);
        if (v == Value::D || v == Value::Dbar) return true;
    }
    return false;
}

std::vector<std::size_t> Podem::d_frontier() const
{
    std::vector<std::size_t> frontier;
    for (std::size_t index : order_)
    {
        const Gate& gate = circuit_.gates[index];
        // output must still be undecided
        if (values_.at(gate.destination) != Value::X) continue;

        // some input carries the fault effect
        for (int source : gate.sources)
        {
            const Value v = values_.at(source);
            if (v == Value::D || v == Value::Dbar)
            {
                frontier.push_back(index);
                break;
            }
        }
    }
    return frontier;
}

bool Podem::test_impossible() const
{
    const Value site = values_.at(fault_.net);

    // fault site forced to the stuck value: can never activate
    if (site == from_bit(fault_.stuck_at)) return true;

    // not activated yet: still possible
    if (site == Value::X) return false;

    // activated but no gate left to propagate through
    return d_frontier().empty();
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
