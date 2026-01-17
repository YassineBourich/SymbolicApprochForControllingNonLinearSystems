#include "ProductSymbolicModel.hpp"

ProductSymbolicModel::ProductSymbolicModel(RegularSymbolicModel& symb_model, ProductSpace KxP, std::unordered_map<unsigned int, unsigned int>& h1)
 : SymbolicModel(symb_model.getK(), symb_model.getS()), symb_model{symb_model}, h1{h1}, KxP{KxP} {
    #pragma omp parallel 
    {
        #pragma omp single
        std::cout << "Threads: " << omp_get_num_threads() << std::endl;
    }
}

SingleStageBitMap ProductSymbolicModel::Pre(const SingleStageBitMap& R) const {
    SingleStageBitMap predecessors(R.get_slice());

    #pragma omp parallel for
    for (size_t ksi = 0; ksi < KxP.get_num_of_discret_ele(); ksi++) {
        if (exists_sigma_st_g_ksi_sigma_in_R(ksi, R)) {
            predecessors.add(ksi);
        }
    }

    return predecessors;
}
    
bool ProductSymbolicModel::exists_sigma_st_g_ksi_sigma_in_R(unsigned int ksi, const SingleStageBitMap& R) const {
    model_node node;
    std::pair<unsigned int, unsigned int> ksi_tield = KxP.index_of(ksi);
    for (unsigned int sigma = 0; sigma < symb_model.get_num_of_symb_commands(); sigma++) {
        node = symb_model.g(ksi_tield.first, sigma);

        if (node.includes_x0) {
            continue;
        }

        if (R.hyperrectangle_is_subset(symb_model.getK().discret_ele_to_index(node.q_min), symb_model.getK().discret_ele_to_index(node.q_max), ksi_tield.second, h1)) {
            return true;
        }
    }

    return false;
}
    
std::vector<unsigned int> ProductSymbolicModel::sigma_st_g_ksi_sigma_in_R(unsigned int ksi, const SingleStageBitMap& R) const {
    std::vector<unsigned int> sigmas;
    model_node node;
    std::pair<unsigned int, unsigned int> ksi_tield = KxP.index_of(ksi);
    for (unsigned int sigma = 0; sigma < symb_model.get_num_of_symb_commands(); sigma++) {
        node = symb_model.g(ksi_tield.first, sigma);

        if (node.includes_x0) {
            continue;
        }

        if (R.hyperrectangle_is_subset(symb_model.getK().discret_ele_to_index(node.q_min), symb_model.getK().discret_ele_to_index(node.q_max), ksi_tield.second, h1)) {
            sigmas.push_back(sigma);
        }
    }

    return sigmas;
}