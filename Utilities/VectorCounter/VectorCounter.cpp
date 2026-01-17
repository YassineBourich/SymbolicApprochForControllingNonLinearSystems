#include "VectorCounter.hpp"

// Constructor: initialize counter starting at vec_min
// Validates that vec_min <= vec_max component-wise
VectorCounter::VectorCounter(std::vector<int> vec_min, std::vector<int> vec_max)
 : vec_min(vec_min), vec_max(vec_max), vec(vec_min) {
    if (vec_min.size() != vec_max.size()) {
        throw std::invalid_argument("Vector counter has vectors of different sizes.");
    }
    if (vec_min.size() == 0) {
        throw std::invalid_argument("Vectors must not be empty.");
    }
    if (!(vec_min <= vec_max)) {
        throw std::invalid_argument("Vec_min have to be less than Vec_max.");
    }
}

// Advance counter to next vector in lexicographic order
// Works like an odometer: increment least significant digit, carry over when it exceeds max
// Returns false when counter overflows (all vectors enumerated)
bool VectorCounter::next() {
    size_t n = vec.size();
    vec[0]++;  // Increment least significant dimension

    // Handle carry-over: if dimension exceeds max, reset to min and increment next dimension
    for (size_t i = 0; i < n - 1; i++) {
        if (vec[i] > vec_max[i]) {
            vec[i] = vec_min[i];
            vec[i + 1]++;
        }
    }

    // Return false if most significant dimension overflowed (enumeration complete)
    return vec[n - 1] <= vec_max[n - 1];
}

const std::vector<int>& VectorCounter::get_vec() const {
    return vec;
}