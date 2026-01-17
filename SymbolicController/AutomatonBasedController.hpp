#pragma once

// Automaton-based controller: enforces temporal logic specifications
// Combines symbolic model with specification automaton via product construction
// Synthesizes controller that satisfies complex specifications (e.g., reach-avoid, sequencing)

#include "SymbolicController.hpp"
#include "../SymbolicModel/RegularSymbolicModel.hpp"
#include "../SymbolicModel/ProductSymbolicModel.hpp"
#include "../SpecificationAutomata/SpecificationAutomaton.hpp"
#include "../Discretization/ProductSpace.hpp"
#include "ReachabilityController.hpp"

class AutomationBasedController : public SymbolicController {
    private:
    RegularSymbolicModel& reg_symb_model;  // Symbolic model of continuous system
    SpecificationAutomaton& automaton;     // Specification automaton (temporal logic)
    ProductSpace KxP;                     // Product of state space K and automaton states P
    std::vector<unsigned int> prod_slice; // Slice of product space (for projection)
    symb_controller h1;                     // Controller for product system
    symb_controller h2;                     // Backup controller (if needed)
    SingleStageBitMap Q0;                 // Initial states in product space
    std::vector<unsigned int> Q0_list;    // List of initial states
    unsigned int Psi;                      // Current automaton state (for reset)

    public:
    AutomationBasedController(RegularSymbolicModel& reg_symb_model, SpecificationAutomaton& automaton);

    void construct_symb_controller_h1();

    void construct_symb_controller_h2();

    std::vector<unsigned int> get_product_slice() const;

    SingleStageBitMap get_final_product_states() const;

    unsigned int get_random_state() const override;

    unsigned int h(unsigned int ksi) override;

    void reset() override;

    bool is_finished(unsigned int ksi) override;
};