#pragma once

// VectorCounter: iterates through all integer vectors in hyperrectangle [vec_min, vec_max]
// Used to enumerate all points in a hyperrectangle for subset checking
// Example: [0,0] to [2,1] iterates: [0,0], [1,0], [2,0], [0,1], [1,1], [2,1]

#include <vector>
#include <stdexcept>
#include "../Math/VectorMath/VectorMath.hpp"

class VectorCounter {
    private:
    std::vector<int> vec_min;  // Lower bounds of hyperrectangle
    std::vector<int> vec_max;  // Upper bounds of hyperrectangle
    std::vector<int> vec;      // Current vector being iterated

    public:
    // Constructor: initialize counter to start at vec_min
    VectorCounter(std::vector<int> vec_min, std::vector<int> vec_max);

    // Advance to next vector in lexicographic order
    // Returns false when all vectors have been enumerated (counter overflowed)
    bool next();

    // Get current vector
    const std::vector<int>& get_vec() const;
};