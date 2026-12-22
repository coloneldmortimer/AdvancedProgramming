#include <cmath>
#include <stdexcept>
#include <string>
#include <chrono>

#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>

#include "CLI_manager.hpp"
#include "physical_grid.hpp"
#include "thermal_problem.hpp"
#include "jacobi.hpp"
#include "eigen_solver.hpp"
#include "source.hpp"
#include "source_factory.hpp"
#include "relative_residual.hpp"

namespace py = pybind11;

// Convert Grid2D into a NumPy array
py::array_t<double> gridToNumpy(const Grid2D<double>& grid)
{
    const std::size_t nx = grid.getTotColumns();
    const std::size_t ny = grid.getTotRows();

    py::array_t<double> temperatures({
        static_cast<py::ssize_t>(ny),
        static_cast<py::ssize_t>(nx)
    });

    auto values = temperatures.mutable_unchecked<2>();

    for (std::size_t j = 0; j < ny; ++j) {
        for (std::size_t i = 0; i < nx; ++i) {
            values(
                static_cast<py::ssize_t>(j),
                static_cast<py::ssize_t>(i)
            ) = grid.getValue(i, j);
        }
    }

    return temperatures;
}

// Run the simulation and return temperatures and relative residual
py::tuple solvePython(
    const std::string& sourceType,
    std::size_t nx,
    std::size_t ny,
    double tolerance,
    std::size_t maxIterations,
    const std::string& solverType)
{
    // Check grid dimensions
    if (nx < 3 || ny < 3) {
        throw std::invalid_argument(
            "Grid dimensions must be at least 3."
        );
    }

    // Create program options object
    ProgramOptions options;
    options.nx = nx;
    options.ny = ny;
    options.sourceType = sourceType;
    options.tolerance = tolerance;
    options.maxIterations = maxIterations;

    // Declare thermal problem object
    ThermalProblem problem;

    // Create the source object
    auto source = createSource(options);

    // Create a double temperature grid of dimensions nx x ny
    // using thermal problem constants
    Grid2D<double> grid(nx, ny, problem);

    // Declare relative residual error
    double relativeResidual;

    // Declare solver execution time
    double solverTimeMs = 0.0;

    // Start measuring solver time
    auto start = std::chrono::steady_clock::now();

    // Solve the matrix with the given solver (jacobi or eigen)
    if (solverType == "jacobi") {

        SolverOptions solverOptions(tolerance, maxIterations);
        JacobiSolver solver(solverOptions, problem);

        SolverResult result = solver.solve(grid, *source);

        if (!result.converged) {
            throw std::runtime_error(
                "Jacobi solver did not converge."
            );
        }

        relativeResidual = computeRelativeResidual(result.grid, *source, problem);

    } else if (solverType == "eigen") {

        EigenSolver solver(problem);
        EigenResult result = solver.solve(grid, *source);

        relativeResidual = result.relativeResidual;

    } else {
        throw std::invalid_argument(
            "Unknown solver type: " + solverType
        );
    }

    // Stop measuring solver time
    auto end = std::chrono::steady_clock::now();

    solverTimeMs = std::chrono::duration<double, std::milli>(end - start).count();

    // Create a numpy array with grid temperatures
    py::array_t<double> temperatures = gridToNumpy(grid);

    // Get maximum temperature and its position
    TemperatureInfo maxInfo = grid.getMaxTemperature();

    // Define configuration parameters for python solver
    py::dict configuration;

    configuration["Lx"] = problem.getLx();
    configuration["Ly"] = problem.getLy();
    configuration["K"] = problem.getK();
    configuration["H"] = problem.getH();
    configuration["T_amb"] = problem.getTAmb();

    configuration["nx"] = nx;
    configuration["ny"] = ny;

    configuration["T_max"] = maxInfo.value;
    configuration["x_max"] = maxInfo.x;
    configuration["y_max"] = maxInfo.y;

    configuration["solver_time_ms"] = solverTimeMs;

    // Return the result
    return py::make_tuple(
        temperatures,
        relativeResidual,
        configuration
    );
}



PYBIND11_MODULE(solar_panel_py, m)
{
    m.doc() = "Python bindings for SolarPanel";

    // Thermal problem
    py::class_<ThermalProblem>(m, "ThermalProblem")
        .def(py::init<>());

    // Abstract base class
    py::class_<HeatSource>(m, "HeatSource")
        .def(
            "value",
            &HeatSource::value
        );

    // Uniform source
    py::class_<UniformSource, HeatSource>(
        m, "UniformSource"
    )
        .def(py::init<double>());

    // Hot spot source
    py::class_<HotSpotSource, HeatSource>(
        m, "HotSpotSource"
    )
        .def(py::init<>());

    // Manufactured source
    py::class_<ManufacturedSource, HeatSource>(
        m, "ManufacturedSource"
    )
        .def(py::init<>());

    // C++ solver
    m.def(
        "solve",
        &solvePython,
        py::arg("source") = "uniform",
        py::arg("nx") = 65,
        py::arg("ny") = 41,
        py::arg("tolerance") = 1e-10,
        py::arg("max_iterations") = 100000,
        py::arg("solver") = "eigen",
        "Solve the thermal problem and return temperatures and relative residual."
    );
}
