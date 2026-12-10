#ifndef JACOBI_HPP
#define JACOBI_HPP

#include "physical_grid.hpp"
#include "source.hpp"

struct SolverResult {
    Grid2D<double> grid;
    bool converged;
    std::size_t iterations;
    double finalUpdate;

    SolverResult(Grid2D<double> grid, bool convergedFlag,
                 std::size_t iterations, double finalUpdate);
};

struct SolverOptions {
    double tolerance;
    std::size_t maxIterations;

    SolverOptions(double tolerance, std::size_t maxIterations);
};

class JacobiSolver {
private:
    SolverOptions jacobiOptions;
    ThermalProblem thermalProblem;

public:
    JacobiSolver(const SolverOptions& jacobiOptions,
                 const ThermalProblem& thermalProblem = ThermalProblem());

    // Calculate the solution of the system using the Jacobi method
    // grid: grid to compute
    // source: source to use in the computation
    SolverResult solve(Grid2D<double>& grid, const HeatSource& source) const;

    // Print the result of a Jacobi execution
    static void printInfo(const SolverResult& result);
};

#endif
