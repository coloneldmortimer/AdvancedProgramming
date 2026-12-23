# Project for the 'Advanced Programming for Computational Sciences' course offered in SISSA

## Group members: Mattia Siega, Alessio Scatigna

### Project track: [1 - Solar panel](https://github.com/pcafrica/apcs_2026-2027/blob/main/projects/project_1_solar_panel.md)

Develop a C++ program for computing the steady-state temperature of a simplified photovoltaic panel. Starting from a standard-library Jacobi baseline (Checkpoint 1), the project evolves into a reusable C++ library with templates, dynamic polymorphism, CMake, CTest (Checkpoint 2), an Eigen sparse direct solver, `pybind11` Python bindings, and SciPy verification/visualization (Checkpoint 3).

---

## Repository Structure

- `include/`
  - `thermal_problem.hpp`: `ThermalProblem` class encapsulating domain dimensions (`L_X`, `L_Y`) and physical constants (`K`, `H`, `T_AMB`).
  - `temperature_info.hpp`: `TemperatureInfo` struct storing a temperature value and its physical `(x, y)` coordinates.
  - `physical_grid.hpp`: `Grid2D<T>` class template managing the 2D grid, coordinate/index conversions, diagnostics, and CSV export.
  - `source.hpp`: Abstract `HeatSource` interface and concrete subclasses (`UniformSource`, `HotSpotSource`, `ManufacturedSource`).
  - `source_factory.hpp`: Runtime factory (`createSource`) returning `std::unique_ptr<HeatSource>`.
  - `jacobi.hpp`: Declaration of the Jacobi iterative solver (`getJacobiSolution`) and summary printer (`printJacobiInfo`).
  - `eigen_solver.hpp`: `EigenResult` and `EigenSolver` assembling and solving the sparse system via Eigen.
  - `manufactured_error_analysis.hpp`: `ErrorNorms` and `computeManufacturedErrors` for manufactured-solution error evaluation.
  - `CLI_manager.hpp`: `ProgramOptions`, `parseArguments`, and `printHelp` needed to manage CLI inputs.
  - `validation.hpp`: `validateOutputFile` needed to validate output file name (it must end with '.csv').
- `src/`
  - Library sources compiled into `solar_panel_lib`, `python_bindings.cpp` for the `solar_panel_py` module, and `main.cpp` for the `solar_panel` CLI executable.
- `python/`
  - `solar_panel.py`: Python CLI entry point calling `solar_panel_py`, SciPy comparison, and plotting.
  - `compare_solutions.py`: Independent SciPy sparse assembly (`scipy.sparse.lil_matrix` + `spsolve`) and comparison against the C++ binding.
  - `panel_visualizer.py`: 2D temperature field visualization (`matplotlib`).
- `tests/`
  - `main_tests.cpp`, `test_grid.cpp`, `test_sources.cpp`, `test_jacobi.cpp`, `test_eigen.cpp`, `test_validation.cpp`: Unit tests for grid, sources, Jacobi/manufactured accuracy, validation and Eigen sparse solver ($3 \times 3$ and $33 \times 21$).
- `scripts/`: `build.sh` and `test.sh` helper scripts.
- `CMakeLists.txt`: CMake configuration defining `solar_panel_lib`, `solar_panel`, `solar_panel_py`, `tests`, and CTest targets.

---

## Architecture & Key Design Choices

### Template Design (`Grid2D<T>`)

`Grid2D<T>` stores the complete $N_x \times N_y$ grid ($N_x \ge 3$, $N_y \ge 3$) in a flat row-major `std::vector<T>` (`index(i, j) = j * nx + i`), centralizing bounds checking, coordinate conversions, and element access in a single class template.
Explicit instantiations (`Grid2D<double>` and `Grid2D<std::size_t>`) avoid duplicating container logic across data types.

### Dynamic Polymorphism (`HeatSource`)

`HeatSource` defines a virtual destructor and `virtual double value(double x, double y, const ThermalProblem& thermalProblem) const = 0`.
Three concrete sources derive from it and are selected at run time through `std::unique_ptr<HeatSource>` (`createSource`):

- `UniformSource`: constant $600\text{ W/m}^2$ source.
- `HotSpotSource`: $1200\text{ W/m}^2$ inside $[0.60, 1.00] \times [0.35, 0.65]\text{ m}$, $600\text{ W/m}^2$ elsewhere.
- `ManufacturedSource`: source term matching $T_{\text{exact}}(x, y) = T_{\text{amb}} + 20 \sin(\pi x / L_x) \sin(\pi y / L_y)$.

### Solvers (`JacobiSolver` & `EigenSolver`)

- **`JacobiSolver`**: Uses two full `Grid2D<double>` buffers (`oldGrid` and `newGrid`) swapped each sweep, stopping when:

$$
d = \max_{i,j}|T^{(k+1)}_{i,j} - T^{(k)}_{i,j}| \le \text{tolerance}
$$

or at `maxIterations`, and returning `SolverResult` (`converged` flag, `iterations`, and final $d$).
- **`EigenSolver`**: Assembles the $(N_x - 2)(N_y - 2)$ interior five-point finite-difference system into `Eigen::SparseMatrix<double>` via `Eigen::Triplet<double>`, solves it directly with `Eigen::SparseLU` (verifying `solver.info() == Eigen::Success` after factorization and solve, plus `allFinite()`), and returns `EigenResult` with `unknowns`, `nonZeros`, and the relative residual:

$$
{\lVert b - A t \rVert}_2 / {\lVert b \rVert}_2
$$.

### Python Bindings (`solar_panel_py`)

