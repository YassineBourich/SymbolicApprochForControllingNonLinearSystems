#include "ReachabilityController.hpp"

ReachabilityController::ReachabilityController(SymbolicModel& symb_model, SingleStageBitMap Qa_) 
 : SymbolicController(symb_model) {
    construct_reachability_domain(Qa_);
    R_star_list = R_list.at(R_list.size() - 1).to_vector();
    construct_reachability_controller();
}

void ReachabilityController::construct_reachability_domain(SingleStageBitMap Qa) {
    SingleStageBitMap Rkp1(Qa.get_slice(), false);
    R_list.push_back(std::move(Qa));
    size_t k = 0;
    do {
        std::cout << "Computing R" << k + 1 << std::endl;
        Rkp1 = bitmap_union(R_list[0], symb_model.Pre(R_list.at(k)));
        std::cout << "Number of elements in R" << k+1 << " = " << Rkp1.get_n_ones() << std::endl;

        R_list.push_back(std::move(Rkp1));
        k++;
    } while (R_list.at(k - 1) != R_list.at(k));
}

void ReachabilityController::construct_reachability_controller() {
    std::vector<unsigned int> sigmas;

    std::vector<unsigned int> R_k_list;
    for (size_t k = R_list.size() - 1; k > 0; k--) {
        std::cout << "Backward: R" << k << "-> R" << k-1 << std::endl;
        R_k_list = R_list.at(k).to_vector();
        for (auto it = R_k_list.begin(); it != R_k_list.end(); ++it) {
            sigmas = symb_model.sigma_st_g_ksi_sigma_in_R(*it, R_list.at(k - 1));
            if (!sigmas.empty()) {
                controller[*it] = random_choice(sigmas);
            }
        }
    }
}

unsigned int ReachabilityController::get_random_state() const {
    return random_choice(R_star_list);
}

const std::vector<SingleStageBitMap>& ReachabilityController::get_R_list() const {
    return R_list;
}

symb_controller ReachabilityController::get_controller() const {
    return controller;
}

unsigned int ReachabilityController::h(unsigned int ksi) {
    auto it = controller.find(ksi);
    if (it != controller.end()) {
        return it->second;
    } else {
        return 0;
    }
}

bool ReachabilityController::is_finished(unsigned int ksi) {
    return R_list.at(0).contains(ksi);
}
