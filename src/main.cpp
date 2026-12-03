#include <iostream>
#include "../include/source.hpp"
#include "../include/physical_grid.hpp"
#include "../include/jacobi.hpp"
#include "../include/thermal_problem.hpp"

int main (int argc, char* argv[]) {
	double tolerance;
	std::size_t sweeps;

	// Check if the program has been opened specifing the two arguments
	if (argc != 3) {
        std::cerr << "Usage: ./solar_panel <tolerance> <sweeps>\n";
        return 1;
    }
	
	try {
    	tolerance = std::stod(argv[1]);
    	sweeps = std::stoull(argv[2]);
	}
	catch (const std::exception& e) {
    	std::cerr << "Invalid input: " << e.what() << '\n';
    	return 1;
	}

	// Jacobi 
	ThermalProblem thermalProblem;
	SolverOptions jacobiOptions(tolerance, sweeps);
	UniformSource uniformSource;

	std::cout << "CHECKPOINT 1 - Standard-library baseline" << std::endl;

	// 1 - CREATION AND INITIALIZATION
    std::cout << "\n1. Creation and initialization of a 3x3 grid." << std::endl;
	Grid2D gridOne(3, 3);
	gridOne.printMatrix();



	// 2 - CALCULATION FOR A SIMPLE 3X3 GRID
    std::cout << "\n2. Calculation of the central point temperature." << std::endl;
    gridOne.computeSMTemperature(uniformSource);
	gridOne.printMatrix();



	// 3 - COMPUTE JACOBI SOLUTION FOR A 9X7 GRID
	std::cout << "\n3. Jacobi solution for a 9x7 grid and temperature informations" << std::endl;
	Grid2D gridTwo(9, 7);
	JacobiSolver gridTwoSolver(jacobiOptions);
	gridTwoSolver.solve(gridTwo, uniformSource);



	// 4 - GENERATE A CSV FILE WITH RESULTS
	std::cout << "\n4. Generate CSV with all the data points" << std::endl;
	gridTwo.generateCSV();

	return 0;
}
