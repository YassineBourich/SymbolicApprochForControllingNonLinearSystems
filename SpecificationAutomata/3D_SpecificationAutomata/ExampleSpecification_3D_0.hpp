#pragma once

#include "../SpecificationAutomaton.hpp"
#include "../../Utilities/Math/Constants.hpp"

class ExampleSpecification3D_0 : public SpecificationAutomaton {
    private:
    static std::vector<std::vector<unsigned int>> create_transitions();
    static Regions create_regions();
    public:
    ExampleSpecification3D_0(RegularSymbolicModel& symb_model);
};