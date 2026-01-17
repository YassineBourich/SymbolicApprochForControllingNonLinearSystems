#pragma once

// Multi-stage bitmap: extends bitmap to multiple stages/layers
// Used for representing sets across multiple stages (e.g., in multi-step reachability)
// Each stage has its own bitmap with the same space dimensions

#include "../BitMap.hpp"
#include <vector>
#include <stdint.h>
#include <algorithm>
#include "../../VectorCounter/VectorCounter.hpp"
#include <stdexcept>
#include <iostream>

class MultiStageBitMap : public BitMap {
    private:
    uint64_t** data;  // 2D array: data[stage][word_index] for each stage
    size_t nstages;   // Number of stages/layers

    // Bit manipulation helpers for specific stage
    inline bool BITMAP_GET(size_t stage, size_t i) const {
        return (data[stage][i >> 6] >> (i & 63)) & 1ULL;
    }

    inline void BITMAP_SET1(size_t stage, size_t i) {
        data[stage][i >> 6] |= 1ULL << (i & 63);
    }

    inline void BITMAP_SET0(size_t stage, size_t i) {
        data[stage][i >> 6] &= ~(1ULL << (i & 63));
    }

    // Convert multi-dimensional index vector to linear index
    inline unsigned int vector_to_index(const std::vector<int>& v) const {
        unsigned int d = 0;
        int multiplier = 1;

        for (size_t i = 0; i < v.size(); i++) {
            d += v.at(i) * multiplier;
            multiplier *= slice.at(i);
        }

        return d;
    }

    public:
    MultiStageBitMap(std::vector<unsigned int> slice, size_t nstages, bool clear = true);

    //MultiStageBitMap(std::vector<unsigned int> slice, const std::vector<unsigned int>& arr);

    MultiStageBitMap(const MultiStageBitMap& bitmap);

    MultiStageBitMap(MultiStageBitMap&& bitmap) noexcept;

    MultiStageBitMap& operator=(const MultiStageBitMap& bitmap);
    
    MultiStageBitMap& operator=(MultiStageBitMap&& bitmap) noexcept;

    bool is_empty() const;

    bool contains(unsigned int e, size_t stage) const;

    bool add(unsigned int e, size_t stage);

    bool remove(unsigned int e, size_t stage);

    bool operator==(const MultiStageBitMap& bitmap) const;
    
    bool operator!=(const MultiStageBitMap& bitmap) const;

    bool hyperrectangle_is_subset(const std::vector<int>& q_min, const std::vector<int>& q_max) const ;

    std::vector<unsigned int> to_vector() const;

    const uint64_t& get_word(size_t stage, size_t i) const;

    void set_word(size_t stage, size_t i, uint64_t word);

    size_t get_nstages() const;

    ~MultiStageBitMap();
};


MultiStageBitMap bitmap_intersection(const MultiStageBitMap& a, const MultiStageBitMap& b);

MultiStageBitMap bitmap_union(const MultiStageBitMap& a, const MultiStageBitMap& b);