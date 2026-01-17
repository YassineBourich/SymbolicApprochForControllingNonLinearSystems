#include "KSI.hpp"


bool KSI::in_grid(const std::vector<float>& x) {
    return vec_min <= x && x <= vec_max;
}

unsigned int KSI::q(const std::vector<float>& x) {
    if (!in_grid(x)) return -1;

    return index_to_discret_ele(vector_to_index(x));
}

std::pair<std::vector<float>, std::vector<float>> KSI::getPartitionMinAndMax(unsigned int ksi) {
    std::vector<int> r = discret_ele_to_index(ksi);

    float partition_width;
    
    std::vector<float> v1(dim_v);
    std::vector<float> v2(dim_v);

    for (size_t i = 0; i < dim_v; i++) {
        partition_width = (vec_max.at(i) - vec_min.at(i)) / Nv.at(i);
        v1[i] = vec_min.at(i) + partition_width * r.at(i);
        v2[i] = v1[i] + partition_width;
    }

    std::pair<std::vector<float>, std::vector<float>> p{v1, v2};
    return p;
}