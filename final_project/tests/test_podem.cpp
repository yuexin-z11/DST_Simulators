// PODEM checks: PASS/FAIL per check, nonzero exit on any failure
#include "podem.hpp"

#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace
{
// logic5: invert() and hand-derived evaluate() rows
void check_logic5()
{
    // fail with the gate and inputs in the message
    auto expect = [](const std::string& kind, Value a, Value b, Value want) {
        if (evaluate(kind, a, b) != want)
        {
            throw std::runtime_error(kind + "(" + to_char(a) + "," + to_char(b) + ")");
        }
    };

    // invert(D) = Dbar
    if (invert(Value::D) != Value::Dbar) throw std::runtime_error("invert(D)");
    // invert(X) = X  (unknown stays unknown)
    if (invert(Value::X) != Value::X) throw std::runtime_error("invert(X)");

    // AND(D, 1) = D  (non-controlling input passes D)
    expect("AND", Value::D, Value::One, Value::D);
    // AND(D, 0) = 0  (controlling value kills D)
    expect("AND", Value::D, Value::Zero, Value::Zero);
    // AND(D, Dbar) = 0  (good 1&0, faulty 0&1)
    expect("AND", Value::D, Value::Dbar, Value::Zero);
    // AND(Dbar, D) = 0  (order swapped)
    expect("AND", Value::Dbar, Value::D, Value::Zero);
    // AND(D, X) = X  (X can still block D)
    expect("AND", Value::D, Value::X, Value::X);
    // AND(Dbar, X) = X  (X can still block Dbar)
    expect("AND", Value::Dbar, Value::X, Value::X);

    // OR(D, 0) = D  (non-controlling input passes D)
    expect("OR", Value::D, Value::Zero, Value::D);
    // OR(D, Dbar) = 1  (good 1|0, faulty 0|1)
    expect("OR", Value::D, Value::Dbar, Value::One);
    // OR(Dbar, D) = 1  (order swapped)
    expect("OR", Value::Dbar, Value::D, Value::One);
    // OR(D, X) = X  (X can still block D)
    expect("OR", Value::D, Value::X, Value::X);
    // OR(Dbar, X) = X  (X can still block Dbar)
    expect("OR", Value::Dbar, Value::X, Value::X);

    // NAND(D, 1) = Dbar  (inverting gate flips D)
    expect("NAND", Value::D, Value::One, Value::Dbar);
    // NAND(D, 0) = 1  (controlling value kills D)
    expect("NAND", Value::D, Value::Zero, Value::One);

    // NOR(D, Dbar) = 0  (good 1|0 = 1, faulty 0|1 = 1, then inverted)
    expect("NOR", Value::D, Value::Dbar, Value::Zero);
}

// small circuits: every test verifies, redundant fault -> Undetectable
// TODO Step 9
void check_small()
{
    throw std::logic_error("not written yet");
}

// s27: PODEM agrees with all 128 vectors (detect_over_vectors)
// TODO Step 11
void check_s27_exhaustive()
{
    throw std::logic_error("not written yet");
}
}  // namespace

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
