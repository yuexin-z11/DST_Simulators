// PODEM CLI: generate, verify, and write a test per fault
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
        // TODO Step 10: parse args, run Podem per fault, write + echo results
        usage(std::cerr);
        return 2;
    }
    catch (const std::exception& error)
    {
        std::cerr << "error: " << error.what() << '\n';
        return 1;
    }
}
