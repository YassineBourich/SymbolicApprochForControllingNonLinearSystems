#include "SymbolicModel.hpp"


SymbolicModel::SymbolicModel(KSI K, SIGMA S) : K{K}, S{S} {}

unsigned int SymbolicModel::q(const std::vector<float>& x) {
    return K.q(x);
}

std::vector<float> SymbolicModel::p(unsigned int sigma) {
    return S.p(sigma);
}
std::pair<std::vector<float>, std::vector<float>> SymbolicModel::getPartitionMinAndMax(unsigned int ksi) {
    return K.getPartitionMinAndMax(ksi);
}

std::vector<int> SymbolicModel::discret_ele_to_index(unsigned int d) const {
    return K.discret_ele_to_index(d);
}

unsigned int SymbolicModel::get_num_of_symb_states() const {
    return K.get_num_of_discret_ele();
}

unsigned int SymbolicModel::get_num_of_symb_commands() const {
    return S.get_num_of_discret_ele();
}

KSI SymbolicModel::getK() const {
    return K;
}

SIGMA SymbolicModel::getS() const {
    return S;
}

std::vector<unsigned int> SymbolicModel::getNx() const {
    return K.get_Nv();
}