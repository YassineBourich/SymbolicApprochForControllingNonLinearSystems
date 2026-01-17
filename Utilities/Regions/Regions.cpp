#include "Regions.hpp"

void Regions::add_region(std::vector<float> min_pt, std::vector<float> max_pt, std::string color) {
    rectangles.push_back(std::pair(min_pt, max_pt));
    colors.push_back(color);
}

std::pair<std::pair<std::vector<float>, std::vector<float>>, std::string> Regions::get_region(size_t i) const {
    return std::pair(rectangles.at(i), colors.at(i));
}

std::pair<std::vector<float>, std::vector<float>> Regions::get_rectangle(size_t i) const {
    return rectangles.at(i);
}

std::string Regions::get_color(size_t i) const {
    return colors.at(i);
}

size_t Regions::size() const {
    return rectangles.size();
}
