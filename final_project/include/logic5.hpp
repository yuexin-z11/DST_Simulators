#pragma once

// Five-valued D-algebra used by PODEM.
// A value describes one net in the good circuit and the faulty circuit at once:
//   Zero = 0/0, One = 1/1, X = unknown, D = 1/0 (good 1, faulty 0),
//   Dbar = 0/1 (good 0, faulty 1).
#include <string>

enum class Value : char
{
    Zero,
    One,
    X,
    D,
    Dbar
};

// Printable form: '0', '1', 'X', 'D', 'B' (B = D-bar).
char to_char(Value v);

// Zero or One from a bit 0/1. Used for objectives and backtrace values.
Value from_bit(int bit);

// Complement: 0<->1, D<->Dbar, X stays X.
Value invert(Value v);

// Output of one gate kind ("INV", "BUF", "AND", "OR", "NAND", "NOR").
// b is ignored for INV and BUF.
// Hint: split each value into (good, faulty) three-valued parts, evaluate the
// gate on each part separately, then recombine. Any X part gives X.
Value evaluate(const std::string& kind, Value a, Value b);

// Controlling value of a gate kind (AND/NAND -> 0, OR/NOR -> 1).
// INV/BUF have none; return -1 for them.
int controlling_value(const std::string& kind);

// True for INV, NAND, NOR (the output inverts the input sense).
bool is_inverting(const std::string& kind);
