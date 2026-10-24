#include "fault_simulator.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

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
    // TODO: Build a topological gate schedule; file order does not guarantee
    // that a source gate appears before its consumer.
    // TODO: Track each net's good bit and its set of faults that invert that
    // bit. Initialize every primary input with its opposite stuck-at fault.
    // TODO: Propagate input fault sets through each gate using the good input
    // values. Set union, intersection, and difference handle reconvergent paths.
    // TODO: Add the gate output's opposite stuck-at fault after propagation;
    // do not create separate fault sites for fanout branches.
    // TODO: Union the fault sets at all primary outputs, then intersect with
    // selected_faults so the file mode reports only requested faults.
    // Validate the vector through the existing good-circuit simulator while
    // the deductive propagation algorithm is still to be implemented.
    circuit.simulate(input_vector);
    (void)selected_faults;
    throw std::logic_error("Deductive fault propagation is not implemented yet");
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
