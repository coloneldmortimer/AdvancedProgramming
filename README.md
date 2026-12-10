# Project for the 'Advanced Programming for Computational Sciences' course offered in SISSA

## Group members: Mattia Siega, Alessio Scatigna

### Project track: [1 - Solar panel](https://github.com/pcafrica/apcs_2026-2027/blob/main/projects/project_1_solar_panel.md)

Develop a C++ program for computing the steady-state temperature of a simplified photovoltaic panel. The work starts from a transparent standard-library implementation and grows into a reusable library with sparse solvers, tests, CMake, Python bindings, and comparison with SciPy.

---

## Repository Structure

- `include/`
  - `thermal_problem.hpp`: `ThermalProblem` class encapsulating domain dimensions (L_X, L_Y) and physical constants (K, H, T_AMB).
  - `temperature_info.hpp`: `TemperatureInfo` struct storing a temperature value and its flat index.
  - ==(MOD)== `source.hpp`: Abstract `HeatSource` interface and concrete implementations (`UniformSource`, `HotSpotSource`, `ManufacturedSource`).
  - ==(NEW)== `source_factory.hpp`: Runtime function (`createSource`) returning `std::unique_ptr<HeatSource>`.
  - ==(MOD)== `physical_grid.hpp`: `Grid2D<T>` class template managing the 2D grid, coordinate conversions, diagnostics, and CSV output.
  - `jacobi.hpp`: Declaration of the Jacobi iterative solver (`getJacobiSolution`) and summary printer (`printJacobiInfo`).
  - ==(NEW)== `manufactured_error_analysis.hpp`: `ErrorNorms` and `computeManufacturedErrors` for manufactured-solution validation.
  - ==(NEW)== `CLI_manager.hpp`: `ProgramOptions`, `parseArguments`, and `printHelp` needed to manage CLI inputs.
  - ==(NEW)== `validation.hpp`: `validateOutputFile` needed to validate output file name (it must end with '.csv').
- `src/`
  - Implementation files for the library (`solar_panel_lib`) and `main.cpp` for the CLI executable (`solar_panel`).
- `tests/tests.cpp`: Four `<cassert>` unit tests.
- `scripts/test.sh`: Helper script to build and run tests.
- `CMakeLists.txt`: Build configuration defining `solar_panel_lib`, `solar_panel`, and `tests`.  

Modified structures are marked as ==(MOD)== while new structures are marked with ==(NEW)==.  
Notice that code can differ also in files that are not marked.

---

## Architecture & Key Design Choices

### Template Design (`Grid2D<T>`)

`Grid2D<T>` stores the complete grid in a flat `std::vector<T>`, manages conversions between coordinates and matrix/vector indeces and implement methods to access and visualize grid data (such as `printMatrix()` or `generateCSV(...)`) in a single class template. This avoids duplicating grid management, sizing validation, and 2D accessors across different element types, such as `Grid2D<double>` or `Grid2D<std::size_t>`.

### Grid Representation & Coordinate Conversions

For an $N_x \times N_y$ grid ($N_x \ge 3$, $N_y \ge 3$):

- **Flat index:** $\text{index}(i, j) = j \cdot N_x + i$  
- **Physical coordinates:** $x_i = L_x \frac{i}{N_x - 1}$, $y_j = L_y \frac{j}{N_y - 1}$
- **Boundary initialization:** All nodes are initialized to `T_AMB` ($298.15\text{ K}$) by default, keeping Dirichlet boundaries fixed at `T_AMB`.

### $3 \times 3$ Analytical Verification

For a $3 \times 3$ grid, $\Delta x = 0.8\text{ m}$ and $\Delta y = 0.5\text{ m}$, leaving a single interior unknown at $(x_1, y_1) = (0.8, 0.5)$.
`Grid2D<T>::computeSMTemperature` computes its exact discrete value:  
$$T_{1,1} = T_{\text{amb}} + \frac{600}{2K\left(\frac{1}{\Delta x^2} + \frac{1}{\Delta y^2}\right) + H} \approx 338.1333403\text{ K}$$

