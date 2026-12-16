
#include <iostream>
#include <cmath>
#include <stdexcept>
#include <utility>
#include <limits>

#include "jacobi.hpp"
#include "source.hpp"
#include "thermal_problem.hpp"
#include "physical_grid.hpp"


SolverOptions::SolverOptions(double tolerance, std::size_t maxIterations):
tolerance(tolerance), maxIterations(maxIterations) {
    if (maxIterations == 0) {
        throw std::invalid_argument("Number of iterations must be a positive integer");
    }

    if (tolerance <= 0 || !std::isfinite(tolerance)) {
        throw std::invalid_argument("Tolerance must be positive and finite");
    }
}


SolverResult::SolverResult(Grid2D<double> grid, bool convergedFlag,
                           std::size_t iterations, double finalUpdate):
grid(std::move(grid)), converged(convergedFlag),
iterations(iterations), finalUpdate(finalUpdate) {
    if (iterations == 0) {
        throw std::invalid_argument("Invalid number of iterations: It must be a positive integer");
    }

    if (finalUpdate < 0 || !std::isfinite(finalUpdate)) {
        throw std::invalid_argument("Invalid maximum temperature update: It must be non-negative and finite");
    }
}


JacobiSolver::JacobiSolver(const SolverOptions& jacobiOptions,
                           const ThermalProblem& thermalProblem):
jacobiOptions(jacobiOptions), thermalProblem(thermalProblem) {
    if (jacobiOptions.maxIterations == 0) {
        throw std::invalid_argument("Number of iterations must be a positive integer");
    }

    if (jacobiOptions.tolerance <= 0 || !std::isfinite(jacobiOptions.tolerance)) {
        throw std::invalid_argument("Tolerance must be positive and finite");
    }
}


void JacobiSolver::printInfo(const SolverResult& result) {
    std::cout << "\nJacobi execution informations:";

    if (result.converged == true) {
        std::cout << "\nSolution calculated in "
                  << result.iterations
                  << " iterations with a maximum temperature update of "
                  << result.finalUpdate << "." << std::endl;
    } else {
        std::cout << "\nJacobi didn't converge with used conditions. After "
                  << result.iterations
                  << " iterations the maximum temperature update is "
                  << result.finalUpdate << "." << std::endl;
    }
}


SolverResult JacobiSolver::solve(Grid2D<double>& grid,
                                const HeatSource& source) const {

    // Grid limits
    std::size_t nx = grid.getTotColumns();
    std::size_t ny = grid.getTotRows();

    // Thermal problem constants
    const double L_X = thermalProblem.getLx();
    const double L_Y = thermalProblem.getLy();
    const double K = thermalProblem.getK();
    const double H = thermalProblem.getH();
    const double T_AMB = thermalProblem.getTAmb();

    // Check physical parameters
    if (nx < 3 || ny < 3 ||
        this->jacobiOptions.tolerance <= 0 ||
        !std::isfinite(this->jacobiOptions.tolerance) ||
        this->jacobiOptions.maxIterations == 0) {
        throw std::invalid_argument("Invalid Jacobi parameters");
    }

    if (K <= 0 || H <= 0 || L_X <= 0 || L_Y <= 0 ||
        !std::isfinite(K) || !std::isfinite(H) ||
        !std::isfinite(L_X) || !std::isfinite(L_Y) ||
        !std::isfinite(T_AMB)) {
        throw std::invalid_argument("Invalid physical parameters");
    }

    // Initialize the two grids used for the computation
    Grid2D<double> oldGrid = grid;
    Grid2D<double> newGrid(nx, ny, this->thermalProblem);

    // Grid spacing and coefficients
    double dx = L_X / (nx-1);
    double dy = L_Y / (ny-1);
    double ax = K / (dx*dx);
    double ay = K / (dy*dy);
    double denominator = 2*(ax+ay) + H;
    std::size_t k = 0;
    double maxChange = 0;
    bool converged = false;

    // Execute the iterations
    while (k < this->jacobiOptions.maxIterations) {
        maxChange = 0;

        for (std::size_t j = 1; j < ny - 1; j++) {
            for (std::size_t i = 1; i < nx - 1; i++) {
                double left = oldGrid.getValue(i - 1, j);
                double right = oldGrid.getValue(i + 1, j);
                double top = oldGrid.getValue(i, j + 1);
                double bottom = oldGrid.getValue(i, j - 1);
                double q = source.value(i * dx, j * dy, thermalProblem);

                double newValue = (q + H * T_AMB +
                    ax * (left + right) + ay * (top + bottom)) / denominator;

                newGrid.setValue(i, j, newValue);

                double change = std::abs(newValue - oldGrid.getValue(i, j));

                if (change > maxChange) {
                    maxChange = change;
                }
            }
        }

        k++;

        // Swap the two grids instead of copying their elements
        std::swap(oldGrid, newGrid);

        if (maxChange <= this->jacobiOptions.tolerance) {
            converged = true;
            break;
        }
    }

    // Build the object and return it
    grid = oldGrid;
    SolverResult result(grid, converged, k, maxChange);
    return result;
}
