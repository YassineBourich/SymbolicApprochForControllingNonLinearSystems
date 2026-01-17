#pragma once

// Base class for symbolic controllers
// A symbolic controller maps symbolic states (ksi) to symbolic commands (sigma)
// This provides a finite-state control strategy that can be refined to continuous control

#include <vector>
#include "../SymbolicModel/SymbolicModel.hpp"

// Controller map: symbolic state (ksi) -> symbolic command (sigma)
using symb_controller = std::unordered_map<unsigned int, unsigned int>;

class SymbolicController {
    protected:
    SymbolicModel& symb_model;  // Reference to symbolic model for state/command conversion

    public:
    SymbolicController(SymbolicModel& symb_model);

    // Control law: maps symbolic state ksi to symbolic command sigma
    virtual unsigned int h(unsigned int ksi) = 0;

    // Get a random valid initial state from the controller's domain
    virtual unsigned int get_random_state() const = 0;

    // Reset controller state (e.g., for trajectory simulation)
    virtual void reset();

    // Check if symbolic state ksi is a terminal/final state
    virtual bool is_finished(unsigned int ksi);

    // Interfaces proxy: delegate to symbolic model
    // Quantization: continuous state -> symbolic state
    unsigned int q(const std::vector<float>& x);
    // Dequantization: symbolic command -> continuous control
    std::vector<float> p(unsigned int sigma);

    virtual ~SymbolicController() = default;
};