---

### Dynamic Polymorphism (`HeatSource`)

`HeatSource` defines a virtual destructor and `virtual double value(double x, double y, const ThermalProblem& thermalProblem) const = 0`. Three concrete sources derive from it:

- `UniformSource`: constant $600\text{ W/m}^2$ source.
- `HotSpotSource`: $1200\text{ W/m}^2$ inside $[0.60, 1.00] \times [0.35, 0.65]\text{ m}$, $600\text{ W/m}^2$ elsewhere.
- `ManufacturedSource`: source term matching $T_{\text{exact}}(x, y) = T_{\text{amb}} + 20 \sin(\pi x / L_x) \sin(\pi y / L_y)$.

At run time, `createSource(options)` returns a `std::unique_ptr<HeatSource>` selected from `--source`.

### Jacobi Solver & Error Handling

`JacobiSolver` takes `SolverOptions` (`tolerance`, `maxIterations`) and a `ThermalProblem`, uses two full `Grid2D<double>` buffers (`oldGrid` and `newGrid`) swapped each sweep, and returns a `SolverResult` containing the solution grid, `converged` flag, `iterations`, and last maximum update $d$.

- Invalid grid sizes, non-positive physical/solver parameters, non-finite values, unknown sources, and invalid output paths throw `std::invalid_argument`, `std::out_of_range`, or `std::runtime_error`.
- Failure to converge within `maxIterations` sets `SolverResult::converged = false` and returns the last computed grid and $d$.

---

## Build & Run

### Build

Configure and build all targets (`solar_panel_lib`, `solar_panel`, `tests`) with:

```bash
`./scripts/build.sh`
```

Run the CLI application (defaults: `--nx 65 --ny 41 --source uniform --tolerance 1e-10 --max-iterations 100000 --output temperature.csv`):

```bash
./build/solar_panel
```

Or by specifing one or more parameters as following:

```bash
./build/solar_panel --nx 17 --ny 11 --source manufactured \                              
            --tolerance 1e-10 --max-iterations 100000 \
            --output temperature.csv
```

Accepted arguments are:

```txt
--nx N                 Horizontal grid points (default: 65)
--ny N                 Vertical grid points (default: 41)
--source TYPE          Heat source (default: uniform)
                       uniform | hotspot | manufactured
--tolerance VALUE      Convergence tolerance (default: 1e-10)
--max-iterations N     Maximum iterations (default: 100000)
--output FILE          Output CSV file (default: temperature.csv)
--help                 Show this help message
```

### CSV Output

When converged, the program writes `output/<filename>` with header `x,y,temperature` and prints each element of the vector sequentally with `std::numeric_limits<double>::max_digits10`.

---

## Tests

Checkpoint 2 tests are located in `tests/tests.cpp` and use `<cassert>` (with `#undef NDEBUG` so checks remain active under `-O2`):

1. `test_grid_and_3x3_analytical`: `Grid2D` indexing, boundary initialization, `setValue`/`getValue`, and $3 \times 3$ closed-form check ($\approx 338.1333403\text{ K}$).
2. `test_polymorphic_sources`: runtime selection of `UniformSource`, `HotSpotSource`, and `ManufacturedSource` through `std::unique_ptr<HeatSource>`.
3. `test_jacobi_and_manufactured`: non-convergence flag (`maxIterations = 1`), $9 \times 7$ uniform convergence, and $17 \times 11$ manufactured-solution verification ($E_2 < 0.04\text{ K}$, $E_\infty < 0.06\text{ K}$).
4. `test_validation_and_errors`: exceptions for invalid grid sizes, out-of-range/non-finite inputs, invalid `ThermalProblem`/`SolverOptions`, unknown sources, and invalid `.csv` output paths.

Run tests with:

```bash
./build/tests
```
