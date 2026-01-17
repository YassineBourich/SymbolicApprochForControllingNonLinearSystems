#include "ExampleSpecification_3D_1.hpp"


std::vector<std::vector<unsigned int>> ExampleSpecification3D_1::create_transitions(){
    std::vector<std::vector<unsigned int>> transitions = {
        {0, 1, 3, 3, 0},
        {1, 1, 3, 3, 2},
        {2, 2, 2, 2, 2},
        {3, 3, 3, 3, 3},
    };

    return transitions;
}

Regions ExampleSpecification3D_1::create_regions(){
    Regions regions;
    regions.add_region(std::vector<float>{0.5, 0.5, -pi}, std::vector<float>{1.5, 1.5, pi}, "blue");   // Blue
    regions.add_region(std::vector<float>{0.0, 2.5, -pi}, std::vector<float>{7.5, 4.0, pi}, "green");
    regions.add_region(std::vector<float>{2.6, 6.0, -pi}, std::vector<float>{10.0, 7.5, pi}, "yellow");
    regions.add_region(std::vector<float>{8.0, 8.0, -pi}, std::vector<float>{10.0, 10.0, pi},  "red");

    return regions;
}

ExampleSpecification3D_1::ExampleSpecification3D_1(RegularSymbolicModel& symb_model)
: SpecificationAutomaton(4, 5, create_transitions(), 0, std::vector<unsigned int>{2}, create_regions(), symb_model) {}