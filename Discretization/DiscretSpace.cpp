#include "DiscretSpace.hpp"
#include <stdexcept>

// Convert continuous vector to multi-dimensional grid index
// Maps each component to its partition index in [0, Nv[i])
std::vector<int> DiscretSpace::vector_to_index(const std::vector<float>& v) const {
    std::vector<int> r(v.size());

    float ratio;
    for (size_t i = 0; i < r.size(); i++) {
        // Normalize to [0, 1] then scale by number of partitions
        ratio = (v.at(i) - vec_min.at(i)) / (vec_max.at(i) - vec_min.at(i));
        r[i] = static_cast<int>(ratio * Nv.at(i));
    }

    return r;
}

unsigned int DiscretSpace::index_to_discret_ele(const std::vector<int>& r) const {
    unsigned int d = 0;
    int multiplier = 1;

    for (size_t i = 0; i < r.size(); i++) {
        d += r.at(i) * multiplier;
        multiplier *= Nv.at(i);
    }

    return d;
}

std::vector<int> DiscretSpace::discret_ele_to_index(unsigned int d) const {
    std::vector<int> r(dim_v);

    int divisor = (int) (num_of_discret_elements / Nv.at(Nv.size() - 1));

    for (int i = dim_v - 1; i >= 0; i--) {
    //std::cout << "Defining g: " << i << std::endl;
        r[i] = d / divisor;
        d %= divisor;
        if (i > 0) {
            divisor /= Nv.at(i - 1);
        }
    }

    return r;
}

// Convert multi-dimensional index to continuous vector
// Returns the center point of the partition corresponding to index r
std::vector<float> DiscretSpace::index_to_vector(const std::vector<int>& r) const {
    float partition_width;
    
    std::vector<float> v(dim_v);

    for (size_t i = 0; i < dim_v; i++) {
        // Compute partition width and return center point
        partition_width = (vec_max.at(i) - vec_min.at(i)) / Nv.at(i);
        v[i] = vec_min.at(i) + partition_width * (r.at(i) + 0.5);
    }

    return v;
}



DiscretSpace::DiscretSpace(const std::vector<float>& vec_min, const std::vector<float>& vec_max, const std::vector<unsigned int>& Nv)
: dim_v(vec_min.size()), vec_min(vec_min), vec_max(vec_max), Nv(Nv)
{
    if (vec_max.size() != dim_v || Nv.size() != dim_v) {
        throw std::invalid_argument("All vectors in the discret space must have same dimension");
    }

    this->num_of_discret_elements = PI(Nv);
}

unsigned int DiscretSpace::get_dim_v() const {
    return dim_v;
}

const std::vector<float>& DiscretSpace::get_vec_min() const {
    return vec_min;
}
    
const std::vector<float>& DiscretSpace::get_vec_max() const {
    return vec_max;
}
    
const std::vector<unsigned int>& DiscretSpace::get_Nv() const {
    return Nv;
}

unsigned long int DiscretSpace::get_num_of_discret_ele() const {
    return num_of_discret_elements;
}