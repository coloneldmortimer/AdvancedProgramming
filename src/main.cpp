#include <iostream>
#include "../include/physical_constrains.hpp"
#include "physical_grid.cpp"
#include "jacobi.cpp"

int main () {
	double tolerance = 10E-10;
	int sweeps = 1E6;

	std::cout << "CHECKPOINT 1 - Standard-library baseline" << std::endl;

	// 1 - CREATION AND INITIALIZATION
    std::cout << "\n1. Creation and initialization of a 3x3 grid." << std::endl;
	Grid gridOne(3, 3);
	gridOne.printMatrix();



	// 2 - CALCULATION FOR A SIMPLE 3X3 GRID
    std::cout << "\n2. Calculation of the central point temperature." << std::endl;
    gridOne.computeSMTemperature(unif);
	gridOne.printMatrix();



	// 3 - COMPUTE JACOBI SOLUTION FOR A 9X7 GRID
	std::cout << "\n3. Jacobi solution for a 9x7 grid and temperature informations" << std::endl;
	Grid gridTwo(9, 7);

	std::cout << "Insert tolerance for Jacobi execution (es. 10E-10): ";
	if (!(std::cin >> tolerance)) {
		std::cerr << "Error: tolerance must be a double number!" << std::endl;
		return 1;
	}
	std::cout << "Insert maximum number of sweeps for Jacobi execution (es. 100000): ";
	if (!(std::cin >> sweeps)) {
		std::cerr << "Error: the maximum number of sweeps must be a positive integer!" << std::endl;
		return 1;
	}
	std::cout << std::endl;
	getJacobiSolution(gridTwo, tolerance, sweeps);



	// 4 - GENERATE A CSV FILE WITH RESULTS
	std::cout << "\n4. Generate CSV with all the data points" << std::endl;
	gridTwo.generateCSV();

	return 0;
}