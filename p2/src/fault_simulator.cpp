#include "fault_simulator.hpp"

#include <fstream>
#include <queue>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>

namespace {
// A fault belongs to a net's list exactly when it changes that net's good bit.
struct NetState {
    int good;
    FaultSet faults;
};

// The same gate function evaluates both good and faulty input values.
int gate_value(const Gate& gate, int a, int b) {
    if (gate.kind == "INV") return !a;
    if (gate.kind == "BUF") return a;
    if (gate.kind == "AND") return a && b;
    if (gate.kind == "OR") return a || b;
    if (gate.kind == "NAND") return !(a && b);
    if (gate.kind == "NOR") return !(a || b);
    throw std::logic_error("Unsupported gate operation: " + gate.kind);
}
} // namespace

FaultSet all_net_faults(const Circuit& circuit) {
    // The circuit model names every net at a primary input or gate output.
    // Include outputs too, in case a primary input directly drives an output.
    std::set<int> nets(circuit.inputs.begin(), circuit.inputs.end());
    nets.insert(circuit.outputs.begin(), circuit.outputs.end());
    for (const Gate& gate : circuit.gates) {
        nets.insert(gate.destination);
    }

    FaultSet faults;
    for (int net : nets) {
        faults.insert({net, 0});
        faults.insert({net, 1});
    }
    return faults;
}

FaultSet read_fault_list(const std::string& path) {
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("Cannot open fault list: " + path);
    }

    FaultSet faults;
    std::string line;
    std::size_t line_number = 0;
    while (std::getline(file, line)) {
        ++line_number;
        if (line.empty() || line[0] == '#') continue;
        std::istringstream row(line);
        std::string first;
        row >> first;
        if (first == "Netno") continue; // Optional fault-list heading.
        int net, stuck_at;
        std::istringstream data(line);
        std::string extra;
        if (!(data >> net >> stuck_at) || (data >> extra) || stuck_at < 0 || stuck_at > 1) {
            throw std::runtime_error("Invalid fault at line " + std::to_string(line_number));
        }
        faults.insert({net, stuck_at});
    }
    return faults;
}

FaultSet detect_faults(const Circuit& circuit, const std::string& input_vector,
                       const FaultSet& selected_faults) {
    if (input_vector.size() != circuit.inputs.size()) {
        throw std::invalid_argument("Input vector length must match the number of inputs");
    }
    if (input_vector.find_first_not_of("01") != std::string::npos) {
        throw std::invalid_argument("Input vector must contain only 0 and 1");
    }

    // A primary input detects only the stuck-at value opposite its good bit.
    std::unordered_map<int, NetState> nets;
    for (std::size_t i = 0; i < circuit.inputs.size(); ++i) {
        const int good = input_vector[i] - '0';
        nets[circuit.inputs[i]] = {good, {{circuit.inputs[i], 1 - good}}};
    }

    // Gate records may precede their drivers. Count distinct unavailable
    // sources, then release each consumer when its last driver executes.
    std::vector<std::size_t> missing(circuit.gates.size(), 0);
    std::unordered_map<int, std::vector<std::size_t>> consumers;
    std::queue<std::size_t> ready;
    for (std::size_t i = 0; i < circuit.gates.size(); ++i) {
        const Gate& gate = circuit.gates[i];
        const std::unordered_set<int> sources(gate.sources.begin(), gate.sources.end());
        for (int source : sources) {
            if (nets.find(source) == nets.end()) {
                ++missing[i];
                consumers[source].push_back(i);
            }
        }
        if (missing[i] == 0) ready.push(i);
    }

    std::size_t executed = 0;
    while (!ready.empty()) {
        const Gate& gate = circuit.gates[ready.front()];
        ready.pop();
        const NetState& first = nets.at(gate.sources.at(0));
        const bool unary = gate.kind == "INV" || gate.kind == "BUF";
        const NetState* second = unary ? nullptr : &nets.at(gate.sources.at(1));
        const int good = gate_value(gate, first.good, second ? second->good : 0);

        // Consider every fault that reaches either input. For each candidate,
        // toggle an input iff that fault is in its list, then evaluate the gate.
        // This also handles reconvergent paths: the same fault can toggle both
        // inputs, and their effects may cancel at the gate output.
        FaultSet candidates = first.faults;
        if (second) candidates.insert(second->faults.begin(), second->faults.end());
        FaultSet propagated;
        for (const Fault& fault : candidates) {
            const int a = first.good ^ (first.faults.count(fault) != 0);
            const int b = second ? second->good ^ (second->faults.count(fault) != 0) : 0;
            if (gate_value(gate, a, b) != good) propagated.insert(fault);
        }
        // A fault at this complete output net overrides its driver, so the
        // opposite stuck-at value is newly detectable at this point.
        propagated.insert({gate.destination, 1 - good});
        nets[gate.destination] = {good, std::move(propagated)};
        ++executed;

        const auto waiting = consumers.find(gate.destination);
        if (waiting != consumers.end()) {
            for (std::size_t index : waiting->second) {
                if (--missing[index] == 0) ready.push(index);
            }
        }
    }
    if (executed != circuit.gates.size()) {
        throw std::logic_error("Cannot evaluate circuit: cycle or missing source");
    }

    // A fault is detected if it changes any declared primary output. Filter
    // only here so selected faults still propagate through every gate.
    FaultSet detected;
    for (int output : circuit.outputs) {
        for (const Fault& fault : nets.at(output).faults) {
            if (selected_faults.count(fault)) detected.insert(fault);
        }
    }
    return detected;
}

FaultSet detect_over_vectors(const Circuit& circuit,
                             const std::vector<std::string>& input_vectors,
                             const FaultSet& selected_faults) {
    FaultSet detected;
    for (const std::string& vector : input_vectors) {
        const FaultSet current = detect_faults(circuit, vector, selected_faults);
        detected.insert(current.begin(), current.end());
    }
    return detected;
}
