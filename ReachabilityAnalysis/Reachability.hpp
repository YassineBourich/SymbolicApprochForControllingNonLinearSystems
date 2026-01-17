#pragma once

// Reachability analysis tools for computing over-approximations of reachable sets
// Given initial set [x_min, x_max], control u, and disturbance set [w_min, w_max],
// computes an over-approximation of the reachable set f([x_min, x_max], u, [w_min, w_max])

#include "../ContinuousSystem/ContinuousSystem.hpp"
#include <functional>
#include "../Utilities/Math/MatrixMath/Matrix.hpp"
#include "../Utilities/Math/VectorMath/VectorMath.hpp"
#include <stdexcept>

#define MONOTONY_BASED_REACHABILITY 0  // Simple method: assumes monotonicity
#define BOUNDED_JACOBIAN_REACHABILITY 1  // Uses Jacobian bounds for tighter approximations

typedef short REACHABILITY_METHOD;

class Reachability {
    private:
    ContinuousSystem& cont_model;  // Reference to continuous system dynamics
    // Jacobian matrices: Dx = df/dx, Dw = df/dw (for bounded Jacobian method)
    std::function<Matrix(std::vector<float>)> Dx;
    std::function<Matrix(std::vector<float>)> Dw;

    public:
    // Constructor without Jacobian matrices (for monotony-based method only)
    Reachability(ContinuousSystem& model);
    // Constructor with Jacobian matrices (for bounded Jacobian method)
    Reachability(ContinuousSystem& model, std::function<Matrix(std::vector<float>)> Dx, std::function<Matrix(std::vector<float>)> Dw);

    // Monotony-based reachability: assumes f is monotone, evaluates at corners
    // Returns over-approximation [f_min, f_max] of reachable set
    std::pair<std::vector<float>, std::vector<float>> monotony_based_reachability(const std::vector<float>& x_min, const std::vector<float>& x_max, const std::vector<float>& u, const std::vector<float>& w_min, const std::vector<float>& w_max);
    
    // Bounded Jacobian reachability: uses Jacobian bounds for tighter over-approximation
    // Based on: f(x,w) ≈ f(x*,w*) + Dx*(x-x*) + Dw*(w-w*)
    // Returns over-approximation [f_min, f_max] of reachable set
    std::pair<std::vector<float>, std::vector<float>> bounded_jacobian_reachability(const std::vector<float>& x_min, const std::vector<float>& x_max, const std::vector<float>& u, const std::vector<float>& w_min, const std::vector<float>& w_max);

    // Main interface: compute reachable region using specified method
    // Returns pair (f_min, f_max) representing hyperrectangle over-approximation
    std::pair<std::vector<float>, std::vector<float>> get_reachable_region(const std::vector<float>& x_min, const std::vector<float>& x_max, const std::vector<float>& u, const std::vector<float>& w_min, const std::vector<float>& w_max, REACHABILITY_METHOD rm);
};