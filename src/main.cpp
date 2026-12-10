
#include <iostream>
#include <memory>

#include "source.hpp"
#include "physical_grid.hpp"
#include "jacobi.hpp"
#include "thermal_problem.hpp"
#include "CLI_manager.hpp"
#include "source_factory.hpp"
#include "manufactured_error_analysis.hpp"

int main(int argc, char* argv[]) {
    try {
        // Parse and check arguments
        ProgramOptions options = parseArguments(argc, argv);

        // Create the source corresponding to the parsed string
        std::unique_ptr<HeatSource> source = createSource(options);

        // Declaration of needed objects
        ThermalProblem thermalProblem;
        SolverOptions jacobiOptions(options.tolerance, options.maxIterations);

        // Solution
        std::cout << "\nJacobi solution for a " << options.nx << "x"
                  << options.ny << " grid with "
                  << options.sourceType << " heat source:" << std::endl;

		// Create grid and set jacobi solver
		Grid2D<double> grid(options.nx, options.ny, thermalProblem);
    JacobiSolver gridSolver(jacobiOptions, thermalProblem);

		// Calculate solution
		SolverResult jacobiResult = gridSolver.solve(grid, *source);

		// Print Jacobi execution informations
		gridSolver.printInfo(jacobiResult);

		// If source is manufactured print information about error norms
		if (options.sourceType == "manufactured" && jacobiResult.converged) {
    		ErrorNorms err = computeManufacturedErrors(jacobiResult.grid, thermalProblem);
    		std::cout << "Manufactured errors -> E2: " << err.e2
            << " K, E_inf: " << err.eInf << " K\n";
		}

		// If Jacobi converged generate .csv file
		if (jacobiResult.converged) {
			jacobiResult.grid.generateCSV(options.outputFile);
		}

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
