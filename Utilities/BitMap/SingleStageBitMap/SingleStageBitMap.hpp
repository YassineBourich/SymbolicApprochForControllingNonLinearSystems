#pragma once

// Single-stage bitmap: efficient set representation for symbolic states/commands
// Uses bit arrays to represent membership in a set
// Optimized for set operations (union, intersection, subset checking)

#include "../BitMap.hpp"
#include <vector>
#include <unordered_map>
#include <stdint.h>
#include <algorithm>
#include "../../VectorCounter/VectorCounter.hpp"
#include <stdexcept>
#include <iostream>

class SingleStageBitMap : public BitMap {
    private:
    uint64_t* data;  // Array of 64-bit words storing the bitmap

    // Bit manipulation helpers: get/set bits using word index and bit position
    // i >> 6: word index (divide by 64), i & 63: bit position within word (mod 64)
    inline bool BITMAP_GET(size_t i) const {
        return (data[i >> 6] >> (i & 63)) & 1ULL;
    }

    inline void BITMAP_SET1(size_t i) {
        data[i >> 6] |= 1ULL << (i & 63);
    }

    inline void BITMAP_SET0(size_t i) {
        data[i >> 6] &= ~(1ULL << (i & 63));
    }

    // Convert multi-dimensional index vector to linear index
    // Uses row-major ordering: index = v[0] + v[1]*slice[0] + v[2]*slice[0]*slice[1] + ...
    inline unsigned int vector_to_index(const std::vector<int>& v) const {
        size_t n = v.size();
        unsigned int d = 0;

        unsigned int multiplier = 1;
        for (size_t i = 0; i < n; i++) {
            d += v[i] * multiplier;
            multiplier *= slice[i];
        }

        return d;
    }

    public:
    // Constructor: create empty bitmap (or optionally zero-initialized)
    SingleStageBitMap(std::vector<unsigned int> slice, bool clear = true);

    // Constructor: create bitmap from list of elements
    SingleStageBitMap(std::vector<unsigned int> slice, const std::vector<unsigned int>& arr);

    // Copy constructor
    SingleStageBitMap(const SingleStageBitMap& bitmap);

    // Move constructor
    SingleStageBitMap(SingleStageBitMap&& bitmap) noexcept;

    // Copy assignment
    SingleStageBitMap& operator=(const SingleStageBitMap& bitmap);
    
    // Move assignment
    SingleStageBitMap& operator=(SingleStageBitMap&& bitmap) noexcept;

    // Check if bitmap is empty (no elements in set)
    bool is_empty() const;

    // Check if element e is in the set
    bool contains(unsigned int e) const;

    // Add element e to the set
    bool add(unsigned int e);

    // Remove element e from the set
    bool remove(unsigned int e);

    // Equality comparison: check if two bitmaps represent the same set
    bool operator==(const SingleStageBitMap& bitmap) const;
    
    // Inequality comparison
    bool operator!=(const SingleStageBitMap& bitmap) const;

    // Check if hyperrectangle [q_min, q_max] is subset of this bitmap
    // Iterates through all points in the hyperrectangle
    bool hyperrectangle_is_subset(const std::vector<int>& q_min, const std::vector<int>& q_max) const ;
    
    // Check if hyperrectangle is subset (with automaton state transformation)
    // Used in product space operations for automaton-based controllers
    bool hyperrectangle_is_subset(const std::vector<int>& q_min, const std::vector<int>& q_max, unsigned int psi, std::unordered_map<unsigned int, unsigned int>& h1) const ;

    // Convert bitmap to vector of element indices
    std::vector<unsigned int> to_vector() const;

    // Get word at index i (for efficient bulk operations)
    const uint64_t& get_word(size_t i) const;

    // Set word at index i (for efficient bulk operations)
    void set_word(size_t i, uint64_t word);

    ~SingleStageBitMap();
};


SingleStageBitMap bitmap_intersection(const SingleStageBitMap& a, const SingleStageBitMap& b);

SingleStageBitMap bitmap_union(const SingleStageBitMap& a, const SingleStageBitMap& b);