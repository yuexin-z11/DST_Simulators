// Command-line entry point. Results are written only after simulation succeeds.
#include "fault_simulator.hpp"

#include <exception>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
void usage(std::ostream& stream) {
    stream << "Usage: fault_simulator (--all | --faults FILE) --output FILE "
              "CIRCUIT_FILE VECTOR [VECTOR ...]\n";
}
} // namespace

int main(int argc, char* argv[]) {
    if (argc == 2 && std::string(argv[1]) == "--help") {
        usage(std::cout);
        return 0;
    }
    try {
        if (argc < 6) {
            usage(std::cerr);
            return 2;
        }
        int index = 1;
        const std::string mode = argv[index++];
        std::string fault_file;
        if (mode == "--faults") {
            if (index >= argc) throw std::invalid_argument("Missing fault list path");
            fault_file = argv[index++];
        } else if (mode != "--all") {
            throw std::invalid_argument("Select --all or --faults FILE");
        }
        if (index >= argc || std::string(argv[index++]) != "--output" || index >= argc) {
            throw std::invalid_argument("Expected --output FILE");
        }
        const std::string output_path = argv[index++];
        if (index + 1 >= argc) throw std::invalid_argument("Expected circuit and vector");
        const Circuit circuit = Circuit::read(argv[index++]);
        const std::vector<std::string> vectors(argv + index, argv + argc);
        const FaultSet selected = mode == "--all" ? all_net_faults(circuit)
                                                    : read_fault_list(fault_file);
        // TODO: Validate requested fault net IDs against all_net_faults(circuit)
        // before simulation, so a typo in a fault file cannot silently pass.
        const FaultSet detected = detect_over_vectors(circuit, vectors, selected);

        // Delayed creation avoids leaving a plausible but incomplete result.
        std::ofstream output(output_path);
        if (!output) throw std::runtime_error("Cannot write output file: " + output_path);
        output << "Detected faults:\n";
        for (const Fault& fault : detected) output << fault.net << ' ' << fault.stuck_at << '\n';
        output << "Number of faults detected: " << detected.size() << '\n';
    } catch (const std::exception& error) {
        std::cerr << "error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
