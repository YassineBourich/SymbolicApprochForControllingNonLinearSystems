#include "SafetyController.hpp"

// Constructor: compute maximal controlled invariant set and synthesize controller
SafetyController::SafetyController(RegularSymbolicModel& symb_model, SingleStageBitMap Qs_)
 : SymbolicController(symb_model), R_star(Qs_.get_slice(), false) {
    // Compute maximal controlled invariant set R* ⊆ Qs
    construct_safety_domain(Qs_);
    // Convert bitmap to list for random state selection
    R_star_list = R_star.to_vector();
    std::cout << "R_star_list size = " << R_star_list.size() << std::endl;
    // Synthesize control law for R*
    construct_safety_controller();
}

// Fixed-point iteration to compute maximal controlled invariant set
// R* = largest set such that: R* ⊆ Qs and R* ⊆ Pre(R*)
// Algorithm: R_{k+1} = Qs ∩ Pre(R_k), iterate until R_{k+1} = R_k
void SafetyController::construct_safety_domain(SingleStageBitMap Qs) {
    SingleStageBitMap Rk(Qs.get_slice(), false);
    SingleStageBitMap Rkp1(Qs);
    size_t k = 0;
    do {
        Rk = std::move(Rkp1);
        std::cout << "Computing R" << k + 1 << std::endl;
        // R_{k+1} = Qs ∩ Pre(R_k): states in Qs that can stay in R_k
        Rkp1 = bitmap_intersection(Qs, symb_model.Pre(Rk));
        k++;
        std::cout << "Number of elements in R" << k << " = " << Rkp1.get_n_ones() << std::endl;
    } while (Rk != Rkp1);  // Continue until fixed point reached

    R_star = std::move(Rk);
}

// Synthesize control law: assign a command to each state in R*
// For each state ksi in R*, find commands that keep it in R*, then pick one
void SafetyController::construct_safety_controller() {
    controller.reserve(R_star_list.size());
    
    std::vector<unsigned int> sigmas;

    // For each state in R*, find commands that keep it in R*
    for (auto it =R_star_list.begin(); it !=R_star_list.end(); ++it) {
        // Get all commands sigma such that g(ksi, sigma) ⊆ R*
        sigmas = symb_model.sigma_st_g_ksi_sigma_in_R(*it, R_star);
        if (!sigmas.empty()) {
            // Assign a random valid command (could be optimized to pick best command)
            controller[*it] = random_choice(sigmas);
        }
    }
}

unsigned int SafetyController::get_random_state() const {
    return random_choice(R_star_list);
}

unsigned int SafetyController::h(unsigned int ksi){
    auto it = controller.find(ksi);
    if (it != controller.end()) {
        return it->second;
    } else {
        return 0;
    }
}