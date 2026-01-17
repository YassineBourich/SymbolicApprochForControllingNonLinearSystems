#pragma once

// Vector math utilities: operations on vectors and helper functions
// Used throughout the codebase for state, control, and disturbance vectors

#include <vector>
#include <stdexcept>
#include <random>
#include <iostream>

// Compute product of all elements in vector L
// Used to compute total number of discrete elements: PI([Nx, Ny, Nz]) = Nx * Ny * Nz
template<typename T>
T PI(std::vector<T> L){
    T product = 1;
    for (T s : L) {
        product *= s;
    }

    return product;
}

// Check if all elements of vect1 are less than or equal to corresponding elements of vect2
// Component-wise comparison: vect1 <= vect2 (element-wise)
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

// Check if all elements of vect1 equal corresponding elements of vect2
// Component-wise equality: vect1 == vect2 (element-wise)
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

// Vector equality operator: component-wise equality
template<typename T>
bool operator==(const std::vector<T>& vect1, const std::vector<T> vect2) {
    return vect_all_eq(vect1, vect2);
}

// Vector less-than-or-equal operator: component-wise comparison
template<typename T>
bool operator<=(const std::vector<T>& vect1, const std::vector<T> vect2) {
    return vect_all_lte(vect1, vect2);
}

std::vector<float> operator+(const std::vector<float>& vect1, const std::vector<float>& vect2);

std::vector<float> operator-(const std::vector<float>& vect1, const std::vector<float>& vect2);

std::vector<float> operator*(float scal, const std::vector<float>& vect1);

unsigned int random_choice(const std::vector<unsigned int>& vec);