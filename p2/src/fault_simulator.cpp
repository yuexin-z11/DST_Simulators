#include "fault_simulator.hpp"

#include <fstream>
#include <queue>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>

namespace
{
// The good value of one net plus its deductive fault list: every fault that
// would flip this net away from its good value under the current vector.
struct NetState
{
    int good;
    FaultSet faults;
};

// Return gate indices so every gate comes after the gates that drive its
// inputs. Circuit files list gates in any order, so this reuses the ready-queue
// scheduling from Circuit::simulate in Part 1.
std::vector<std::size_t> gate_order(const Circuit& circuit)
{
    // Primary inputs exist before any gate runs.
    std::unordered_set<int> available(circuit.inputs.begin(), circuit.inputs.end());

    std::queue<std::size_t> ready;
    std::vector<std::size_t> missing(circuit.gates.size(), 0);
    std::unordered_map<int, std::vector<std::size_t>> consumers;

    // Count each gate's unavailable sources; a repeated source counts once.
    for (std::size_t i = 0; i < circuit.gates.size(); ++i)
    {
        const Gate& gate = circuit.gates[i];
        const std::unordered_set<int> sources(gate.sources.begin(), gate.sources.end());
        for (int source : sources)
        {
            if (available.count(source) == 0)
            {
                ++missing[i];
                consumers[source].push_back(i);
            }
        }
        if (missing[i] == 0) ready.push(i);
    }

    // Take ready gates in turn, then release the gates waiting on this output.
    std::vector<std::size_t> order;
    while (!ready.empty())
    {
        const std::size_t index = ready.front();
        ready.pop();
        order.push_back(index);

        const auto waiting = consumers.find(circuit.gates[index].destination);
        if (waiting != consumers.end())
        {
            for (std::size_t consumer : waiting->second)
            {
                if (--missing[consumer] == 0) ready.push(consumer);
            }
        }
    }

    // A gate that never became ready means a cycle or a missing source.
    if (order.size() != circuit.gates.size())
    {
        throw std::runtime_error("Cannot order gates: cycle or missing source");
    }
    return order;
}

// Output bit of one gate given its input bits (b is ignored for INV/BUF).
int gate_value(const Gate& gate, int a, int b)
{
    if (gate.kind == "INV") return !a;
    if (gate.kind == "BUF") return a;
    if (gate.kind == "AND") return a && b;
    if (gate.kind == "OR") return a || b;
    if (gate.kind == "NAND") return !(a && b);
    if (gate.kind == "NOR") return !(a || b);
    throw std::runtime_error("Unsupported gate operation: " + gate.kind);
}

// Deductive list-processing rule for one gate. `in` holds the input net
// states in source order. With controlling value c (0 for AND/NAND, 1 for
// OR/NOR), the output list is:
//   no input at c    -> union of the input lists
//   both inputs at c -> intersection of the input lists
//   one input at c   -> that input's list minus the other input's list
// NAND and NOR share the AND and OR rules: inverting the output changes its
// good value but not whether a fault flips it.
NetState propagate_gate(const Gate& gate, const std::vector<const NetState*>& in)
{
    const NetState& a = *in[0];
    NetState out;

    if (gate.kind == "INV" || gate.kind == "BUF")
    {
        // Any fault that flips the only input flips the output.
        out.good = gate_value(gate, a.good, 0);
        out.faults = a.faults;
    }
    else
    {
        const NetState& b = *in[1];
        out.good = gate_value(gate, a.good, b.good);

        const int c = (gate.kind == "AND" || gate.kind == "NAND") ? 0 : 1;
        const bool a_ctrl = (a.good == c);
        const bool b_ctrl = (b.good == c);

        if (!a_ctrl && !b_ctrl)
        {
            // La union Lb: flipping either input makes it controlling.
            out.faults = a.faults;
            out.faults.insert(b.faults.begin(), b.faults.end());
        }
        else if (a_ctrl && b_ctrl)
        {
            // La intersect Lb: both controlling inputs must flip.
            for (const Fault& f : a.faults)
            {
                if (b.faults.count(f) != 0) out.faults.insert(f);
            }
        }
        else if (a_ctrl)
        {
            // La - Lb: a must flip while b stays noncontrolling.
            for (const Fault& f : a.faults)
            {
                if (b.faults.count(f) == 0) out.faults.insert(f);
            }
        }
        else
        {
            // Lb - La: b must flip while a stays noncontrolling.
            for (const Fault& f : b.faults)
            {
                if (a.faults.count(f) == 0) out.faults.insert(f);
            }
        }
    }

    // The output net stuck at the opposite of its good value always flips it.
    out.faults.insert({gate.destination, 1 - out.good});
    return out;
}
} // namespace

