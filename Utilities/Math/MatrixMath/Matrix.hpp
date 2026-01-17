#pragma once

// Matrix class for linear algebra operations
// Used in reachability analysis for Jacobian-based over-approximations

#include <vector>
#include <stdexcept>

class Matrix {
    private:
    std::vector<std::vector<float>> M;  // Matrix data stored as 2D vector

    public:
    // Constructor: create n x m matrix (zero-initialized)
    Matrix(int n, int m);

    // Get number of rows
    int rows();
    // Get number of columns
    int cols();

    // Get element at (i, j) with bounds checking
    float get(size_t i, size_t j);

    // Set element at (i, j) with bounds checking
    void set(size_t i, size_t j, float value);

    // Access element at (i, j) (no bounds checking, for efficiency)
    float& operator()(size_t i, size_t j);
    
    // Const access element at (i, j)
    const float& operator()(size_t i, size_t j) const;

    // Matrix-vector multiplication: M * v
    std::vector<float> operator*(const std::vector<float>& v);
};