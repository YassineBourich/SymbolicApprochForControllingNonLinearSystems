#include "Reachability.hpp"

// Constructor for monotony-based reachability (no Jacobian matrices needed)
Reachability::Reachability(ContinuousSystem& model) : cont_model(model) {}

// Constructor for bounded Jacobian reachability (requires Jacobian matrices)
Reachability::Reachability(ContinuousSystem& model, std::function<Matrix(std::vector<float>)> Dx, std::function<Matrix(std::vector<float>)> Dw) : cont_model(model), Dx(Dx), Dw(Dw) {}

// Monotony-based reachability: evaluates system at corners of input hyperrectangle
// Assumes monotonicity: f(x_min, w_min) ≤ f(x, w) ≤ f(x_max, w_max) for all x, w
// This is a simple but potentially loose over-approximation
std::pair<std::vector<float>, std::vector<float>> Reachability::monotony_based_reachability(const std::vector<float>& x_min, const std::vector<float>& x_max, const std::vector<float>& u, const std::vector<float>& w_min, const std::vector<float>& w_max) {
    // Evaluate at lower corner: (x_min, w_min)
    std::vector<float> f_min = cont_model.f(x_min, u, w_min);
    // Evaluate at upper corner: (x_max, w_max)
    std::vector<float> f_max = cont_model.f(x_max, u, w_max);

    std::pair<std::vector<float>, std::vector<float>> p(f_min, f_max);
    return p;
}
    
// Bounded Jacobian reachability: uses first-order Taylor expansion with Jacobian bounds
// More accurate than monotony-based method when Jacobian bounds are tight
// Based on: f(x,w) ≈ f(x*,w*) + Dx*(x-x*) + Dw*(w-w*)
std::pair<std::vector<float>, std::vector<float>> Reachability::bounded_jacobian_reachability(const std::vector<float>& x_min, const std::vector<float>& x_max, const std::vector<float>& u, const std::vector<float>& w_min, const std::vector<float>& w_max) {
    if (!Dx || !Dw) {
        throw std::invalid_argument("Dx or Dw must be defined.");
    }

    // Center point of input hyperrectangle
    std::vector<float> x_star = 0.5 * (x_max + x_min);
    std::vector<float> w_star = 0.5 * (w_max + w_min);

    // Half-widths of input hyperrectangle
    std::vector<float> dx = 0.5 * (x_max - x_min);
    std::vector<float> dw = 0.5 * (w_max - w_min);

    // Evaluate system at center point
    std::vector<float> f_star = cont_model.f(x_star, u, w_star);

    // Compute margin using Jacobian bounds: |Dx|*|dx| + |Dw|*|dw|
    std::vector<float> margin = Dx(u) * dx + Dw(u) * dw;

    // Over-approximate reachable set as [f_star - margin, f_star + margin]
    std::vector<float> f_min = f_star - margin;
    std::vector<float> f_max = f_star + margin;

    std::pair<std::vector<float>, std::vector<float>> p(f_min, f_max);
    return p;
}

// Main interface: dispatches to appropriate reachability method
std::pair<std::vector<float>, std::vector<float>> Reachability::get_reachable_region(const std::vector<float>& x_min, const std::vector<float>& x_max, const std::vector<float>& u, const std::vector<float>& w_min, const std::vector<float>& w_max, REACHABILITY_METHOD rm) {
    if (rm == MONOTONY_BASED_REACHABILITY) {
        return monotony_based_reachability(x_min, x_max, u, w_min, w_max);
    } else if (rm == BOUNDED_JACOBIAN_REACHABILITY) {
        return bounded_jacobian_reachability(x_min, x_max, u, w_min, w_max);
    } else {
        throw std::invalid_argument("Non supported reachability method.");
    }
}