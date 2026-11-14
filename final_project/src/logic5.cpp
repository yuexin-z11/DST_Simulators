// Five-valued D-algebra. See logic5.hpp for the meaning of each value.
#include "logic5.hpp"

#include <stdexcept>

char to_char(Value v)
{
    // TODO Step 1: map Zero/One/X/D/Dbar to '0'/'1'/'X'/'D'/'B'.
    (void)v;
    throw std::logic_error("TODO Step 1: to_char");
}

Value from_bit(int bit)
{
    // TODO Step 1
    (void)bit;
    throw std::logic_error("TODO Step 1: from_bit");
}

Value invert(Value v)
{
    // TODO Step 1
    (void)v;
    throw std::logic_error("TODO Step 1: invert");
}

int controlling_value(const std::string& kind)
{
    // TODO Step 1
    (void)kind;
    throw std::logic_error("TODO Step 1: controlling_value");
}

bool is_inverting(const std::string& kind)
{
    // TODO Step 1
    (void)kind;
    throw std::logic_error("TODO Step 1: is_inverting");
}

Value evaluate(const std::string& kind, Value a, Value b)
{
    // TODO Step 2: five-valued gate evaluation.
    // Suggested shape:
    //   1. good(v) / faulty(v) helpers returning 0, 1, or 2 (= X).
    //   2. three-valued AND / OR / NOT on those parts.
    //   3. combine(good, faulty): (1,1)->One, (0,0)->Zero, (1,0)->D,
    //      (0,1)->Dbar, anything with X -> X.
    (void)kind; (void)a; (void)b;
    throw std::logic_error("TODO Step 2: evaluate");
}
