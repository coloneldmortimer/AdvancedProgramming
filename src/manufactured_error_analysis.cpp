#include <cmath>
#include <algorithm>
#include <stdexcept>

#include "manufactured_error_analysis.hpp"
#include "physical_grid.hpp"
#include "thermal_problem.hpp"


// Function to compute manufactured temperature for a given point
double getManufacturedTemperature(double x, double y, const ThermalProblem& thermalProblem) {
    const double Lx = thermalProblem.getLx();
    const double Ly = thermalProblem.getLy();
    const double T_amb = thermalProblem.getTAmb();
    const double pi = std::acos(-1.0);

    return T_amb + 20 * std::sin(pi * x / Lx) * std::sin(pi * y / Ly);
}


// Function to compute manufactured error norms --------------------------------
ErrorNorms computeManufacturedErrors(const Grid2D<double>& grid, const ThermalProblem& thermalProblem){
    const double L_X = thermalProblem.getLx();
    const double L_Y = thermalProblem.getLy();
    const std::size_t nx = grid.getTotColumns();
    const std::size_t ny = grid.getTotRows();

    const std::size_t N = (nx - 2) * (ny - 2);

    double euclidianError = 0.0;
    double uniformError = 0.0;


    // Calculate errors only for internal nodes
    for (std::size_t j = 1; j < ny - 1; ++j) {
        for (std::size_t i = 1; i < nx - 1; ++i) {

            // Compute coordinates
            const double x = L_X * ((double) i / (nx-1));
	        const double y = L_Y * ((double) j / (ny-1));

            // Computed temperature
            const double computedTemperature = grid.getValue(i, j);

            // Manufactured temperature
            const double manufacturedTemperature = getManufacturedTemperature(x, y, thermalProblem);

            // Absolute error
            const double error = std::abs(computedTemperature - manufacturedTemperature);

            euclidianError += error * error;

            uniformError = std::max(uniformError, error);
        }
    }

    // Build the object and return it
    ErrorNorms result;

    result.e2 = std::sqrt(euclidianError / ((double) N));
    result.eInf = uniformError;

    return result;
}