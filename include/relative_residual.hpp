#ifndef RELATIVE_RESIDUAL_HPP
#define RELATIVE_RESIDUAL_HPP

#include "physical_grid.hpp"
#include "source.hpp"
#include "thermal_problem.hpp"

// Compute relative residuals
double computeRelativeResidual(
const Grid2D<double>& grid,
    const HeatSource& source,
    const ThermalProblem& problem);

#endif
