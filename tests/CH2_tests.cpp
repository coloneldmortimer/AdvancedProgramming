/*
#include <iostream>
#include "../include/source.hpp"
#include "../include/physical_grid.hpp"
#include "../include/jacobi.hpp"
#include "../include/thermal_problem.hpp"

int main (int argc, char* argv[]) {
	std::size_t nx;
	std::size_t ny;
	double tolerance;
	std::size_t sweeps;
	std::string filename;

	// Check if the program has been opened specifing the two arguments
	if (argc != 7) {
        std::cerr << "Usage: ./solar_panel <n. of horizontal points> <n. of vertical points> <source> <tolerance> <sweeps> <output file name>\n";
        return 1;
    }
	
	try {
		nx = std::stod(argv[1]);
    	ny = std::stoull(argv[2]);
    	tolerance = std::stod(argv[4]);
    	sweeps = std::stoull(argv[5]);
	}
	catch (const std::exception& e) {
    	std::cerr << "Invalid input: " << e.what() << '\n';
    	return 1;
	}

	if(argv[3] == "uniform") {UniformSource source;}
	else if(argv[3] == "hotspot") {HotSpotSource source;}
	else if(argv[3] == "manufactured") {ManufacturedSource source;}
	else {
		std::cerr << "Invalid input: specified source not valid (possible values: 'uniform', 'hotspost', 'manufactured')\n";
    	return 1;
	}


	// Jacobi 
	ThermalProblem thermalProblem;
	SolverOptions jacobiOptions(tolerance, sweeps);

	ManufacturedSource manufacturedSource;


	// CHECKPOINT 1 ------------------------------------------------------------
	std::cout << "CHECKPOINT 1 - Standard-library baseline" << std::endl;

	// 1 - CREATION AND INITIALIZATION
    std::cout << "\n1. Creation and initialization of a 3x3 grid." << std::endl;
	Grid2D gridOne(3, 3);
	gridOne.printMatrix();



	// 2 - CALCULATION FOR A SIMPLE 3X3 GRID
    std::cout << "\n2. Calculation of the central point temperature." << std::endl;
    gridOne.computeSMTemperature(uniformSource, thermalProblem);
	gridOne.printMatrix();



	// 3 - COMPUTE JACOBI SOLUTION FOR A 9X7 GRID
	std::cout << "\n3. Jacobi solution for a 9x7 grid and temperature informations" << std::endl;
	Grid2D gridTwo(9, 7);
	JacobiSolver gridTwoSolver(jacobiOptions);
	gridTwoSolver.printInfo(gridTwoSolver.solve(gridTwo, uniformSource));



	// 4 - GENERATE A CSV FILE WITH RESULTS
	std::cout << "\n4. Generate CSV with all the data points" << std::endl;
	gridTwo.generateCSV();


	// CHECKPOINT 2 ------------------------------------------------------------
	std::cout << "\nCHECKPOINT 2 - Reusable C++ design" << std::endl;

	// 1 - COMPUTE JACOBI SOLUTION FOR A 9X7 GRID
	std::cout << "\n3. Jacobi solution for a 17x11 grid and temperature informations" << std::endl;
	Grid2D gridThree(17, 11);
	JacobiSolver gridThreeSolver(jacobiOptions);
	gridThreeSolver.printInfo(gridThreeSolver.solve(gridThree, manufacturedSource));

	return 0;
}
*/
