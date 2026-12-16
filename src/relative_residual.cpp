#include <cmath>

#include "relative_residual.hpp"
#include "physical_grid.hpp"
#include "source.hpp"
#include "thermal_problem.hpp"

// Compute relative residuals
double computeRelativeResidual(
    const Grid2D<double>& grid,
    const HeatSource& source,
    const ThermalProblem& problem)
{
    const std::size_t nx = grid.getTotColumns();
    const std::size_t ny = grid.getTotRows();

    const double dx = problem.getLx() / (nx - 1);
    const double dy = problem.getLy() / (ny - 1);

    const double K = problem.getK();
    const double H = problem.getH();
    const double T_amb = problem.getTAmb();

    const double ax = K / (dx * dx);
    const double ay = K / (dy * dy);
    const double denominator = 2.0 * (ax + ay) + H;

    double residualSquared = 0.0;
    double rhsSquared = 0.0;

    for (std::size_t j = 1; j < ny - 1; ++j) {
        for (std::size_t i = 1; i < nx - 1; ++i) {

            const double x = i * dx;
            const double y = j * dy;

            const double rhs = source.value(x, y, problem) + H * T_amb;

            const double AT =
                denominator * grid.getValue(i, j)
                - ax * (
                    grid.getValue(i - 1, j) +
                    grid.getValue(i + 1, j)
                )
                - ay * (
                    grid.getValue(i, j - 1) +
                    grid.getValue(i, j + 1)
                );

            const double residual = rhs - AT;

            residualSquared += residual * residual;
            rhsSquared += rhs * rhs;
        }
    }

    if (rhsSquared == 0.0) {
        return std::sqrt(residualSquared);
    }

    return std::sqrt(residualSquared / rhsSquared);
}