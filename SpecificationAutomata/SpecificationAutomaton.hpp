#pragma once

#include <vector>
#include "../Utilities/Regions/Regions.hpp"
#include "../SymbolicModel/RegularSymbolicModel.hpp"
#include <stdexcept>
#include "../Utilities/Math/VectorMath/VectorMath.hpp"

class SpecificationAutomaton {
    protected:
    unsigned int Q;
    unsigned int S;
    std::vector<std::vector<unsigned int>> transitions;
    unsigned int q0;
    std::vector<unsigned int> F;
    Regions regions;
    RegularSymbolicModel& symb_model;

    public:
    SpecificationAutomaton(unsigned int Q, unsigned int S, std::vector<std::vector<unsigned int>> transitions, unsigned int q0, std::vector<unsigned int> F, Regions regions, RegularSymbolicModel& symb_model);

    virtual unsigned int delta(unsigned int q, unsigned int a) const;
    virtual unsigned int l(unsigned int ksi) const;

    virtual ~SpecificationAutomaton() = default;

    unsigned int getQ() const;
    const std::vector<unsigned int>& getF() const;
    unsigned int get_q0() const;
    const Regions& getRegions() const;
};