#pragma once

// Regions class: stores rectangular regions for visualization
// Each region is defined by min/max points and a color for plotting
// Used to visualize target regions, obstacles, safe sets, etc.

#include <vector>
#include <string>

class Regions {
    private:
    std::vector<std::pair<std::vector<float>, std::vector<float>>> rectangles;  // [min_pt, max_pt] pairs
    std::vector<std::string> colors;  // Color for each region (for plotting)

    public:
    // Add a rectangular region defined by min and max points with specified color
    void add_region(std::vector<float> min_pt, std::vector<float> max_pt, std::string color);
    // Get region i: returns ((min_pt, max_pt), color)
    std::pair<std::pair<std::vector<float>, std::vector<float>>, std::string> get_region(size_t i) const;
    // Get rectangle bounds for region i
    std::pair<std::vector<float>, std::vector<float>> get_rectangle(size_t i) const;
    // Get color for region i
    std::string get_color(size_t i) const;
    // Get number of regions
    size_t size() const;
};