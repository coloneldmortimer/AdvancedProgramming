#undef NDEBUG
#include <cassert>
#include <stdexcept>

#include "CLI_manager.hpp"
#include "jacobi.hpp"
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
