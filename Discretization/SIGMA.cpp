#include "SIGMA.hpp"


std::vector<float> SIGMA::p(unsigned int sigma) {
    if (sigma < 0 || sigma >= num_of_discret_elements) {
        throw std::invalid_argument("command out of range.");
    }

    return index_to_vector(discret_ele_to_index(sigma));
}