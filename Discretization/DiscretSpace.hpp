#pragma once

// Base class for discretizing continuous spaces into finite partitions
// Provides conversion between continuous vectors and discrete indices
// The space is divided into a regular grid with Nv[i] partitions in dimension i

#include <vector>
#include "../Utilities/Math/VectorMath/VectorMath.hpp"
#include <iostream>

class DiscretSpace {
protected:
    unsigned int dim_v;  // Dimension of the space
    std::vector<float> vec_min;  // Lower bounds of each dimension
    std::vector<float> vec_max;  // Upper bounds of each dimension
    std::vector<unsigned int> Nv;  // Number of partitions per dimension
    unsigned long int num_of_discret_elements;  // Total number of partitions (product of Nv)

    // Convert continuous vector to multi-dimensional index
    std::vector<int> vector_to_index(const std::vector<float>& v) const;
    // Convert multi-dimensional index to linear discrete element index
    unsigned int index_to_discret_ele(const std::vector<int>& r) const;
    // Convert multi-dimensional index to continuous vector (center of partition)
    std::vector<float> index_to_vector(const std::vector<int>& r) const;

public:
    DiscretSpace(const std::vector<float>& vec_min, const std::vector<float>& vec_max, const std::vector<unsigned int>& Nv);

    unsigned int get_dim_v() const;

    const std::vector<float>& get_vec_min() const;
    const std::vector<float>& get_vec_max() const;
    const std::vector<unsigned int>& get_Nv() const;

    unsigned long int get_num_of_discret_ele() const;

    std::vector<int> discret_ele_to_index(unsigned int d) const;
};
