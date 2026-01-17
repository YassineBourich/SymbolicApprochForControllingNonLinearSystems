#include "Model_3D.hpp"

// Constructor: 3D system with 3 states, 2 controls, 3 disturbances
ContinuousModel3D::ContinuousModel3D(float tau, std::unordered_map<int, std::pair<float, float>> angles_idx) : ContinuousSystem(3, 2, 3, tau, angles_idx) {}

// 3D unicycle dynamics: x = [x, y, theta], u = [v, omega], w = [w_x, w_y, w_theta]
std::vector<float> ContinuousModel3D::f(const std::vector<float>& x, const std::vector<float>& u, const std::vector<float>& w) {
    if (!is_valid_input(x, u, w)) {
        throw std::invalid_argument("On argument of the model function does not match the required dimension.");
    }

    std::vector<float> xtp1(dim_x);

    // x position: x_{k+1} = x_k + tau * (cos(theta_k) * v_k + w_x)
    xtp1[0] = x[0] + tau * (cos(x[2]) * u[0] + w[0]);
    // y position: y_{k+1} = y_k + tau * (sin(theta_k) * v_k + w_y)
    xtp1[1] = x[1] + tau * (sin(x[2]) * u[0] + w[1]);
    // orientation: theta_{k+1} = theta_k + tau * (omega_k + w_theta)
    xtp1[2] = x[2] + tau * (u[1] + w[2]);

    return xtp1;
}