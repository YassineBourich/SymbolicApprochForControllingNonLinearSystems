#include "BitMap.hpp"

// Constructor: initialize bitmap with given space dimensions
// nwords = ceil(total_elements / 64) since we use 64-bit words
BitMap::BitMap(std::vector<unsigned int> slice) : slice(slice), nwords((PI(slice) + 63) / 64), n_ones(0) {
}

size_t BitMap::get_nwords() const {
    return nwords;
}

size_t BitMap::get_n_ones() const {
    return n_ones;
}

const std::vector<unsigned int>& BitMap::get_slice() const {
    return slice;
}

void BitMap::set_n_ones(size_t v) {
    this->n_ones = v;
}