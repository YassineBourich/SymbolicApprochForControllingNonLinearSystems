#include "Matrix.hpp"

// Constructor: create n x m matrix initialized to zeros
Matrix::Matrix(int n, int m) : M(n, std::vector<float>(m, 0.0f)) {}

// Get number of rows
int Matrix::rows() {return M.size();}

// Get number of columns
int Matrix::cols() {return M[0].size();}

float Matrix::get(size_t i, size_t j) {
    if(i < 0 || i >= M.size() || j < 0 || j >= M[0].size())
        throw std::out_of_range("Matrix indices out of bounds");
    return M[i][j];
}

void Matrix::set(size_t i, size_t j, float value) {
    if(i < 0 || i >= M.size() || j < 0 || j >= M[0].size())
        throw std::out_of_range("Matrix indices out of bounds");
    M[i][j] = value;
}

float& Matrix::operator()(size_t i, size_t j) {
    if (i < 0 || i >= M.size() || j < 0 || j >= M[0].size())
        throw std::out_of_range("Matrix indices out of bounds");
    return M[i][j];
}
    
const float& Matrix::operator()(size_t i, size_t j) const {
    if (i < 0 || i >= M.size() || j < 0 || j >= M[0].size())
        throw std::out_of_range("Matrix indices out of bounds");
    return M[i][j];
}

// Matrix-vector multiplication: result = M * v
// Standard matrix multiplication: result[i] = sum_j M[i][j] * v[j]
std::vector<float> Matrix::operator*(const std::vector<float>& v) {
    if (v.size() != M[0].size())
        throw std::invalid_argument("Vector size does not match matrix columns");
    
    std::vector<float> result(M.size(), 0.0f);
    for (size_t i = 0; i < M.size(); ++i)
        for (size_t j = 0; j < M[0].size(); ++j)
            result[i] += M[i][j] * v[j];
    return result;
}