FaultSet all_net_faults(const Circuit& circuit)
{
    // Every source is a primary input or another gate's destination, so these
    // three groups name every net. The set removes repeated IDs.
    std::set<int> nets(circuit.inputs.begin(), circuit.inputs.end());
    nets.insert(circuit.outputs.begin(), circuit.outputs.end());
    for (const Gate& gate : circuit.gates)
    {
        nets.insert(gate.destination);
    }

    FaultSet faults;
    for (int net : nets)
    {
        faults.insert({net, 0});
        faults.insert({net, 1});
    }
    return faults;
}

FaultSet read_fault_list(const std::string& path)
{
    std::ifstream file(path);
    if (!file)
    {
        throw std::runtime_error("Cannot open fault list: " + path);
    }

    FaultSet faults;
    std::string line;
    int line_number = 0;
    while (std::getline(file, line))
    {
        ++line_number;

        // Skip blank lines and the optional "Netno stuck-at-value" heading.
        std::istringstream row(line);
        std::string first;
        if (!(row >> first)) continue;
        if (first == "Netno") continue;

        // A data row starts with a net ID and a stuck-at value of 0 or 1.
        int net, stuck_at;
        std::istringstream data(line);
        if (!(data >> net >> stuck_at) || (stuck_at != 0 && stuck_at != 1))
        {
            throw std::runtime_error("Invalid fault at line " + std::to_string(line_number));
        }
        faults.insert({net, stuck_at});
    }
    return faults;
}

void validate_fault_list(const Circuit& circuit, const FaultSet& requested)
{
    // A typo in a fault file would otherwise look like an undetected fault.
    const FaultSet universe = all_net_faults(circuit);
    for (const Fault& fault : requested)
    {
        if (universe.count(fault) == 0)
        {
            throw std::runtime_error("Fault list names net " + std::to_string(fault.net) +
                                     ", which is not in the circuit");
        }
    }
}

FaultSet detect_faults(const Circuit& circuit, const std::string& input_vector,
                       const FaultSet& selected_faults)
{
    // Same vector checks as Circuit::simulate in Part 1.
    if (input_vector.size() != circuit.inputs.size())
    {
        throw std::invalid_argument("Input vector length must match the number of inputs");
    }
    if (input_vector.find_first_not_of("01") != std::string::npos)
    {
        throw std::invalid_argument("Input vector must contain only 0 and 1");
    }

    // Good value and fault list for every net, filled in as gates are visited.
    std::unordered_map<int, NetState> nets;

    // A primary input's list holds only its own opposite stuck-at fault.
    for (std::size_t i = 0; i < circuit.inputs.size(); ++i)
    {
        const int net = circuit.inputs[i];
        const int good = input_vector[i] - '0';
        nets[net] = {good, {{net, 1 - good}}};
    }

    // Dependency order guarantees every input state exists before its gate.
    for (std::size_t index : gate_order(circuit))
    {
        const Gate& gate = circuit.gates[index];
        std::vector<const NetState*> in;
        for (int source : gate.sources)
        {
            in.push_back(&nets.at(source));
        }
        nets[gate.destination] = propagate_gate(gate, in);
    }

    // A fault is detected if it flips any primary output. Each fault
    // propagates independently, so filtering by selection here is exact.
    FaultSet detected;
    for (int output : circuit.outputs)
    {
        for (const Fault& f : nets.at(output).faults)
        {
            if (selected_faults.count(f) != 0) detected.insert(f);
        }
    }
    return detected;
}

FaultSet detect_over_vectors(const Circuit& circuit,
                             const std::vector<std::string>& input_vectors,
                             const FaultSet& selected_faults)
{
    FaultSet detected;
    for (const std::string& vector : input_vectors)
    {
        const FaultSet current = detect_faults(circuit, vector, selected_faults);
        detected.insert(current.begin(), current.end());
    }
    return detected;
}
