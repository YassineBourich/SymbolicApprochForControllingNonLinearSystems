#include "RegularSymbolicModel.hpp"


// Constructor: initialize discretization spaces and build symbolic model
RegularSymbolicModel::RegularSymbolicModel(ContinuousSystem& cont_model, Reachability& reachability, REACHABILITY_METHOD rm, std::vector<unsigned int>& Nx, std::vector<unsigned int>& Nu, std::vector<float> x_min, std::vector<float> x_max, std::vector<float> u_min, std::vector<float> u_max, std::vector<float> w_min, std::vector<float> w_max)
: SymbolicModel(KSI(x_min, x_max, Nx), SIGMA(u_min, u_max, Nu)), cont_model(cont_model), reachability(reachability), rm(rm), Nx(Nx), Nu(Nu), x_min(x_min), x_max(x_max), u_min(u_min), u_max(u_max), w_min(w_min), w_max(w_max) {
    // Build the complete symbolic abstraction
    model = construct_symbolic_model();
}

// Construct symbolic model by computing transitions for all state-command pairs
symb_model_map RegularSymbolicModel::construct_symbolic_model() {
    symb_model_map model;
    // Pre-allocate memory for all possible transitions
    model.reserve(K.get_num_of_discret_ele() * S.get_num_of_discret_ele());

    // Iterate through all symbolic states and commands to compute transitions
    std::pair<std::vector<float>, std::vector<float>> x_min_max;
    std::pair<std::vector<float>, std::vector<float>> f_min_max;
    model_node node;
    for (size_t ksi = 0; ksi < K.get_num_of_discret_ele(); ksi++) {
        // Get continuous bounds of partition corresponding to symbolic state ksi
        x_min_max = K.getPartitionMinAndMax(ksi);
        for (size_t sigma = 0;  sigma < S.get_num_of_discret_ele(); sigma++) {
            // Compute over-approximation of reachable set from partition ksi with command sigma
            f_min_max = reachability.get_reachable_region(x_min_max.first, x_min_max.second, S.p(sigma), w_min, w_max, rm);

            // Handle periodic angles (wrap angles to valid range)
            correct_f_angles(cont_model, f_min_max.first);
            correct_f_angles(cont_model, f_min_max.second);

            // Ensure f_min <= f_max component-wise
            correct_f_min_max(f_min_max);

            // Check if reachable set goes outside the grid
            if (goes_out_of_grid(f_min_max)) {
                // Mark as going to "sink" state (outside grid)
                node.includes_x0 = true;
                node.q_min = K.get_num_of_discret_ele();
                node.q_max = K.get_num_of_discret_ele();
            } else {
                // Map reachable set to symbolic state range [q_min, q_max]
                node.includes_x0 = false;
                node.q_min = K.q(f_min_max.first);
                node.q_max = K.q(f_min_max.second);
            }

            // Store transition in symbolic model
            model[{ksi, sigma}] = node;
        }
    }
    
    return model;
}

bool RegularSymbolicModel::goes_out_of_grid(const std::pair<std::vector<float>, std::vector<float>>& f_min_max) {
    return !(f_min_max.second <= x_max) || !(x_min <= f_min_max.first);
}

/*bool RegularSymbolicModel::crop_reachable_region(std::pair<std::vector<float>, std::vector<float>>& f_min_max) {
    bool is_croped = false;
    float partition_width;

    for (size_t i = 0; i < cont_model.get_dim_x(); i++) {
        if (f_min_max.first.at(i) < x_min.at(i)) {
            f_min_max.first[i] = x_min.at(i);
            is_croped = true;
        }
        if (f_min_max.second.at(i) >= x_max.at(i)) {
            partition_width = (x_max.at(i) - x_min.at(i)) / Nx.at(i);
            f_min_max.second[i] = x_max.at(i) - partition_width * 0.25;
            is_croped = true;
        }
    }

    return is_croped;
}*/

// Correct f_min_max so that f_min[i] <= f_max[i] for all dimensions i
// This handles cases where angle wrapping or reachability computation may swap min/max
void RegularSymbolicModel::correct_f_min_max(std::pair<std::vector<float>, std::vector<float>>& f_min_max) {
    float temp;

    for (size_t i = 0; i < cont_model.get_dim_x(); i++) {
        if (f_min_max.first.at(i) > f_min_max.second.at(i)) {
            // Swap if min > max
            temp = f_min_max.second.at(i);
            f_min_max.second.at(i) = f_min_max.first.at(i);
            f_min_max.first.at(i) = temp;
        }
    }
}

const model_node& RegularSymbolicModel::g(unsigned int ksi, unsigned int sigma) const {
    auto it = model.find({ksi, sigma});
    if (it == model.end()) {
        std::ostringstream oss;
        oss << "g(" << ksi << ", " << sigma << ") not found" << std::endl;
        throw std::invalid_argument(oss.str());
    }
    return it->second;
}


SingleStageBitMap RegularSymbolicModel::Pre(const SingleStageBitMap& R) const {
    SingleStageBitMap predecessors(R.get_slice());

    for (size_t ksi = 0; ksi < K.get_num_of_discret_ele(); ksi++) {
        if (exists_sigma_st_g_ksi_sigma_in_R(ksi, R)) {
            predecessors.add(ksi);
        }
    }

    return predecessors;
}

bool RegularSymbolicModel::exists_sigma_st_g_ksi_sigma_in_R(unsigned int ksi, const SingleStageBitMap& R) const {
    model_node node;
    for (unsigned int sigma = 0; sigma < S.get_num_of_discret_ele(); sigma++) {
        node = g(ksi, sigma);

        if (node.includes_x0) {
            continue;
        }

        if (R.hyperrectangle_is_subset(K.discret_ele_to_index(node.q_min), K.discret_ele_to_index(node.q_max))) {
            return true;
        }
    }

    return false;
}


std::vector<unsigned int> RegularSymbolicModel::sigma_st_g_ksi_sigma_in_R(unsigned int ksi, const SingleStageBitMap& R) const {
    std::vector<unsigned int> sigmas;
    model_node node;
    for (unsigned int sigma = 0; sigma < S.get_num_of_discret_ele(); sigma++) {
        node = g(ksi, sigma);

        if (node.includes_x0) {
            continue;
        }

        if (R.hyperrectangle_is_subset(K.discret_ele_to_index(node.q_min), K.discret_ele_to_index(node.q_max))) {
            sigmas.push_back(sigma);
        }
    }

    return sigmas;
}


// Correct angle values to be within valid range [min_angle, max_angle]
// Handles periodic coordinates (e.g., orientation angles) by wrapping to valid interval
void correct_f_angles(ContinuousSystem& cont_model, std::vector<float>& f_vect) {
    for (const auto& theta : cont_model.get_angles_idx()) {
        // If angle is below minimum, wrap by adding period
        if (f_vect.at(theta.first) < theta.second.first) {
            f_vect.at(theta.first) += theta.second.second - theta.second.first;
        }
        // If angle is above maximum, wrap by subtracting period
        if (f_vect.at(theta.first) > theta.second.second) {
            f_vect.at(theta.first) -= theta.second.second - theta.second.first;
        }
    }
}