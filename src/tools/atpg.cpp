// atpg: PODEM test per fault, verified with the deductive fault simulator
#include "dst/podem.hpp"

#include <exception>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <stdexcept>

namespace
{
void usage(std::ostream& stream)
{
    stream << "Usage: atpg (--fault NET STUCK_AT | --faults FILE) --output FILE "
              "CIRCUIT_FILE\n";
}
}  // namespace

int main(int argc, char* argv[])
{
    if (argc == 2 && std::string(argv[1]) == "--help")
    {
        usage(std::cout);
        return 0;
    }
    try
    {
        // shortest command: --faults FILE --output FILE CIRCUIT
        if (argc < 6)
        {
            usage(std::cerr);
            return 2;
        }
        // next unread argument
        int index = 1;

        // faults: one from --fault NET SA, or a file from --faults FILE
        FaultSet faults;
        const std::string mode = argv[index++];
        if (mode == "--fault")
        {
            faults.insert({std::stoi(argv[index++]), std::stoi(argv[index++])});
        }
        else if (mode == "--faults")
        {
            faults = read_fault_list(argv[index++]);
        }
        else
        {
            throw std::invalid_argument("first argument must be --fault or --faults");
        }

        // output file
        if (index + 2 >= argc || std::string(argv[index]) != "--output")
        {
            throw std::invalid_argument("expected --output FILE CIRCUIT_FILE");
        }
        const std::string output_path = argv[index + 1];
        index += 2;

        // circuit, then check every requested fault exists in it
        const Circuit circuit = Circuit::read(argv[index]);
        validate_fault_list(circuit, faults);

        // one line per fault: "NET SA VECTOR verified", or UNDETECTABLE / ABORTED
        Podem podem(circuit);
        std::ostringstream report;
        for (const Fault& f : faults)
        {
            const PodemResult r = podem.generate(f);
            report << f.net << ' ' << f.stuck_at << ' ';
            if (r.status == Status::Detected)
            {
                // check with the deductive fault simulator
                const bool ok = verify_test(circuit, f, r.vector);
                report << r.vector << (ok ? " verified" : " NOT VERIFIED");
            }
            else if (r.status == Status::Undetectable)
            {
                report << "UNDETECTABLE";
            }
            else
            {
                report << "ABORTED";
            }
            report << '\n';
        }

        // write only after every fault finished, then echo for the demo
        std::ofstream output(output_path);
        if (!output) throw std::runtime_error("cannot write output file: " + output_path);
        output << report.str();
        std::cout << report.str();
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << "error: " << error.what() << '\n';
        return 1;
    }
}
