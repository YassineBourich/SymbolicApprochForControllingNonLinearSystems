#pragma once

// KSI: Discretized state space (symbolic states)
// Maps continuous states to discrete symbolic states (partitions)

#include "DiscretSpace.hpp"
#include <vector>

class KSI : public DiscretSpace {
    public:
    using DiscretSpace::DiscretSpace;

    // Check if continuous state x is within the discretization grid bounds
    bool in_grid(const std::vector<float>& x);

    // Quantization function: maps continuous state x to symbolic state index ksi
    unsigned int q(const std::vector<float>& x);

    // Get continuous bounds [min, max] of the partition corresponding to symbolic state ksi
    std::pair<std::vector<float>, std::vector<float>> getPartitionMinAndMax(unsigned int ksi);
};