#include "SingleStageBitMap.hpp"

// Constructor: allocate bitmap storage
// clear=true: zero-initialize all bits, clear=false: leave uninitialized (for copy operations)
SingleStageBitMap::SingleStageBitMap(std::vector<unsigned int> slice, bool clear) : BitMap(slice) {
    if (clear) {
        data = new uint64_t[nwords]();  // Zero-initialize
    } else {
        data = new uint64_t[nwords];     // Uninitialized (will be copied)
    }
}

// Constructor: create bitmap from list of elements
SingleStageBitMap::SingleStageBitMap(std::vector<unsigned int> slice, const std::vector<unsigned int>& arr) : SingleStageBitMap(slice) {
    // Set bits for all elements in the array
    for (size_t i = 0; i < arr.size(); i++) {
        BITMAP_SET1(arr[i]);
        n_ones++;
    }
}

SingleStageBitMap::SingleStageBitMap(const SingleStageBitMap& bitmap) : SingleStageBitMap(bitmap.get_slice(), false) {
    std::copy(bitmap.data, bitmap.data + bitmap.nwords, data);
}

SingleStageBitMap::SingleStageBitMap(SingleStageBitMap&& bitmap) noexcept : BitMap(std::move(bitmap.get_slice())), data(bitmap.data) {
    this->n_ones = bitmap.get_n_ones();
    bitmap.data = nullptr;
    bitmap.n_ones = 0;
    bitmap.nwords = 0;
}

SingleStageBitMap& SingleStageBitMap::operator=(const SingleStageBitMap& bitmap) {
    if (this == &bitmap) return *this;

    delete[] data;

    slice = bitmap.get_slice();
    nwords = bitmap.get_nwords();
    n_ones = bitmap.get_n_ones();

    data = new uint64_t[nwords];

    std::copy(bitmap.data, bitmap.data + bitmap.nwords, data);
    return *this;
}
    
SingleStageBitMap& SingleStageBitMap::operator=(SingleStageBitMap&& bitmap) noexcept {
    if (this == &bitmap) return *this;

    delete[] data;

    slice = std::move(bitmap.get_slice());
    nwords = bitmap.nwords;
    n_ones = bitmap.n_ones;
    data = bitmap.data;

    bitmap.data = nullptr;
    bitmap.n_ones = 0;
    bitmap.nwords = 0;
    return *this;
}

// Check if bitmap is empty (no elements in set)
bool SingleStageBitMap::is_empty() const {
    return n_ones == 0;
}

// Check if element e is in the set
bool SingleStageBitMap::contains(unsigned int e) const {
    if (e >= PI(slice)) {
        return false;  // Out of bounds
    }

    return BITMAP_GET(e);
}

// Add element e to the set
bool SingleStageBitMap::add(unsigned int e) {
    if (e >= PI(slice)) {
        return false;  // Out of bounds
    }

    // Only increment counter if element wasn't already in set
    if (!BITMAP_GET(e)) n_ones++;

    BITMAP_SET1(e);
    return true;
}

// Remove element e from the set
bool SingleStageBitMap::remove(unsigned int e) {
    if (e >= PI(slice)) {
        return false;  // Out of bounds
    }

    // Only decrement counter if element was in set
    if (BITMAP_GET(e)) n_ones--;

    BITMAP_SET0(e);
    return true;
}

// Compute intersection of two bitmaps: elements in both a and b
// Efficiently uses bitwise AND on word level
SingleStageBitMap bitmap_intersection(const SingleStageBitMap& a, const SingleStageBitMap& b) {
    if (a.get_slice() != b.get_slice() || a.get_nwords() != b.get_nwords()) {
        throw std::invalid_argument("Bitmaps does not have the same coniguration.");
    }

    SingleStageBitMap bitmap(a.get_slice(), false);

    uint64_t w;
    size_t ones = 0;

    // Perform bitwise AND on each word, count set bits
    for (size_t i = 0; i < a.get_nwords(); i++) {
        w = a.get_word(i) & b.get_word(i);
        bitmap.set_word(i, w);
        ones += __builtin_popcountll(w);  // Count set bits in word
    }

    bitmap.set_n_ones(ones);

    return bitmap;
}

