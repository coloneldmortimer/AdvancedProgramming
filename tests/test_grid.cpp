#undef NDEBUG
#include <cassert>
#include <cmath>

#include "physical_grid.hpp"
#include "thermal_problem.hpp"

// TEST 1 - Grid indexing, boundaries, and 3x3 analytical check ----------------
void test_grid_and_3x3_analytical() {
    const std::size_t nx = 3;
    const std::size_t ny = 3;
    ThermalProblem problem;
    const double T_AMB = problem.getTAmb();

    Grid2D<double> test_grid(nx, ny, problem);
    assert(test_grid.getTotColumns() == nx);
    assert(test_grid.getTotRows() == ny);

    for (std::size_t j = 0; j < ny; ++j) {
        for (std::size_t i = 0; i < nx; ++i) {
            assert(test_grid.getIndex(i, j) == j * nx + i);
            assert(test_grid.getValue(i, j) == T_AMB);
        }
    }

    test_grid.setValue(1, 1, 310.5);
    assert(test_grid.getValue(1, 1) == 310.5);
    assert(test_grid.getValue(2, 1) == T_AMB);

    // Hand-computed 3x3 simple model check
    UniformSource source;
    Grid2D<double> grid3(3, 3, problem);
    grid3.computeSMTemperature(source, problem);
    assert(std::abs(grid3.getValue(1, 1) - 338.1333403) < 1e-7);
    assert(grid3.getValue(0, 0) == T_AMB);
    assert(grid3.getValue(2, 2) == T_AMB);
}
