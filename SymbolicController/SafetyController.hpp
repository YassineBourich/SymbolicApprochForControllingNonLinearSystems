#pragma once

// Safety controller: keeps system within safe region Qs
// Computes maximal controlled invariant set R* ⊆ Qs and synthesizes controller
// The controller ensures: if system starts in R*, it stays in R* (and thus Qs) forever

#include "SymbolicController.hpp"
#include "../SymbolicModel/RegularSymbolicModel.hpp"
#include <unordered_map>
#include "../Utilities/Math/VectorMath/VectorMath.hpp"
#include <iostream>

class SafetyController : public SymbolicController {
    private:
    SingleStageBitMap R_star;  // Maximal controlled invariant set (largest safe set)
    std::vector<unsigned int> R_star_list;  // List of states in R* for random selection
    symb_controller controller;  // Control map: state -> command

    public:
    // Constructor: builds safety controller for safe region Qs
    SafetyController(RegularSymbolicModel& symb_model, SingleStageBitMap Qs_);

    // Compute maximal controlled invariant set R* ⊆ Qs using fixed-point iteration
    // R* = largest set such that: R* ⊆ Qs and R* ⊆ Pre(R*)
    void construct_safety_domain(SingleStageBitMap Qs);

    // Synthesize control law: for each state in R*, assign a command that keeps it in R*
    void construct_safety_controller();

    // Getters
    unsigned int get_random_state() const;
    // Control law: return command for state ksi (0 if ksi not in R*)
    unsigned int h(unsigned int ksi);
};