// Compute union of two bitmaps: elements in a or b
// Efficiently uses bitwise OR on word level
SingleStageBitMap bitmap_union(const SingleStageBitMap& a, const SingleStageBitMap& b) {
    if (a.get_slice() != b.get_slice() || a.get_nwords() != b.get_nwords()) {
        throw std::invalid_argument("Bitmaps does not have the same coniguration.");
    }

    SingleStageBitMap bitmap(a.get_slice(), false);

    uint64_t w;
    size_t ones = 0;

    // Perform bitwise OR on each word, count set bits
    for (size_t i = 0; i < a.get_nwords(); i++) {
        w = a.get_word(i) | b.get_word(i);
        bitmap.set_word(i, w);
        ones += __builtin_popcountll(w);  // Count set bits in word
    }

    bitmap.set_n_ones(ones);

    return bitmap;
}

bool SingleStageBitMap::operator==(const SingleStageBitMap& bitmap) const {
    if (this->get_slice() != bitmap.get_slice() || this->get_nwords() != bitmap.get_nwords() || this->get_n_ones() != bitmap.get_n_ones()) {
        return false;
    }

    for (size_t i = 0; i < bitmap.get_nwords(); i++) {
        if (this->data[i] != bitmap.get_word(i)) {
            return false;
        }
    }

    return true;
}

bool SingleStageBitMap::operator!=(const SingleStageBitMap& bitmap) const {
    return !(*this == bitmap);
}

// Check if hyperrectangle [q_min, q_max] is subset of this bitmap
// Iterates through all points in the hyperrectangle and checks membership
bool SingleStageBitMap::hyperrectangle_is_subset(const std::vector<int>& q_min, const std::vector<int>& q_max) const  {
    if (q_min.size() != slice.size() || q_max.size() != slice.size()) {
        throw std::invalid_argument("Vectors size does not match the bitmap slicing.");
    }

    // Use VectorCounter to iterate through all points in hyperrectangle
    VectorCounter vec_counter(q_min, q_max);

    do {
        // If any point in hyperrectangle is not in bitmap, return false
        if (!BITMAP_GET(vector_to_index(vec_counter.get_vec()))) {
            return false;
        }
    } while (vec_counter.next());

    return true;  // All points are in bitmap
}

bool SingleStageBitMap::hyperrectangle_is_subset(const std::vector<int>& q_min, const std::vector<int>& q_max, unsigned int psi, std::unordered_map<unsigned int, unsigned int>& h1) const  {
    if (q_min.size() != slice.size()-1 || q_max.size() != slice.size()-1) {
        throw std::invalid_argument("Vectors size does not match the bitmap slicing.");
    }

    VectorCounter vec_counter(q_min, q_max);
    std::vector<int> v;
    unsigned int psi_tp1;
    do {
        v = vec_counter.get_vec();
        v.push_back(psi);
        psi_tp1 = h1[vector_to_index(v)];
        v.at(v.size() - 1) = psi_tp1;
        if (!BITMAP_GET(vector_to_index(v))) {
            return false;
        }
    } while (vec_counter.next());

    return true;
}

// Convert bitmap to vector of element indices
// Returns list of all elements that are in the set
std::vector<unsigned int> SingleStageBitMap::to_vector() const {
    std::vector<unsigned int> elements;

    // Iterate through all possible indices and collect set bits
    for (size_t e = 0; e < PI(slice); e++) {
        if (BITMAP_GET(e)) {
            //std::cout << "1 is in " << e << std::endl;
            elements.push_back(e);
        }
    }

    return elements;
}

const uint64_t& SingleStageBitMap::get_word(size_t i) const {
    if (i >= nwords){
        throw std::out_of_range("word index out of bounds");
    }
    return data[i];
}

void SingleStageBitMap::set_word(size_t i, uint64_t word) {
    if (i >= nwords){
        throw std::out_of_range("word index out of bounds");
    }

    data[i] = word;
}

SingleStageBitMap::~SingleStageBitMap() {
    delete[] data;
}