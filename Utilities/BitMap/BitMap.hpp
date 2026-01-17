#pragma once

// Base class for bitmap data structures
// Bitmaps efficiently represent sets of discrete elements using bit arrays
// Used to store sets of symbolic states/commands in controller synthesis

#include <stdint.h>
#include <vector>
#include "../Math/VectorMath/VectorMath.hpp"

class BitMap {
    protected:
    std::vector<unsigned int> slice;  // Dimensions of the space (e.g., [Nx, Ny, Nz])
    size_t nwords;                    // Number of 64-bit words needed to store bitmap
    size_t n_ones;                    // Number of set bits (elements in the set)
    public:
    BitMap(std::vector<unsigned int> slice);

    // Getters
    size_t get_nwords() const;        // Get number of words in bitmap
    size_t get_n_ones() const;       // Get number of elements in set
    const std::vector<unsigned int>& get_slice() const;  // Get space dimensions

    // Setters
    void set_n_ones(size_t v);        // Set count of elements (for efficiency)
};