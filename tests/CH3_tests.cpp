
#undef NDEBUG
#include <cassert>
#include <cmath>
#include <iostream>

#include "../include/eigen_solver.hpp"
#include "../include/source.hpp"
#include "../include/thermal_problem.hpp"


// TEST 1 - Eigen solution for a 3x3 grid
void test_eigen_3x3() {

    ThermalProblem problem;
    UniformSource source;

    Grid2D<double> grid(3, 3, problem);
    EigenSolver solver(problem);

    EigenResult result = solver.solve(grid, source);

    assert(std::abs(grid.getValue(1, 1) - 338.1333403) < 1e-7);

    assert(result.unknowns == 1);
    assert(result.nonZeros == 1);
    assert(result.relativeResidual < 1e-12);

    // Check boundary temperatures
    assert(grid.getValue(0, 0) == problem.getTAmb());
    assert(grid.getValue(2, 2) == problem.getTAmb());
}


// TEST 2 - Sparse matrix for a 33x21 grid
void test_eigen_sparse_matrix() {

    ThermalProblem problem;
    UniformSource source;

    Grid2D<double> grid(33, 21, problem);
    EigenSolver solver(problem);

    EigenResult result = solver.solve(grid, source);

    assert(result.unknowns == 589);
    assert(result.nonZeros == 2845);
    assert(result.relativeResidual < 1e-10);
}


int main() {

    test_eigen_3x3();
    test_eigen_sparse_matrix();

    std::cout << "All CH3 tests passed.\n";

    return 0;
}
