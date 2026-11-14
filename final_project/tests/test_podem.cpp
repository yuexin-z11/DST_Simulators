// Checks for PODEM. Each check prints PASS or FAIL; exit status is nonzero if
// any check fails. Run with `make -C final_project check`.
#include "podem.hpp"

#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace
{
// TODO Step 1-2: check_logic5 — invert(), and hand-written evaluate() rows
// such as AND(D, 1) = D, AND(D, Dbar) = 0, NAND(D, X) = X, OR(Dbar, 0) = Dbar.
void check_logic5()
{
    throw std::logic_error("not written yet");
}

// TODO Step 8-9: check_small — on p2/tests/small.net style hand circuits, every
// fault gets a test that verify_test() accepts; a deliberately redundant fault
// (e.g. OR(a, NOT a) output s-a-1) is reported Undetectable.
void check_small()
{
    throw std::logic_error("not written yet");
}

// TODO Step 11: check_s27_exhaustive — for every s27 fault, PODEM says
// Detected exactly when some of the 128 input vectors detects it (use
// detect_over_vectors), and every Detected vector passes verify_test().
void check_s27_exhaustive()
{
    throw std::logic_error("not written yet");
}
} // namespace

int main()
{
    const std::vector<std::pair<std::string, std::function<void()>>> checks = {
        {"logic5", check_logic5},
        {"small circuits", check_small},
        {"s27 exhaustive", check_s27_exhaustive},
    };
    int failures = 0;
    for (const auto& [name, check] : checks)
    {
        try
        {
            check();
            std::cout << "PASS " << name << '\n';
        }
        catch (const std::exception& error)
        {
            std::cout << "FAIL " << name << ": " << error.what() << '\n';
            ++failures;
        }
    }
    return failures == 0 ? 0 : 1;
}
