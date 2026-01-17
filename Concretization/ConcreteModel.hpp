#pragma once

// Concrete model: closed-loop system combining continuous dynamics with symbolic controller
// Simulates the actual system behavior when controlled by a symbolic controller
// This bridges the gap between symbolic (discrete) control and continuous execution

#include <vector>
#include "../ContinuousSystem/ContinuousSystem.hpp"
#include <iostream>
#include "../SymbolicModel/RegularSymbolicModel.hpp"
#include "../SymbolicController/SymbolicController.hpp"

class ConcreteModel {
    private:
    ContinuousSystem& cont_model;      // Continuous system dynamics
    SymbolicController& symb_controller;  // Symbolic controller (discrete control law)

    public:
    ConcreteModel(ContinuousSystem& cont_model, SymbolicController& symb_controller);

    // Simulate closed-loop trajectory under disturbances
    // w: disturbance sequence (constant for all time steps)
    // x0: initial continuous state
    // max_iter: maximum number of simulation steps
    // Returns: sequence of states [x_0, x_1, ..., x_T]
    std::vector<std::vector<float>> contruct_trajectory(const std::vector<float>& w, const std::vector<float>& x0, size_t max_iter = 100);
};