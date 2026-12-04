// circuit model: netlist parser and logic simulation
#pragma once

#include <string>
#include <unordered_map>
#include <vector>

// gate: source node values -> one destination node value
// node IDs name wires, not positions in an input vector
struct Gate
{
    std::string kind;
    std::vector<int> sources;
    int destination;
};

class Circuit
{
public:
    // kept in declaration order for assigning inputs and reading outputs
    std::vector<int> inputs;
    std::vector<int> outputs;
    std::vector<Gate> gates;

    // parse a circuit file (assumes valid syntax)
    static Circuit read(const std::string& path);

    // evaluate one vector with a queue of gates whose sources are ready
    // fresh values and scheduling state on every call
    std::string simulate(const std::string& input_vector) const;

private:
    // apply one Boolean operation to ready source values
    static int evaluate_gate(const Gate& gate, const std::unordered_map<int, int>& values);
};
