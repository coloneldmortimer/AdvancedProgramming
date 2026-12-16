#ifndef EIGEN_SOLVER_HPP
#define EIGEN_SOLVER_HPP

#include <cstddef>
#include "physical_grid.hpp"
#include "source.hpp"
#include "thermal_problem.hpp"

struct EigenResult {
    Grid2D<double> grid;
    std::size_t unknowns;
    std::size_t nonZeros;
    double relativeResidual;
};

class EigenSolver {
private:
    ThermalProblem thermalProblem;

public:
    EigenSolver(const ThermalProblem& thermalProblem = ThermalProblem());

    // Calculate the solution of the system using the Eigen solver
    // grid: grid to compute
    // source: source to use in the computation
    EigenResult solve(Grid2D<double>& grid, const HeatSource& source) const;
};

#endif
