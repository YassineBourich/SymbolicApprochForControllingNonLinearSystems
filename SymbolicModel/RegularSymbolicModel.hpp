#pragma once

#include <unordered_map>
#include <vector>
#include "../ContinuousSystem/ContinuousSystem.hpp"
#include "../Discretization/KSI.hpp"
#include "../Discretization/SIGMA.hpp"
#include "../ReachabilityAnalysis/Reachability.hpp"
#include "SymbolicModel.hpp"
#include "../Utilities/BitMap/SingleStageBitMap/SingleStageBitMap.hpp"
#include <iostream>
#include <stdexcept>
#include <iomanip>
#include <sstream>
#include <omp.h>

// Symbolic model transition node: represents reachable set from (ksi, sigma)
// q_min, q_max: range of symbolic states reachable from state ksi with command sigma
// includes_x0: true if reachable set goes outside the grid (to "sink" state)
typedef struct {
    unsigned int q_min;  // Minimum reachable symbolic state index
    unsigned int q_max;  // Maximum reachable symbolic state index
    bool includes_x0;    // Flag indicating if transition goes out of grid
} model_node;

struct pair_hash {
    template <class T1, class T2>
    std::size_t operator()(const std::pair<T1,T2>& p) const {
        return std::hash<T1>()(p.first) ^ (std::hash<T2>()(p.second) << 1);
    }
};

// Symbolic model transition map: (ksi, sigma) -> model_node
// Stores the symbolic abstraction as a finite transition system
using symb_model_map = std::unordered_map<std::pair<unsigned int,unsigned int>, model_node, pair_hash>;

// Regular symbolic model: finite abstraction of continuous system
// Constructs a finite-state automaton that over-approximates continuous dynamics
// Each transition (ksi, sigma) -> [q_min, q_max] represents: from state ksi with command sigma,
// the system can reach any state in [q_min, q_max]
class RegularSymbolicModel : public SymbolicModel {
    private:
    ContinuousSystem& cont_model;  // Reference to continuous system
    Reachability& reachability;     // Reachability analysis tool
    REACHABILITY_METHOD rm;         // Selected reachability method
    std::vector<unsigned int>& Nx; // State space discretization granularity
    std::vector<unsigned int>& Nu; // Input space discretization granularity
    std::vector<float> x_min;      // State space lower bounds
    std::vector<float> x_max;      // State space upper bounds
    std::vector<float> u_min;      // Input space lower bounds
    std::vector<float> u_max;      // Input space upper bounds
    std::vector<float> w_min;      // Disturbance lower bounds
    std::vector<float> w_max;      // Disturbance upper bounds
    symb_model_map model;          // Symbolic transition map

    public:
    // Constructor: builds symbolic model by discretizing continuous system
    RegularSymbolicModel(ContinuousSystem& const_model, Reachability& reachability, REACHABILITY_METHOD rm, std::vector<unsigned int>& Nx, std::vector<unsigned int>& Nu, std::vector<float> x_min, std::vector<float> x_max, std::vector<float> u_min, std::vector<float> u_max, std::vector<float> w_min, std::vector<float> w_max);

    // Construct the symbolic abstraction: compute transitions for all (ksi, sigma) pairs
    symb_model_map construct_symbolic_model();

    // Check if reachable set f_min_max goes outside the discretization grid
    bool goes_out_of_grid(const std::pair<std::vector<float>, std::vector<float>>& f_min_max);

    //bool crop_reachable_region(std::pair<std::vector<float>, std::vector<float>>& f_min_max);

    // Correct f_min_max so that f_min[i] <= f_max[i] for all dimensions i
    void correct_f_min_max(std::pair<std::vector<float>, std::vector<float>>& f_min_max);

    // Get transition node: returns reachable set from (ksi, sigma)
    const model_node& g(unsigned int ksi, unsigned int sigma) const;

    // Predecessor operator: compute all states that can reach set R in one step
    SingleStageBitMap Pre(const SingleStageBitMap& R) const;

    // Check if there exists a command sigma such that g(ksi, sigma) is subset of R
    bool exists_sigma_st_g_ksi_sigma_in_R(unsigned int ksi, const SingleStageBitMap& R) const;
    
    // Get all commands sigma such that g(ksi, sigma) is subset of R
    std::vector<unsigned int> sigma_st_g_ksi_sigma_in_R(unsigned int ksi, const SingleStageBitMap& R) const;
};


void correct_f_angles(ContinuousSystem& cont_model, std::vector<float>& f_vect);