#ifndef MANUFACTURED_ERROR_ANALYSIS_HPP
#define MANUFACTURED_ERROR_ANALYSIS_HPP

#include "physical_grid.hpp"
#include "thermal_problem.hpp"

struct ErrorNorms {
    double e2;
    double eInf;
};

// Function to compute manufactured error norms
ErrorNorms computeManufacturedErrors(const Grid2D<double>& grid, const ThermalProblem& problem);

#endif
