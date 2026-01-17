#pragma once

#include "KSI.hpp"
#include "DiscretSpace.hpp"
#include <vector>

class ProductSpace : public DiscretSpace {
    public:
    ProductSpace(unsigned int K_get_num_of_discret_ele, unsigned int Q);

    unsigned int discret_ele_of(int a1, int a2) const;

    std::pair<unsigned int, unsigned int> index_of(unsigned int d) const;
};