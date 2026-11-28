#ifndef JACOBI_HPP
#define JACOBI_HPP

// Print informations of a Jacobi execution
void printJacobiInfo(bool converged, int iterations, double finalUpdate);

// Calculate the solution of the system using the Jacobi method
// tolerance: tolerance of the residual error
// maxIterations: maximum number of iterations for the method
void getJacobiSolution(double tolerance, unsigned int maxIterations);


#endif
