#pragma once

// Fault selection and deductive simulation interfaces.
// A fault identifies one complete net stuck at a constant value. Fanout
// branches are not separate fault sites in this model.
#include "circuit.hpp"

#include <set>
#include <string>
#include <vector>

struct Fault {
    int net;
    int stuck_at;

    // Stable ordering keeps result files reproducible and removes duplicates.
    bool operator<(const Fault& other) const {
        return net < other.net || (net == other.net && stuck_at < other.stuck_at);
    }
    bool operator==(const Fault& other) const {
        return net == other.net && stuck_at == other.stuck_at;
    }
};

// Fault lists are sets so union, intersection, and difference are direct.
using FaultSet = std::set<Fault>;

// STEP 1: Enumerate both stuck-at values for every net in the circuit.
FaultSet all_net_faults(const Circuit& circuit);

// STEP 2: Read lines of "Netno stuck-at-value" data, e.g. "3 0".
FaultSet read_fault_list(const std::string& path);

// STEP 2: Reject requested faults whose net is not in the circuit.
void validate_fault_list(const Circuit& circuit, const FaultSet& requested);

// STEPS 3-5: Return selected faults observed at any output for one vector.
FaultSet detect_faults(const Circuit& circuit, const std::string& input_vector,
                       const FaultSet& selected_faults);

// STEP 6: Union detected faults over a vector set.
FaultSet detect_over_vectors(const Circuit& circuit,
                             const std::vector<std::string>& input_vectors,
                             const FaultSet& selected_faults);
