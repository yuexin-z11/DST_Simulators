// deductive fault simulation (a fault = one whole net stuck at 0 or 1)
#pragma once

#include "dst/circuit.hpp"

#include <set>
#include <string>
#include <vector>

struct Fault
{
    int net;
    int stuck_at;

    // fixed order keeps result files reproducible and drops duplicates
    bool operator<(const Fault& other) const
    {
        return net < other.net || (net == other.net && stuck_at < other.stuck_at);
    }
    // lets tests compare whole fault sets
    bool operator==(const Fault& other) const
    {
        return net == other.net && stuck_at == other.stuck_at;
    }
};

// sets make union, intersection and difference direct
using FaultSet = std::set<Fault>;

// returns gate indices and throws on a cycle or a missing source
std::vector<std::size_t> gate_order(const Circuit& circuit);

// both stuck-at values for every net (PIs, POs and gate outputs)
FaultSet all_net_faults(const Circuit& circuit);

// read "Netno stuck-at-value" rows, e.g. "3 0"
// blank lines and an optional heading row are skipped
FaultSet read_fault_list(const std::string& path);

// throw if a requested fault is not in all_net_faults(circuit)
void validate_fault_list(const Circuit& circuit, const FaultSet& requested);

// deductive simulation of one vector: propagate fault lists in gate order
// returns the selected faults that reach any output
FaultSet detect_faults(const Circuit& circuit, const std::string& input_vector,
                       const FaultSet& selected_faults);

// union of detect_faults over a vector set
FaultSet detect_over_vectors(const Circuit& circuit,
                             const std::vector<std::string>& input_vectors,
                             const FaultSet& selected_faults);
