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
};

using FaultSet = std::set<Fault>;

// Enumerate both stuck-at values for every primary-input and gate-output net.
FaultSet all_net_faults(const Circuit& circuit);

// Read lines of "Netno stuck-at-value" data, e.g. "3 0". The heading is optional.
// TODO: reject fault sites that are absent from the loaded circuit before a run.
FaultSet read_fault_list(const std::string& path);

// Return selected faults observed at an output for one input vector.
// TODO: implement good-value evaluation and deductive fault-list propagation.
FaultSet detect_faults(const Circuit& circuit, const std::string& input_vector,
                       const FaultSet& selected_faults);

// Union detected faults over a vector set. Keep this result separate from
// per-vector detection so random coverage can be sampled after each test.
FaultSet detect_over_vectors(const Circuit& circuit,
                             const std::vector<std::string>& input_vectors,
                             const FaultSet& selected_faults);