`src/python_bindings.cpp` exposes `ThermalProblem`, `HeatSource` (`UniformSource`, `HotSpotSource`, `ManufacturedSource`), and `solve(source, nx, ny, tolerance, max_iterations, solver)` to Python. Temperatures are returned as a 2D `numpy.ndarray` of shape `(ny, nx)` where entry `[j, i]` corresponds to $T_{i,j}$, together with the relative residual and a configuration dictionary.

---

## Dependencies

Ensure the following tools and libraries are available on your system before building:

| Dependency | Tested Version | License | Purpose |
| :--- | :--- | :--- | :--- |
| CMake | $\ge 3.15$ | BSD-3-Clause | Build & CTest orchestration |
| C++17 compiler | AppleClang / GCC / Clang | — | Core C++ compilation |
| Eigen3 | `5.0.1` | MPL-2.0 (with Apache-2.0, BSD-3-Clause, Minpack components) | Sparse matrix assembly & `SparseLU` |
| pybind11 | `3.1.0` | BSD-3-Clause | C++/Python bindings (`solar_panel_py`) |
| NumPy | `2.4.3` | BSD-3-Clause | 2D temperature arrays in Python |
| SciPy | `1.18.1` | BSD-3-Clause | Reference `spsolve` comparison |
| Matplotlib | `3.11.2` | PSF-based (Matplotlib license) | 2D thermal plotting |

On macOS (Homebrew) and Python (`pip3`), dependencies can be installed externally via:

```bash
brew install cmake eigen
pip3 install pybind11 numpy scipy matplotlib
```

---

## Build & Run

### Build

Configure and build all targets (`solar_panel_lib`, `solar_panel`, `solar_panel_py`, `tests`) with:

```bash
./scripts/build.sh
```

Or manually:

```bash
mkdir -p build
cmake -S . -B build
cmake --build build
```

### C++ CLI Execution

Run with default parameters (`--nx 65 --ny 41 --source uniform --tolerance 1e-10 --max-iterations 100000 --output temperature.csv`):

```bash
./build/solar_panel
```

Or by specifing one or more parameters as following:

```bash
./build/solar_panel --nx 33 --ny 21 --source hotspot \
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

When converged, the executable reports grid size, interior unknowns, matrix nonzeros, relative residual, maximum temperature and its coordinates, mean temperature (plus $E_2$ and $E_\infty$ for `manufactured`), and writes `output/<filename>` with header `x,y,temperature` at `std::numeric_limits<double>::max_digits10` precision.

### Python Verification & Visualization

Run the $33 \times 21$ manufactured-solution comparison against SciPy (`spsolve`) using `EigenSolver` (or `jacobi`):

```bash
python3 python/solar_panel.py --nx 33 --ny 21 --source manufactured --solver eigen --compare
```

Add `--plot` to also display and save the temperature heatmap to `output/temperature_distribution.png` and add `--benchmark` to display solvers time performances.

---

## Results & Analysis ($33 \times 21$ Grid)

### C++ (`EigenSolver`) vs. SciPy (`spsolve`) — Manufactured Case

On the $33 \times 21$ grid ($589$ interior unknowns, $2845$ matrix nonzeros) with `ManufacturedSource`:

| Metric | Value |
| :--- | :--- |
| Relative difference | \(d_{\mathrm{rel}} = \frac{{\lVert t_{\mathrm{C++}} - t_{\mathrm{SciPy}}\rVert}_2}{{\lVert t_{\mathrm{SciPy}}\rVert}_2}\) | `6.9214794362e-16` |
| Maximum absolute difference | `5.6843418861e-13 K` |
| C++ relative residual | `1.3714818082e-15` |
| SciPy relative residual | `1.2977716608e-15` |

Since $d_{\text{rel}} \approx 6.92 \times 10^{-16} \ll 10^{-8}$, the C++ Eigen sparse assembly/solve matches the SciPy reference down to machine precision.

### Hot-Spot Case ($33 \times 21$)

Running the hot-spot source on the $33 \times 21$ grid yields:
- **Interior unknowns:** `589`, **Matrix nonzeros:** `2845`
- **Maximum temperature:** `370.3149634 K` at **`(0.8, 0.5) m`**
- **Mean temperature:** `327.4508795 K`

The maximum temperature occurs at `(0.8, 0.5) m` because this point is both the **geometric center of the panel** ($[0, 1.6] \times [0, 1.0]\text{ m}$, maximally distant from all four isothermal edges fixed at $T_{\text{amb}} = 298.15\text{ K}$) and the **center of the hot-spot region** ($[0.60, 1.00] \times [0.35, 0.65]\text{ m}$, where heat generation doubles from $600$ to $1200\text{ W/m}^2$).

---

## Tests

All tests are registered with CTest (`gridTests`, `sourcesTests`, `jacobiTests`, `eigenTests`, `validationTests`). Run the full suite with:

```bash
./scripts/test.sh
```

Or directly via:

```bash
ctest --test-dir build --output-on-failure
```

---

## Credits

- **Mattia Siega (mattiasie.scuola@gmail.com):** General structure the project, `Grid2D` class, CLI and argument parsing (`CLI_manager`), `pybind11` Python bindings (`python_bindings.cpp`), unit tests and CTest integration, and Git merge review/conflict resolution.
- **Alessio Scatigna (alessioscatigna12@hotmail.com):** `HeatSource` class hierarchy, `JacobiSolver`, `EigenSolver`, and general `CMakeLists.txt` build structure.

For more informations see https://github.com/coloneldmortimer/AdvancedProgramming.
