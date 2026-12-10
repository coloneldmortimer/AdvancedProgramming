#undef NDEBUG
#include <cassert>
#include <cmath>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>

#include "CLI_manager.hpp"
#include "jacobi.hpp"
#include "manufactured_error_analysis.hpp"
#include "physical_grid.hpp"
#include "source.hpp"
#include "source_factory.hpp"
#include "thermal_problem.hpp"
#include "validation.hpp"

template <typename ExType, typename Fn>
bool throws(const Fn& fn) {
    try {
        fn();
    } catch (const ExType&) {
        return true;
    }
    return false;
}

// TEST 1 - Grid indexing, boundaries, and 3x3 analytical check ----------------
void test_grid_and_3x3_analytical() {
    const std::size_t nx = 3;
    const std::size_t ny = 3;
    ThermalProblem problem;
    const double T_AMB = problem.getTAmb();

    // Test dimensions return function
    Grid2D<double> test_grid(nx, ny, problem);
    assert(test_grid.getTotColumns() == nx);
    assert(test_grid.getTotRows() == ny);

    // Test index return function
    for (std::size_t j = 0; j < ny; ++j) {
        for (std::size_t i = 0; i < nx; ++i) {
            assert(test_grid.getIndex(i, j) == j * nx + i);
            assert(test_grid.getValue(i, j) == T_AMB);
        }
    }

    // Test set temperature function
    test_grid.setValue(1, 1, 310.5);
    assert(test_grid.getValue(1, 1) == 310.5);
    assert(test_grid.getValue(2, 1) == T_AMB);

    // Test function that builds interior index map
    Grid2D<std::size_t> indexMap = buildInteriorIndexMap(5, 5, problem);

    assert(indexMap.getValue(1, 1) == 0);
    assert(indexMap.getValue(2, 1) == 1);
    assert(indexMap.getValue(3, 1) == 2);

    assert(indexMap.getValue(1, 2) == 3);
    assert(indexMap.getValue(2, 2) == 4);
    assert(indexMap.getValue(3, 2) == 5);

    assert(indexMap.getValue(1, 3) == 6);
    assert(indexMap.getValue(2, 3) == 7);
    assert(indexMap.getValue(3, 3) == 8);

    // Hand-computed 3x3 simple model check
    UniformSource source;
    Grid2D<double> grid3(3, 3, problem);
    grid3.computeSMTemperature(source, problem);
    assert(std::abs(grid3.getValue(1, 1) - 338.1333403) < 1e-7);
    assert(grid3.getValue(0, 0) == T_AMB);
    assert(grid3.getValue(2, 2) == T_AMB);
}

// TEST 2 - Dynamic polymorphism via std::unique_ptr<HeatSource> ---------------
void test_polymorphic_sources() {
    ThermalProblem problem;
    ProgramOptions options;

    // Uniform
    options.sourceType = "uniform";
    std::unique_ptr<HeatSource> uniform = createSource(options);
    assert(uniform->value(0.8, 0.5, problem) == 600.0);
    assert(uniform->value(0.1, 0.1, problem) == 600.0);

    // HotSpot (1200 inside [0.60, 1.00] x [0.35, 0.65], 600 outside)
    options.sourceType = "hotspot";
    std::unique_ptr<HeatSource> hotspot = createSource(options);
    assert(hotspot->value(0.8, 0.5, problem) == 1200.0);
    assert(hotspot->value(0.60, 0.35, problem) == 1200.0);
    assert(hotspot->value(0.1, 0.1, problem) == 600.0);

    // Manufactured (zero on boundaries, positive at center)
    options.sourceType = "manufactured";
    std::unique_ptr<HeatSource> manufactured = createSource(options);
    assert(std::abs(manufactured->value(0.0, 0.5, problem)) < 1e-12);
    assert(std::abs(manufactured->value(0.8, 0.0, problem)) < 1e-12);
    const double pi = std::acos(-1.0);
    const double expected_center =
        (problem.getK() * (pi * pi / (problem.getLx() * problem.getLx()) +
                           pi * pi / (problem.getLy() * problem.getLy())) +
         problem.getH()) *
        20.0;
    assert(std::abs(manufactured->value(0.8, 0.5, problem) - expected_center) < 1e-12);
}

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

// TEST 4 - Validation and error handling --------------------------------------
void test_validation_and_errors() {
    ThermalProblem problem;
    Grid2D<double> valid_grid(4, 4, problem);

    // Grid2D errors
    assert(throws<std::invalid_argument>([] { Grid2D<double> bad(2, 3); }));
    assert(throws<std::invalid_argument>([] { Grid2D<double> bad(3, 0); }));
    assert(throws<std::out_of_range>([&] { (void)valid_grid.getValue(4, 0); }));
    assert(throws<std::invalid_argument>([&] {
        valid_grid.setValue(1, 1, std::numeric_limits<double>::quiet_NaN());
    }));
    assert(throws<std::runtime_error>([&] {
        UniformSource s;
        valid_grid.computeSMTemperature(s, problem); // not 3x3
    }));

    // ThermalProblem errors
    assert(throws<std::invalid_argument>([] { ThermalProblem bad(-1.0); }));
    assert(throws<std::invalid_argument>([] { ThermalProblem bad(1.6, 1.0, 0.0); }));
    assert(throws<std::invalid_argument>([] {
        ThermalProblem bad(1.6, 1.0, 0.45, 10.0, std::numeric_limits<double>::quiet_NaN());
    }));

    // SolverOptions errors
    assert(throws<std::invalid_argument>([] { SolverOptions bad(0.0, 100); }));
    assert(throws<std::invalid_argument>([] { SolverOptions bad(-1e-5, 100); }));
    assert(throws<std::invalid_argument>([] {
        SolverOptions bad(std::numeric_limits<double>::infinity(), 100);
    }));
    assert(throws<std::invalid_argument>([] { SolverOptions bad(1e-10, 0); }));

    // Source & factory & output path errors
    assert(throws<std::invalid_argument>([] { UniformSource bad(-10.0); }));
    assert(throws<std::out_of_range>([&] {
        HotSpotSource s;
        (void)s.value(2.0, 0.5, problem);
    }));
    assert(throws<std::invalid_argument>([] {
        ProgramOptions options;
        options.sourceType = "invalid";
        (void)createSource(options);
    }));
    assert(throws<std::invalid_argument>([] { validateOutputFile("temperature.txt"); }));
    assert(throws<std::runtime_error>([&] {
        valid_grid.generateCSV("non_existent_dir/out.csv");
    }));
}


// -----------------------------------------------------------------------------
int main() {
    test_grid_and_3x3_analytical();
    test_polymorphic_sources();
    test_jacobi_and_manufactured();
    test_validation_and_errors();

    std::cout << "All 4 Checkpoint 2 tests passed.\n";
    return 0;
}