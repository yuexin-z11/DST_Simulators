// five-valued D-algebra for PODEM (good/faulty value per net)
#pragma once

#include <string>

enum class Value : char
{
    // 0/0
    Zero,
    // 1/1
    One,
    // unknown
    X,
    // good 1, faulty 0
    D,
    // good 0, faulty 1
    Dbar
};

// printable form: '0', '1', 'X', 'D', 'B' (B = D-bar)
char to_char(Value v);

// bit 0/1 -> Zero/One (objective and backtrace values)
Value from_bit(int bit);

// complement: 0 <-> 1, D <-> Dbar, X stays X
Value invert(Value v);

// gate output for INV, BUF, AND, OR, NAND, NOR (b ignored for INV/BUF)
Value evaluate(const std::string& kind, Value a, Value b);

// AND/NAND -> 0, OR/NOR -> 1, INV/BUF -> -1 (none)
int controlling_value(const std::string& kind);

// true for INV, NAND, NOR
bool is_inverting(const std::string& kind);
