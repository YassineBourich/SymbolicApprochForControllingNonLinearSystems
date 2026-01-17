#include "SymbolicController.hpp"

SymbolicController::SymbolicController(SymbolicModel& symb_model)
 : symb_model{symb_model} {}


void SymbolicController::reset() {
    return;
}

bool SymbolicController::is_finished(unsigned int ksi) {
    return false;
}

unsigned int SymbolicController::q(const std::vector<float>& x) {
    return symb_model.q(x);
}

std::vector<float> SymbolicController::p(unsigned int sigma) {
    return symb_model.p(sigma);
}