#include "ProductSpace.hpp"


ProductSpace::ProductSpace(unsigned int K_get_num_of_discret_ele, unsigned int Q)
 : DiscretSpace(std::vector<float>(2), std::vector<float>(2), std::vector<unsigned int>{K_get_num_of_discret_ele, Q}){}

 
unsigned int ProductSpace::discret_ele_of(int a1, int a2) const {
    return index_to_discret_ele(std::vector<int>{a1, a2});
}

std::pair<unsigned int, unsigned int> ProductSpace::index_of(unsigned int d) const {
    std::vector<int> r = discret_ele_to_index(d);
    return std::pair<unsigned int, unsigned int>(r.at(0), r.at(1));
}