
#include <iostream>
#include <memory>
#include <cmath>
#include <limits>
#include <iomanip>

#include "source.hpp"
#include "physical_grid.hpp"
#include "jacobi.hpp"
#include "thermal_problem.hpp"
#include "CLI_manager.hpp"
#include "source_factory.hpp"
#include "manufactured_error_analysis.hpp"
#include "relative_residual.hpp"

// Print simulation statistics:
// - Grid size
// - Interior unknows
// - Matrix non-zeros
// - Relative residual
// - Maximum temperature
// - Maximum coordinates
// - Mean temperature
void printSimulationStatistics(
    const Grid2D<double>& grid,
    const ThermalProblem& problem,
    const HeatSource& source)
{
    // Get grid dimensions
    const std::size_t nx = grid.getTotColumns();
    const std::size_t ny = grid.getTotRows();

    // Calculate number of interior unknows
    const std::size_t interiorUnknowns = (nx - 2) * (ny - 2);

    // Calculate number of nonzero elements of the five-point finite difference matrix
    const std::size_t matrixNonzeros = 5 * interiorUnknowns - 2 * (nx - 2) - 2 * (ny - 2);


    // Get maximum temperature informations
    TemperatureInfo maxTemperatureInfo = grid.getMaxTemperature();
    const double maxTemperature = maxTemperatureInfo.value;
    double xMaxTemperature = maxTemperatureInfo.x;
    double yMaxTemperature = maxTemperatureInfo.y;

    // Get mean temperature informations
    const double meanTemperature = grid.getMeanTemperature();

    // Compute relative residual
    const double relativeResidual = computeRelativeResidual(grid, source, problem);

    std::cout << std::setprecision(10);

    std::cout << "\n--- Simulation statistics ---\n";

    std::cout << "Grid size: "
              << nx << " x " << ny << '\n';

    std::cout << "Interior unknowns: "
              << interiorUnknowns << '\n';

    std::cout << "Matrix nonzeros: "
              << matrixNonzeros << '\n';

    std::cout << "Relative residual: "
              << relativeResidual << '\n';

    std::cout << "Maximum temperature: "
              << maxTemperature << " K\n";

    std::cout << "Maximum coordinates: ("
              << xMaxTemperature << ", " << yMaxTemperature << ") m\n";

    std::cout << "Mean temperature: "
              << meanTemperature << " K\n";
}


int main(int argc, char* argv[])
{
    try {
        // Parse and check arguments
        ProgramOptions options = parseArguments(argc, argv);

        // Create the select heat source
        std::unique_ptr<HeatSource> source = createSource(options);

        // Create thermal problem and solver options
        ThermalProblem thermalProblem;
        SolverOptions jacobiOptions(options.tolerance, options.maxIterations);

        // Create grid and solver
        Grid2D<double> grid(options.nx, options.ny, thermalProblem);

        JacobiSolver gridSolver(jacobiOptions, thermalProblem);

        std::cout << "\nJacobi solution for a "
                  << options.nx << "x" << options.ny
                  << " grid with "
                  << options.sourceType
                  << " heat source:\n";

        // Calculate jacobi solution
        SolverResult jacobiResult = gridSolver.solve(grid, *source);

        // Print solver information
        gridSolver.printInfo(jacobiResult);

        if (jacobiResult.converged) {
            // Print matrix
            jacobiResult.grid.printMatrix();

            // Print simulation statistics
            printSimulationStatistics(
                jacobiResult.grid,
                thermalProblem,
                *source
            );

            // Print manufactured solution error norms if manufactured source has been used
            if (options.sourceType == "manufactured") {

                ErrorNorms err = computeManufacturedErrors(
                    jacobiResult.grid,
                    thermalProblem
                );

                std::cout << "\nManufactured errors:\n";
                std::cout << "E2: " << err.e2 << " K\n";
                std::cout << "E_inf: " << err.eInf << " K\n";
            }

            // Generate CSV output file
            jacobiResult.grid.generateCSV(options.outputFile);

        } else {
            std::cerr << "\nWarning: Jacobi solver did not converge. "
                      << "Statistics and CSV output were not generated.\n";
        }

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
