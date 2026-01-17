#include "MultiStageBitMap.hpp"

// Constructor: allocate bitmap storage for nstages stages
// clear=true: zero-initialize all bits, clear=false: leave uninitialized (for copy operations)
MultiStageBitMap::MultiStageBitMap(std::vector<unsigned int> slice, size_t nstages, bool clear)
 : BitMap(slice), nstages(nstages) {
    data = new uint64_t*[nstages];
    
    // Allocate words for each stage
    for (size_t s = 0; s < nstages; s++) {
        if (clear) {
            data[s] = new uint64_t[nwords]();  // Zero-initialize
        } else {
            data[s] = new uint64_t[nwords];     // Uninitialized (will be copied)
        }
    }
}

//MultiStageBitMap(std::vector<unsigned int> slice, const std::vector<unsigned int>& arr);

MultiStageBitMap::MultiStageBitMap(const MultiStageBitMap& bitmap)
 : MultiStageBitMap(bitmap.get_slice(), bitmap.get_nstages(), false) {
    for (size_t s = 0; s < nstages; s++) {
        std::copy(bitmap.data[s], bitmap.data[s] + bitmap.nwords, data[s]);
    }
}

MultiStageBitMap::MultiStageBitMap(MultiStageBitMap&& bitmap) noexcept 
 : BitMap(std::move(bitmap.get_slice())), nstages(bitmap.get_nstages()), data{bitmap.data}{
    bitmap.data = nullptr;
    bitmap.nstages = 0;
    bitmap.n_ones = 0;
    bitmap.nwords = 0;
}

MultiStageBitMap& MultiStageBitMap::operator=(const MultiStageBitMap& bitmap) {
    if (this == &bitmap) return *this;

    for (size_t s = 0; s < nstages; ++s)
        delete[] data[s];
    delete[] data;

    slice = bitmap.get_slice();
    nwords = bitmap.get_nwords();
    n_ones = bitmap.get_n_ones();
    nstages = bitmap.get_nstages();

    data = new uint64_t*[nstages];
    for (size_t s = 0; s < nstages; s++) {
        data[s] = new uint64_t[nwords];
        std::copy(bitmap.data[s], bitmap.data[s] + bitmap.nwords, data[s]);
    }

    return *this;
}

MultiStageBitMap& MultiStageBitMap::operator=(MultiStageBitMap&& bitmap) noexcept {
    if (this == &bitmap) return *this;
    
    for (size_t s = 0; s < nstages; ++s)
        delete[] data[s];
    delete[] data;

    slice = std::move(bitmap.get_slice());
    nwords = bitmap.get_nwords();
    n_ones = bitmap.get_n_ones();
    nstages = bitmap.get_nstages();
    data = bitmap.data;

    bitmap.data = nullptr;
    bitmap.n_ones = 0;
    bitmap.nwords = 0;
    nstages = 0;
    return *this;
}

// Check if bitmap is empty across all stages
bool MultiStageBitMap::is_empty() const {
    return n_ones == 0;
}

// Check if element e is in the set at specified stage
bool MultiStageBitMap::contains(unsigned int e, size_t stage) const {
    if (e >= PI(slice) || stage >= nstages) {
        return false;  // Out of bounds
    }

    return BITMAP_GET(stage, e);
}

// Add element e to the set at specified stage
bool MultiStageBitMap::add(unsigned int e, size_t stage) {
    if (e >= PI(slice) || stage >= nstages) {
        return false;  // Out of bounds
    }

    // Only increment counter if element wasn't already in set
    if (!BITMAP_GET(stage, e)) n_ones++;

    BITMAP_SET1(stage, e);
    return true;
}

// Remove element e from the set at specified stage
bool MultiStageBitMap::remove(unsigned int e, size_t stage) {
    if (e >= PI(slice) || stage >= nstages) {
        return false;  // Out of bounds
    }

    // Only decrement counter if element was in set
    if (BITMAP_GET(stage, e)) n_ones--;

    BITMAP_SET0(stage, e);
    return true;
}

MultiStageBitMap bitmap_intersection(const MultiStageBitMap& a, const MultiStageBitMap& b) {
    if (a.get_nstages() != b.get_nstages() || a.get_slice() != b.get_slice() || a.get_nwords() != b.get_nwords()) {
        throw std::invalid_argument("Bitmaps does not have the same coniguration.");
    }

    MultiStageBitMap bitmap(a.get_slice(), a.get_nstages(), false);

    uint64_t w;
    size_t ones = 0;

    for (size_t s = 0; s < a.get_nstages(); s++) {
        for (size_t i = 0; i < a.get_nwords(); i++) {
            w = a.get_word(s, i) & b.get_word(s, i);
            bitmap.set_word(s, i, w);
            ones += __builtin_popcountll(w);
        }
    }

    bitmap.set_n_ones(ones);

    return bitmap;
}

MultiStageBitMap bitmap_union(const MultiStageBitMap& a, const MultiStageBitMap& b) {
    if (a.get_nstages() != b.get_nstages() || a.get_slice() != b.get_slice() || a.get_nwords() != b.get_nwords()) {
        throw std::invalid_argument("Bitmaps does not have the same coniguration.");
    }

    MultiStageBitMap bitmap(a.get_slice(), a.get_nstages(), false);

    uint64_t w;
    size_t ones = 0;

    for (size_t s = 0; s < a.get_nstages(); s++) {
        for (size_t i = 0; i < a.get_nwords(); i++) {
            w = a.get_word(s, i) | b.get_word(s, i);
            bitmap.set_word(s, i, w);
            ones += __builtin_popcountll(w);
        }
    }

    bitmap.set_n_ones(ones);

    return bitmap;
}

bool MultiStageBitMap::operator==(const MultiStageBitMap& bitmap) const {
    if (this->get_nstages() != bitmap.get_nstages() || this->get_slice() != bitmap.get_slice() || this->get_nwords() != bitmap.get_nwords() || this->get_n_ones() != bitmap.get_n_ones()) {
        return false;
    }

    for (size_t s = 0; s < nstages; s++) {
        for (size_t i = 0; i < nwords; i++) {
            if (this->data[s][i] != bitmap.get_word(s, i)) {
                return false;
            }
        }
    }

    return true;
}

bool MultiStageBitMap::operator!=(const MultiStageBitMap& bitmap) const {
    return !(*this == bitmap);
}

bool MultiStageBitMap::hyperrectangle_is_subset(const std::vector<int>& q_min, const std::vector<int>& q_max) const  {

}

std::vector<unsigned int> MultiStageBitMap::to_vector() const {

}

const uint64_t& MultiStageBitMap::get_word(size_t stage, size_t i) const {
    if (stage >= nstages || i >= nwords){
        throw std::out_of_range("word index out of bounds");
    }

    return data[stage][i];
}

void MultiStageBitMap::set_word(size_t stage, size_t i, uint64_t word) {
    if (stage >= nstages || i >= nwords){
        throw std::out_of_range("word index out of bounds");
    }

    data[stage][i] = word;
}

size_t MultiStageBitMap::get_nstages() const {
    return nstages;
}

MultiStageBitMap::~MultiStageBitMap() {
    for (size_t s = 0; s < nstages; s++) {
        delete[] data[s];
    }
    delete[] data;
}