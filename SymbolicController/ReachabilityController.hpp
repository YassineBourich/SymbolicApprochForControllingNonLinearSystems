#pragma once

// Reachability controller: drives system to target region Qa
// Computes backward reachable sets R_k (states that can reach Qa in k steps)
// Synthesizes controller that steers system from R* to Qa

#include "SymbolicController.hpp"
#include "../SymbolicModel/SymbolicModel.hpp"
#include <unordered_map>
#include "../Utilities/Math/VectorMath/VectorMath.hpp"
#include "../Utilities/BitMap/SingleStageBitMap/SingleStageBitMap.hpp"
#include <iostream>


class ReachabilityController : public SymbolicController {
    private:
    std::vector<SingleStageBitMap> R_list;  // R_k: states that can reach Qa in k steps
    std::vector<unsigned int> R_star_list;  // R*: maximal reachable set (fixed point)
    symb_controller controller;  // Control map: state -> command

    public:
    // Constructor: builds reachability controller for target region Qa
    ReachabilityController(SymbolicModel& symb_model, SingleStageBitMap Qa_);

    // Compute backward reachable sets: R_k = states that can reach Qa in k steps
    // R_0 = Qa, R_{k+1} = Pre(R_k), iterate until fixed point R*
    void construct_reachability_domain(SingleStageBitMap Qa);

    // Synthesize control law: for each state, assign command that reduces distance to Qa
    void construct_reachability_controller();

    // Getters
    unsigned int get_random_state() const;
    const std::vector<SingleStageBitMap>& get_R_list() const;
    symb_controller get_controller() const;

    // Control law: return command for state ksi
    unsigned int h(unsigned int ksi);

    // Check if state ksi is in target region Qa (finished)
    bool is_finished(unsigned int ksi) override;

};