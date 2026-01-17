#include "Model_2D.hpp"

// Constructor: 2D system with 2 states, 2 controls, 2 disturbances (no periodic angles)
ContinuousModel2D::ContinuousModel2D(float tau) : ContinuousSystem(2, 2, 2, tau, std::unordered_map<int, std::pair<float, float>>()) {}

// 2D double integrator dynamics: x = [x, y], u = [u_x, u_y], w = [w_x, w_y]
std::vector<float> ContinuousModel2D::f(const std::vector<float>& x, const std::vector<float>& u, const std::vector<float>& w) {
    if (!is_valid_input(x, u, w)) {
        throw std::invalid_argument("On argument of the model function does not match the required dimension.");
    }

    std::vector<float> xtp1(dim_x);

    // x position: x_{k+1} = x_k + tau * (u_x + w_x)
    xtp1[0] = x[0] + tau * (u[0] + w[0]);
    // y position: y_{k+1} = y_k + tau * (u_y + w_y)
    xtp1[1] = x[1] + tau * (u[1] + w[1]);

    return xtp1;
}