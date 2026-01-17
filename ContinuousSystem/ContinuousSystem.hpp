#pragma once

// Base class for continuous-time dynamical systems
// Represents a system of the form: x_{k+1} = f(x_k, u_k, w_k)
// where x is state, u is control input, w is disturbance/uncertainty

#include <vector>
#include <unordered_map>

class ContinuousSystem {
    protected:
    unsigned int dim_x;  // Dimension of state space
    unsigned int dim_u;  // Dimension of control input space
    unsigned int dim_w;  // Dimension of disturbance space
    float tau;  // Time step for discrete-time evolution
    // Map from dimension index to (min_angle, max_angle) for periodic coordinates (e.g., angles)
    std::unordered_map<int, std::pair<float, float>> angles_idx;

    public:
    ContinuousSystem(unsigned int dim_x, unsigned int dim_u, unsigned int dim_w, float tau, std::unordered_map<int, std::pair<float, float>> angles_idx);

    // Getters for system dimensions
    unsigned int get_dim_x() const;
    unsigned int get_dim_u() const;
    unsigned int get_dim_w() const;
    const std::unordered_map<int, std::pair<float, float>>& get_angles_idx() const;

    // Validate that input vectors have correct dimensions
    bool is_valid_input(const std::vector<float>& x, const std::vector<float>& u, const std::vector<float>& w);

    // System dynamics: x_{k+1} = f(x_k, u_k, w_k)
    // Pure virtual function to be implemented by derived classes
    virtual std::vector<float> f(const std::vector<float>& x, const std::vector<float>& u, const std::vector<float>& w) = 0;
};