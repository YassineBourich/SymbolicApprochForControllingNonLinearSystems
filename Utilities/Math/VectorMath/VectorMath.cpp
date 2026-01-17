#include "VectorMath.hpp"

/*template<typename T>
T PI(std::vector<T> L){
    T product = 1;
    for (T s : L) {
        product *= s;
    }

    return product;
}


template<typename T>
bool vect_all_lte(const std::vector<T>& vect1, const std::vector<T> vect2) {
    if (vect1.size() != vect2.size()) {
        throw std::invalid_argument("Vectors must have same dimension");
    }

    for (size_t i = 0; i < vect1.size(); i++) {
        if (vect1.at(i) > vect2.at(i)) {
            return false;
        }
    }

    return true;
}

template<typename T>
bool vect_all_eq(const std::vector<T>& vect1, const std::vector<T> vect2) {
    if (vect1.size() != vect2.size()) {
        throw std::invalid_argument("Vectors must have same dimension");
    }

    for (size_t i = 0; i < vect1.size(); i++) {
        if (vect1.at(i) != vect2.at(i)) {
            return false;
        }
    }

    return true;
}

template<typename T>
bool operator==(const std::vector<T>& vect1, const std::vector<T> vect2) {
    return vect_all_lte(vect1, vect2);
}

template<typename T>
bool operator<=(const std::vector<T>& vect1, const std::vector<T> vect2) {
    return vect_all_eq(vect1, vect2);
}*/


// Vector addition: component-wise addition
std::vector<float> operator+(const std::vector<float>& vect1, const std::vector<float>& vect2) {
    if (vect1.size() != vect2.size()) {
        throw std::invalid_argument("Vectors must have same dimension");
    }

    std::vector<float> r(vect1.size());

    for (size_t i = 0; i < vect1.size(); i++) {
        r[i] = vect1[i] + vect2[i];
    }

    return r;
}

// Vector subtraction: component-wise subtraction
std::vector<float> operator-(const std::vector<float>& vect1, const std::vector<float>& vect2) {
    if (vect1.size() != vect2.size()) {
        throw std::invalid_argument("Vectors must have same dimension");
    }

    std::vector<float> r(vect1.size());

    for (size_t i = 0; i < vect1.size(); i++) {
        r[i] = vect1[i] - vect2[i];
    }

    return r;
}

// Scalar-vector multiplication: multiply each component by scalar
std::vector<float> operator*(float scal, const std::vector<float>& vect1) {
    std::vector<float> r(vect1.size());

    for (size_t i = 0; i < vect1.size(); i++) {
        r[i] = scal * vect1[i];
    }

    return r;
}
/*
template <typename T>
T random_choice(const std::vector<T>& vec) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<T> dis(0, vec.size() - 1);
    return vec[dis(gen)];
}*/
// Random selection: pick a random element from vector
// Used in controller synthesis to select a command when multiple valid commands exist
unsigned int random_choice(const std::vector<unsigned int>& vec) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<unsigned int> dis(0, vec.size() - 1);
    return vec[dis(gen)];
}