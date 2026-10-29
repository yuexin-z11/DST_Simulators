// STEP 7: Command-line entry point for Part (a).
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
        // TODO:
        //   1. Parse the mode: --all, or --faults FILE.
        //   2. Parse --output FILE.
        //   3. Read the circuit with Circuit::read and collect the vectors.
        //   4. Build the selected fault set: all_net_faults, or
        //      read_fault_list followed by validate_fault_list.
        //   5. Run detect_over_vectors.
        //   6. Only after success, write the detected faults (one "net value"
        //      per line) and "Number of faults detected: N" to the output file.
        (void)argc;
        throw std::logic_error("Not implemented yet: command line");
    } catch (const std::exception& error) {
        std::cerr << "error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
