#pragma once

#include "../SpecificationAutomaton.hpp"
#include "../../Utilities/Math/Constants.hpp"

class ExampleSpecification2D_1 : public SpecificationAutomaton {
    private:
    static std::vector<std::vector<unsigned int>> create_transitions();
    static Regions create_regions();
    public:
    ExampleSpecification2D_1(RegularSymbolicModel& symb_model);
};