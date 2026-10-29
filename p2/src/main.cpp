// Command-line fault simulator: simulates all net faults or a fault-list file
// over the given vectors and writes the detected faults to an output file.
#include "fault_simulator.hpp"

#include <exception>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace
{
void usage(std::ostream& stream)
{
    stream << "Usage: fault_simulator (--all | --faults FILE) --output FILE "
              "CIRCUIT_FILE VECTOR [VECTOR ...]\n";
}
} // namespace

int main(int argc, char* argv[])
{
    if (argc == 2 && std::string(argv[1]) == "--help")
    {
        usage(std::cout);
        return 0;
    }
    try
    {
        // The shortest valid command has 5 arguments after the program name.
        if (argc < 6)
        {
            usage(std::cerr);
            return 2;
        }
        int index = 1; // Position of the next unread argument.

        // Mode: --all, or --faults FILE.
        const std::string mode = argv[index++];
        std::string fault_file;
        if (mode == "--faults")
        {
            fault_file = argv[index++];
        }
        else if (mode != "--all")
        {
            throw std::invalid_argument("First argument must be --all or --faults FILE");
        }

        // Output file.
        if (std::string(argv[index]) != "--output")
        {
            throw std::invalid_argument("Expected --output FILE");
        }
        const std::string output_path = argv[index + 1];
        index += 2;

        // Circuit file, then every remaining argument is a vector.
        if (index + 1 >= argc)
        {
            throw std::invalid_argument("Expected a circuit file and at least one vector");
        }
        const Circuit circuit = Circuit::read(argv[index++]);
        const std::vector<std::string> vectors(argv + index, argv + argc);

        // Faults to simulate; a fault file is checked against the circuit.
        FaultSet selected;
        if (mode == "--all")
        {
            selected = all_net_faults(circuit);
        }
        else
        {
            selected = read_fault_list(fault_file);
            validate_fault_list(circuit, selected);
        }

        // Union of detected faults over all vectors.
        const FaultSet detected = detect_over_vectors(circuit, vectors, selected);

        // Write only after simulation succeeds, so an error never leaves a
        // plausible but incomplete result file.
        std::ofstream output(output_path);
        if (!output) throw std::runtime_error("Cannot write output file: " + output_path);
        output << "Detected faults:\n";
        for (const Fault& f : detected)
        {
            output << f.net << ' ' << f.stuck_at << '\n';
        }
        output << "Number of faults detected: " << detected.size() << '\n';
    }
    catch (const std::exception& error)
    {
        std::cerr << "error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
