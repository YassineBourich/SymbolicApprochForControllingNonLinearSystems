#include "ContinuousSystem.hpp"

// Constructor: Initialize continuous system with dimensions and time step
ContinuousSystem::ContinuousSystem(unsigned int dim_x, unsigned int dim_u, unsigned int dim_w, float tau, std::unordered_map<int, std::pair<float, float>> angles_idx)
: dim_x(dim_x), dim_u(dim_u), dim_w(dim_w), tau(tau), angles_idx(angles_idx) {}

unsigned int ContinuousSystem::get_dim_x() const {
    return dim_x;
}

unsigned int ContinuousSystem::get_dim_u() const {
    return dim_u;
}

unsigned int ContinuousSystem::get_dim_w() const {
    return dim_w;
}

const std::unordered_map<int, std::pair<float, float>>& ContinuousSystem::get_angles_idx() const {
    return angles_idx;
}


bool ContinuousSystem::is_valid_input(const std::vector<float>& x, const std::vector<float>& u, const std::vector<float>& w) {
    return x.size() == dim_x && u.size() == dim_u && w.size() == dim_w;
}