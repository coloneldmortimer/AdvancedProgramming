#ifndef JACOBI_HPP
#define JACOBI_HPP

#include "physical_grid.hpp"

// Print informations of a Jacobi execution
void printJacobiInfo(bool converged, int iterations, double finalUpdate);

// Calculate the solution of the system using the Jacobi method
// tolerance: tolerance of the residual error
// maxIterations: maximum number of iterations for the method
void getJacobiSolution(Grid& grid, double tolerance, std::size_t maxIterations);


#endif
