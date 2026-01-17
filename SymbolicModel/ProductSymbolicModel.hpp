#pragma once

#include "SymbolicModel.hpp"
#include "RegularSymbolicModel.hpp"
#include <unordered_map>
#include "../Utilities/Bitmap/MultiStageBitMap/MultiStageBitMap.hpp"
#include "../Discretization/ProductSpace.hpp"
#include <omp.h>
#include <iostream>

class ProductSymbolicModel : public SymbolicModel {
    private:
    RegularSymbolicModel& symb_model;
    std::unordered_map<unsigned int, unsigned int>& h1;
    ProductSpace KxP;

    public:
    ProductSymbolicModel(RegularSymbolicModel& symb_model, ProductSpace KxP, std::unordered_map<unsigned int, unsigned int>& h1);

    SingleStageBitMap Pre(const SingleStageBitMap& R) const;
    
    bool exists_sigma_st_g_ksi_sigma_in_R(unsigned int ksi, const SingleStageBitMap& R) const;
    
    std::vector<unsigned int> sigma_st_g_ksi_sigma_in_R(unsigned int ksi, const SingleStageBitMap& R) const;
};