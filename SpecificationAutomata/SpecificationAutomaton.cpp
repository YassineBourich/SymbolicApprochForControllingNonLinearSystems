#include "SpecificationAutomaton.hpp"


SpecificationAutomaton::SpecificationAutomaton(unsigned int Q, unsigned int S, std::vector<std::vector<unsigned int>> transitions, unsigned int q0, std::vector<unsigned int> F, Regions regions, RegularSymbolicModel& symb_model)
: Q{Q}, S{S}, transitions{transitions}, q0{q0}, F{F}, regions{regions}, symb_model{symb_model} {}

unsigned int SpecificationAutomaton::delta(unsigned int q, unsigned int a) const {
    return transitions.at(q).at(a);
}

unsigned int SpecificationAutomaton::l(unsigned int ksi) const {
    if (ksi < 0 || ksi >= symb_model.get_num_of_symb_states()) {
        throw std::invalid_argument("input out of range");
    }

    std::pair<std::vector<float>, std::vector<float>> x_min_max = symb_model.getPartitionMinAndMax(ksi);
    for (size_t i = 0; i < regions.size(); i++) {
        if (regions.get_rectangle(i).first <= x_min_max.first && x_min_max.second <= regions.get_rectangle(i).second) {
            return i + 1;
        }
    }

    return 0;
}

unsigned int SpecificationAutomaton::getQ() const {
    return Q;
}

const std::vector<unsigned int>& SpecificationAutomaton::getF() const {
    return F;
}

unsigned int SpecificationAutomaton::get_q0() const {
    return q0;
}

const Regions& SpecificationAutomaton::getRegions() const {
    return regions;
}