#include "AutomatonBasedController.hpp"


AutomationBasedController::AutomationBasedController(RegularSymbolicModel& reg_symb_model, SpecificationAutomaton& automaton)
: SymbolicController(reg_symb_model), reg_symb_model{reg_symb_model}, automaton{automaton}, KxP(symb_model.get_num_of_symb_states(), automaton.getQ()), prod_slice{get_product_slice()}, Q0(reg_symb_model.getNx()), Psi{automaton.get_q0()} {
    construct_symb_controller_h1();
    construct_symb_controller_h2();
    Q0_list = Q0.to_vector();
}


void AutomationBasedController::construct_symb_controller_h1() {
    std::pair<unsigned int, unsigned int> ksi_tield;
    for (unsigned int ksi_p = 0; ksi_p < KxP.get_num_of_discret_ele(); ksi_p++) {
        ksi_tield = KxP.index_of(ksi_p);
        h1[ksi_p] = automaton.delta(ksi_tield.second, automaton.l(ksi_tield.first));
    }
}

void AutomationBasedController::construct_symb_controller_h2() {
    ProductSymbolicModel product_symb_model(reg_symb_model, KxP, h1);

    ReachabilityController prod_reachability_controller(product_symb_model, get_final_product_states());

    h2 = prod_reachability_controller.get_controller();
    SingleStageBitMap Q0_tield(prod_reachability_controller.get_R_list().back());
    
    for (unsigned int ksi = 0; ksi < symb_model.get_num_of_symb_states(); ksi++) {
        if (Q0_tield.contains(KxP.discret_ele_of(ksi, h1[KxP.discret_ele_of(ksi, automaton.get_q0())]))) {
            Q0.add(ksi);
        }
    }
}

std::vector<unsigned int> AutomationBasedController::get_product_slice() const {
    std::vector<unsigned int> prod_s = reg_symb_model.getNx();
    prod_s.push_back(automaton.getQ());
    return prod_s;
}

SingleStageBitMap AutomationBasedController::get_final_product_states() const {
    SingleStageBitMap final_prod_states(prod_slice);

    for (unsigned int ksi = 0; ksi < symb_model.get_num_of_symb_states(); ksi++) {
        for (const unsigned int psi : automaton.getF()) {
            final_prod_states.add(KxP.discret_ele_of(ksi, psi));
        }
    }

    return final_prod_states;
}


unsigned int AutomationBasedController::get_random_state() const {
    return random_choice(Q0_list);
}

unsigned int AutomationBasedController::h(unsigned int ksi) {
    Psi = h1[KxP.discret_ele_of(ksi, Psi)];
    return h2[KxP.discret_ele_of(ksi, Psi)];
}

void AutomationBasedController::reset() {
    this->Psi = automaton.get_q0();
}

bool AutomationBasedController::is_finished(unsigned int ksi) {
    return get_final_product_states().contains(KxP.discret_ele_of(ksi, h1[KxP.discret_ele_of(ksi, Psi)]));
}