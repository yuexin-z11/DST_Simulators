// five-valued D-algebra helpers (values defined in logic5.hpp)
#include "dst/logic5.hpp"

#include <stdexcept>

// one printable char per value (B = D-bar)
char to_char(Value v)
{
    switch (v)
    {
    case Value::Zero: return '0';
    case Value::One:  return '1';
    case Value::X:    return 'X';
    case Value::D:    return 'D';
    case Value::Dbar: return 'B';
    }
    // unreachable, but -Wall wants a return
    throw std::logic_error("unknown Value");
}

// bit 0/1 -> fault-free value
Value from_bit(int bit)
{
    return bit ? Value::One : Value::Zero;
}

// NOT flips good and faulty halves, so D <-> D-bar
Value invert(Value v)
{
    switch (v)
    {
    case Value::Zero: return Value::One;
    case Value::One:  return Value::Zero;
    case Value::X:    return Value::X;
    case Value::D:    return Value::Dbar;
    case Value::Dbar: return Value::D;
    }
    throw std::logic_error("unknown Value");
}

// input value that alone fixes the output
int controlling_value(const std::string& kind)
{
    if (kind == "AND" || kind == "NAND") return 0;
    if (kind == "OR" || kind == "NOR") return 1;
    // INV, BUF: no controlling value
    return -1;
}

// backtrace flips the objective through these
bool is_inverting(const std::string& kind)
{
    return kind == "INV" || kind == "NAND" || kind == "NOR";
}

namespace
{
// three-valued unknown
const int XV = 2;

// good-circuit half: 0, 1, or XV
int good(Value v)
{
    switch (v)
    {
    case Value::Zero: return 0;
    case Value::One:  return 1;
    case Value::D:    return 1;
    case Value::Dbar: return 0;
    default:          return XV;
    }
}

// faulty-circuit half: 0, 1, or XV
int faulty(Value v)
{
    switch (v)
    {
    case Value::Zero: return 0;
    case Value::One:  return 1;
    case Value::D:    return 0;
    case Value::Dbar: return 1;
    default:          return XV;
    }
}

// three-valued AND: 0 wins, then X
int and3(int a, int b)
{
    if (a == 0 || b == 0) return 0;
    if (a == XV || b == XV) return XV;
    return 1;
}

// three-valued OR: 1 wins, then X
int or3(int a, int b)
{
    if (a == 1 || b == 1) return 1;
    if (a == XV || b == XV) return XV;
    return 0;
}


// three-valued NOT: X stays X
int not3(int a)
{
    return a == XV ? XV : a == 0 ? 1 : 0;
}

// (good, faulty) pair -> value; any XV half gives X
Value combine(int g, int f)
{
    if (g == XV || f == XV) return Value::X;
    if (g == 1 && f == 1) return Value::One;
    // three more cases: (0,0), (1,0), (0,1)
    if (g == 0 && f == 0) return Value::Zero;
    if (g == 1 && f == 0) return Value::D;
    if (g == 0 && f == 1) return Value::Dbar;
    throw std::logic_error("invalid good/faulty pair");
}
}  // namespace

// gate output on the five-valued inputs
Value evaluate(const std::string& kind, Value a, Value b)
{
    // one three-valued gate on a single half
    auto apply = [&](int x, int y) -> int {
        if (kind == "BUF") return x;
        if (kind == "INV") return not3(x);
        if (kind == "AND") return and3(x, y);
        if (kind == "OR") return or3(x, y);
        if (kind == "NAND") return not3(and3(x, y));
        if (kind == "NOR") return not3(or3(x, y));
        throw std::invalid_argument("unsupported gate: " + kind);
    };
    return combine(apply(good(a), good(b)), apply(faulty(a), faulty(b)));
}
