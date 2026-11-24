#pragma once

// Fault selection and deductive simulation interfaces.
// A fault identifies one complete net stuck at a constant value. Fanout
// branches are not separate fault sites in this model.
#include "circuit.hpp"

#include <set>
#include <string>
#include <vector>

struct Fault
{
    int net;
    int stuck_at;

    // Stable ordering keeps result files reproducible and removes duplicates.
    bool operator<(const Fault& other) const
    {
        return net < other.net || (net == other.net && stuck_at < other.stuck_at);
    }
    // Lets tests compare whole fault sets.
    bool operator==(const Fault& other) const
    {
        return net == other.net && stuck_at == other.stuck_at;
    }
};

// Fault lists are sets so union, intersection, and difference are direct.
using FaultSet = std::set<Fault>;

// returns gate indices and throws on a cycle or a missing source
std::vector<std::size_t> gate_order(const Circuit& circuit);

// Enumerate both stuck-at values for every net: primary inputs, primary
// outputs, and gate outputs.
FaultSet all_net_faults(const Circuit& circuit);

// Read lines of "Netno stuck-at-value" data, e.g. "3 0". Blank lines and an
// initial "Netno stuck-at-value" heading are skipped.
FaultSet read_fault_list(const std::string& path);

// Throw if a requested fault is not in all_net_faults(circuit).
void validate_fault_list(const Circuit& circuit, const FaultSet& requested);

// Deductive simulation of one vector: propagate fault lists through the gates
// in dependency order and return the selected faults that reach any output.
FaultSet detect_faults(const Circuit& circuit, const std::string& input_vector,
                       const FaultSet& selected_faults);

// Union of detect_faults over a vector set.
FaultSet detect_over_vectors(const Circuit& circuit,
                             const std::vector<std::string>& input_vectors,
                             const FaultSet& selected_faults);
