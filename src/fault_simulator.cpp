// deductive fault simulation: fault lists propagated gate by gate
#include "dst/fault_simulator.hpp"

#include <fstream>
#include <queue>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>

namespace
{
// good value of one net + its fault list
// (every fault that flips this net under the current vector)
struct NetState
{
    int good;
    FaultSet faults;
};

// output bit of one gate (b ignored for INV/BUF)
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

// deductive list rule for one gate (`in` = input states in source order)
// NAND/NOR use the AND/OR rules: inverting changes the value, not the flips
NetState propagate_gate(const Gate& gate, const std::vector<const NetState*>& in)
{
    const NetState& a = *in[0];
    NetState out;

    if (gate.kind == "INV" || gate.kind == "BUF")
    {
        // any fault flipping the only input flips the output
        out.good = gate_value(gate, a.good, 0);
        out.faults = a.faults;
    }
    else
    {
        const NetState& b = *in[1];
        out.good = gate_value(gate, a.good, b.good);

        // controlling value c: 0 for AND/NAND, 1 for OR/NOR
        const int c = (gate.kind == "AND" || gate.kind == "NAND") ? 0 : 1;
        const bool a_ctrl = (a.good == c);
        const bool b_ctrl = (b.good == c);

        if (!a_ctrl && !b_ctrl)
        {
            // La union Lb: flipping either input makes it controlling
            out.faults = a.faults;
            out.faults.insert(b.faults.begin(), b.faults.end());
        }
        else if (a_ctrl && b_ctrl)
        {
            // La intersect Lb: both controlling inputs must flip
            for (const Fault& f : a.faults)
            {
                if (b.faults.count(f) != 0) out.faults.insert(f);
            }
        }
        else if (a_ctrl)
        {
            // La - Lb: a must flip while b stays noncontrolling
            for (const Fault& f : a.faults)
            {
                if (b.faults.count(f) == 0) out.faults.insert(f);
            }
        }
        else
        {
            // Lb - La: b must flip while a stays noncontrolling
            for (const Fault& f : b.faults)
            {
                if (a.faults.count(f) == 0) out.faults.insert(f);
            }
        }
    }

    // output stuck at the opposite of its good value always flips it
    out.faults.insert({gate.destination, 1 - out.good});
    return out;
}
} // namespace

// gate indices so each gate comes after its drivers
// files list gates in any order (same ready queue as Circuit::simulate)
std::vector<std::size_t> gate_order(const Circuit& circuit)
{
    // primary inputs exist before any gate runs
    std::unordered_set<int> available(circuit.inputs.begin(), circuit.inputs.end());

    std::queue<std::size_t> ready;
    std::vector<std::size_t> missing(circuit.gates.size(), 0);
    std::unordered_map<int, std::vector<std::size_t>> consumers;

    // count each gate's unavailable sources (a repeat counts once)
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

    // take ready gates in turn, then release gates waiting on the output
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

    // a gate that never got ready = a cycle or a missing source
    if (order.size() != circuit.gates.size())
    {
        throw std::runtime_error("Cannot order gates: cycle or missing source");
    }
    return order;
}

FaultSet all_net_faults(const Circuit& circuit)
{
    // every source is a PI or a gate output, so this covers every net
    // the set drops repeated IDs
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

        // skip blank lines and the optional heading
        std::istringstream row(line);
        std::string first;
        if (!(row >> first)) continue;
        if (first == "Netno") continue;

        // data row: net ID, then stuck-at value 0 or 1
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
    // a typo would otherwise look like an undetected fault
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
    // same vector checks as Circuit::simulate
    if (input_vector.size() != circuit.inputs.size())
    {
        throw std::invalid_argument("Input vector length must match the number of inputs");
    }
    if (input_vector.find_first_not_of("01") != std::string::npos)
    {
        throw std::invalid_argument("Input vector must contain only 0 and 1");
    }

    // good value + fault list per net, filled in gate by gate
    std::unordered_map<int, NetState> nets;

    // a PI's list holds only its own opposite stuck-at fault
    for (std::size_t i = 0; i < circuit.inputs.size(); ++i)
    {
        const int net = circuit.inputs[i];
        const int good = input_vector[i] - '0';
        nets[net] = {good, {{net, 1 - good}}};
    }

    // gate order: every input state exists before its gate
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

    // detected = flips any PO; faults propagate independently,
    // so filtering by selection here is exact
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
