#pragma once

// SIGMA: Discretized input/control space (symbolic commands)
// Maps discrete symbolic commands to continuous control values

#include "DiscretSpace.hpp"
#include <stdexcept>

class SIGMA : public DiscretSpace {
    public:
    using DiscretSpace::DiscretSpace;

    // Dequantization function: maps symbolic command sigma to continuous control value
    // Returns the representative control value (e.g., center) of the partition
    std::vector<float> p(unsigned int sigma);
};