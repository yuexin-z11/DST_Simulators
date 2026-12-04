// PODEM test generator (Goel 1981): objective, backtrace, implication, backtracking
#include "dst/podem.hpp"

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
    // gates in topological order (shared with the fault simulator)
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
    // activate: drive the site opposite to the stuck value
    if (values_.at(fault_.net) == Value::X) return {fault_.net, fault_.stuck_at == 0 ? 1 : 0};

    // propagate: non-controlling value on an X input of a D-frontier gate
    const Gate& gate = circuit_.gates[d_frontier().front()];
    for (int source : gate.sources)
    {
        if (values_.at(source) == Value::X)
        {
            return {source, controlling_value(gate.kind) == 0 ? 1 : 0};
        }
    }
    // a frontier gate always has an X input (X output with a D input)
    throw std::logic_error("D-frontier gate has no X input");
}

std::pair<int, int> Podem::backtrace(int net, int value) const
{
    // walk back until we reach a PI
    while (!is_input_.count(net))
    {
        const Gate& gate = circuit_.gates[driver_.at(net)];
        // NAND/NOR/INV flip the needed value
        if (is_inverting(gate.kind)) value = !value;

        // step to an X input of the driving gate
        for (int source : gate.sources)
        {
            if (values_.at(source) == Value::X)
            {
                net = source;
                break;
            }
        }
    }
    return {net, value};
}

bool Podem::search()
{
    // test found
    if (error_at_output()) return true;
    // dead branch: undo and try something else
    if (test_impossible()) return false;

    // next goal, mapped to a PI decision
    const auto [net, value] = objective();
    const auto [pi, pv] = backtrace(net, value);

    // try the backtraced value
    values_[pi] = from_bit(pv);
    imply();
    if (search()) return true;

    // one backtrack; give up once over the limit
    if (++backtracks_ > max_backtracks_) return false;

    // try the opposite value
    values_[pi] = from_bit(!pv);
    imply();
    if (search()) return true;

    // both failed: undo the decision
    values_[pi] = Value::X;
    imply();
    return false;
}

PodemResult Podem::generate(const Fault& fault)
{
    // fresh search state for this fault
    fault_ = fault;
    backtracks_ = 0;
    values_.clear();

    // every net starts unassigned
    for (int net : circuit_.inputs) values_[net] = Value::X;
    for (const Gate& gate : circuit_.gates) values_[gate.destination] = Value::X;

    imply();
    const bool found = search();

    // over the limit means we gave up, not that no test exists
    if (backtracks_ > max_backtracks_) return {Status::Aborted, "", backtracks_};
    if (!found) return {Status::Undetectable, "", backtracks_};

    // PI values in declaration order
    std::string vector;
    for (int net : circuit_.inputs)
    {
        const Value v = values_.at(net);
        // fault on a PI: report its good value (D = good 1, Dbar = good 0)
        if (v == Value::D) vector += '1';
        else if (v == Value::Dbar) vector += '0';
        else vector += to_char(v);
    }
    return {Status::Detected, vector, backtracks_};
}

std::string fill_x(const std::string& vector, char fill)
{
    // copy, then replace each unassigned bit
    std::string filled = vector;
    for (char& bit : filled)
    {
        if (bit == 'X') bit = fill;
    }
    return filled;
}

bool verify_test(const Circuit& circuit, const Fault& fault, const std::string& vector)
{
    // a real test detects the fault whichever way the X bits are applied
    for (char fill : {'0', '1'})
    {
        const FaultSet detected = detect_faults(circuit, fill_x(vector, fill), {fault});
        if (detected.count(fault) == 0) return false;
    }
    return true;
}