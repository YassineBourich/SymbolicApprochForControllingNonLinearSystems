#include "ExampleSpecification_2D_0.hpp"


std::vector<std::vector<unsigned int>> ExampleSpecification2D_0::create_transitions(){
    std::vector<std::vector<unsigned int>> transitions = {
        {0, 1, 2, 0, 4},
        {1, 1, 4, 3, 4},
        {2, 4, 2, 3, 4},
        {3, 3, 3, 3, 3},
        {4, 4, 4, 4, 4},
    };

    return transitions;
}

Regions ExampleSpecification2D_0::create_regions(){
    Regions regions;
    regions.add_region(std::vector<float>{4, 8.5}, std::vector<float>{5, 9.5}, "blue");   // Blue
    regions.add_region(std::vector<float>{8.5, 2}, std::vector<float>{9.5, 3}, "green");
    regions.add_region(std::vector<float>{2, 0.5}, std::vector<float>{3, 1.5}, "yellow");
    regions.add_region(std::vector<float>{3, 3}, std::vector<float>{7, 7},  "red");

    return regions;
}

ExampleSpecification2D_0::ExampleSpecification2D_0(RegularSymbolicModel& symb_model)
: SpecificationAutomaton(5, 5, create_transitions(), 0, std::vector<unsigned int>{3}, create_regions(), symb_model) {}