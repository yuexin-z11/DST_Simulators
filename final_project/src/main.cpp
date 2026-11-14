// Command-line PODEM: generates a test for one fault or for every fault in a
// fault-list file, verifies each vector with the Part 2 deductive simulator,
// and writes the results to an output file.
#include "podem.hpp"

#include <exception>
#include <iostream>
#include <string>

namespace
{
void usage(std::ostream& stream)
{
    stream << "Usage: podem (--fault NET STUCK_AT | --faults FILE) --output FILE "
              "CIRCUIT_FILE\n";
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
        // TODO Step 10:
        //   1. Parse --fault NET SA  or  --faults FILE (reuse read_fault_list),
        //      then --output FILE, then CIRCUIT_FILE.
        //   2. Circuit::read, validate_fault_list.
        //   3. One Podem object; for each fault call generate().
        //   4. Write one line per fault, e.g.
        //        16 0 X0X10X0 verified
        //        42 1 UNDETECTABLE
        //      and also echo it to stdout for the demo.
        usage(std::cerr);
        return 2;
    }
    catch (const std::exception& error)
    {
        std::cerr << "error: " << error.what() << '\n';
        return 1;
    }
}
