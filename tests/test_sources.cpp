#undef NDEBUG
#include <cassert>
#include <cmath>
#include <memory>

#include "CLI_manager.hpp"
#include "source.hpp"
#include "source_factory.hpp"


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
