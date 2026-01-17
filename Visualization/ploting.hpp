#pragma once
#include <vector>
#include <unordered_map>
#include "../Concretization/ConcreteModel.hpp"
#include "../Utilities/Regions/Regions.hpp"

#ifdef _WIN32
#define POPEN _popen
#define PCLOSE _pclose
#else
#define POPEN popen
#define PCLOSE pclose
#endif

bool plot_trajectory(const std::vector<std::vector<float>>& t, const Regions& regions);