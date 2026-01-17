#pragma once

// 3D continuous model: mobile robot with position (x, y) and orientation (theta)
// State: [x, y, theta], Control: [v (linear velocity), omega (angular velocity)]
// Dynamics: x_{k+1} = x_k + tau * (cos(theta_k) * v_k + w_x)
//           y_{k+1} = y_k + tau * (sin(theta_k) * v_k + w_y)
//           theta_{k+1} = theta_k + tau * (omega_k + w_theta)

#include "ContinuousSystem.hpp"
#include <stdexcept>
#include <math.h>

class ContinuousModel3D : public ContinuousSystem {
    public:
    ContinuousModel3D(float tau, std::unordered_map<int, std::pair<float, float>> angles_idx);

    // Implement 3D unicycle dynamics with disturbances
    std::vector<float> f(const std::vector<float>& x, const std::vector<float>& u, const std::vector<float>& w) override;
};