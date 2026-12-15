#undef NDEBUG
#include <cassert>

#include "jacobi.hpp"
#include "manufactured_error_analysis.hpp"
#include "physical_grid.hpp"
#include "source.hpp"
#include "thermal_problem.hpp"

// TEST 3 - Jacobi solver: convergence, non-convergence, and 17x11 manufactured
void test_jacobi_and_manufactured() {
    ThermalProblem problem;
    const double T_AMB = problem.getTAmb();

    // Non-convergence check (maxIterations = 1 on 9x7 must set converged = false)
    UniformSource uniform;
    Grid2D<double> grid_unconv(9, 7, problem);
    JacobiSolver short_solver(SolverOptions(1e-10, 1), problem);
    SolverResult unconv_res = short_solver.solve(grid_unconv, uniform);
    assert(!unconv_res.converged);
    assert(unconv_res.iterations == 1);
    assert(unconv_res.finalUpdate > 1e-10);

    // Full convergence on 9x7 uniform
    Grid2D<double> grid_unif(9, 7, problem);
    JacobiSolver solver(SolverOptions(1e-10, 100000), problem);
    SolverResult unif_res = solver.solve(grid_unif, uniform);
    assert(unif_res.converged);
    assert(unif_res.finalUpdate <= 1e-10);
    assert(unif_res.grid.getMeanTemperature() > T_AMB);

    // Manufactured solution verification on 17x11: E2 < 0.04 K, E_inf < 0.06 K
    ManufacturedSource manufactured;
    Grid2D<double> grid_man(17, 11, problem);
    SolverResult man_res = solver.solve(grid_man, manufactured);
    assert(man_res.converged);

    ErrorNorms err = computeManufacturedErrors(man_res.grid, problem);
    assert(err.e2 < 0.04);
    assert(err.eInf < 0.06);
}
