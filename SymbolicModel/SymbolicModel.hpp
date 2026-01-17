#pragma once

#include <vector>
#include "../Discretization/KSI.hpp"
#include "../Discretization/SIGMA.hpp"
#include "../Utilities/BitMap/SingleStageBitMap/SingleStageBitMap.hpp"

class SymbolicModel {
    protected:
    KSI K;
    SIGMA S;

    public:
    SymbolicModel(KSI K, SIGMA S);

    virtual SingleStageBitMap Pre(const SingleStageBitMap& R) const = 0;

    virtual bool exists_sigma_st_g_ksi_sigma_in_R(unsigned int ksi, const SingleStageBitMap& R) const = 0;
    
    virtual std::vector<unsigned int> sigma_st_g_ksi_sigma_in_R(unsigned int ksi, const SingleStageBitMap& R) const = 0;
    
    // Interfaces proxy
    unsigned int q(const std::vector<float>& x);
    std::vector<float> p(unsigned int sigma);
    std::pair<std::vector<float>, std::vector<float>> getPartitionMinAndMax(unsigned int ksi);
    std::vector<int> discret_ele_to_index(unsigned int d) const;
    unsigned int get_num_of_symb_states() const;
    unsigned int get_num_of_symb_commands() const;
    KSI getK() const;
    SIGMA getS() const;
    std::vector<unsigned int> getNx() const;

    virtual ~SymbolicModel() = default;
};