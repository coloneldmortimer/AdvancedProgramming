
#include <iostream>
#include "../include/source.hpp"
#include <memory>
#include "../include/physical_grid.hpp"
#include "../include/jacobi.hpp"
#include "../include/thermal_problem.hpp"
#include "../include/CLI_manager.hpp"
#include "../include/source_factory.hpp"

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
        Grid2D<double> gridThree(options.nx, options.ny, thermalProblem);
        JacobiSolver gridSolver(jacobiOptions, thermalProblem);

        // Calculate solution
        SolverResult jacobiResult = gridSolver.solve(gridThree, *source);

        // Print informations and generate csv file
        gridSolver.printInfo(jacobiResult);
        jacobiResult.grid.generateCSV(options.outputFile);

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
