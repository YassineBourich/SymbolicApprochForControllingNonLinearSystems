#pragma once

// 2D continuous model: simple double integrator in 2D
// State: [x, y], Control: [u_x, u_y]
// Dynamics: x_{k+1} = x_k + tau * (u_x + w_x)
//           y_{k+1} = y_k + tau * (u_y + w_y)

#include "ContinuousSystem.hpp"
#include <stdexcept>
#include <math.h>

class ContinuousModel2D : public ContinuousSystem {
    public:
    ContinuousModel2D(float tau);

    // Implement 2D double integrator dynamics with disturbances
    std::vector<float> f(const std::vector<float>& x, const std::vector<float>& u, const std::vector<float>& w) override;
};