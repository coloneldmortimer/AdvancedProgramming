# Project for the 'Advanced Programming for Computational Sciences' course offered in SISSA
## Group members: Mattia Siega, Alessio Scatigna
### Project track: [1 - Solar panel](https://github.com/pcafrica/apcs_2026-2027/blob/main/projects/project_1_solar_panel.md)

Develop a C++ program for computing the steady-state temperature of a simplified photovoltaic panel. The work starts from a transparent standard-library implementation and grows into a reusable library with sparse solvers, tests, CMake, Python bindings, and comparison with SciPy.

---

## Repository Structure

- `include/`
  - `thermal_problem.hpp`: Physical constants (`L_X`, `L_Y`, `K`, `H`, `T_AMB`).
  - `temperature_info.hpp`: `TemperatureInfo` struct storing a temperature value and its flat index.
  - `source.hpp`: `Source` class representing the heat source (`unif` for the uniform $600\text{ W/m}^2$ source, `hot` for the hotspot source).
  - `physical_grid.hpp`: `Grid2D` class managing the 2D grid, coordinate conversions, diagnostics, and CSV output.
  - `jacobi.hpp`: Declaration of the Jacobi iterative solver (`getJacobiSolution`) and summary printer (`printJacobiInfo`).
- `src/`
  - `physical_grid.cpp`: Implementation of `Grid2D` methods and the $3 \times 3$ closed-form check.
  - `jacobi.cpp`: Implementation of the Jacobi solver and convergence diagnostics.
  - `source.cpp`: Implementation of `Source` and global `unif` / `hot` objects.
  - `main.cpp`: Main file running the $3 \times 3$ validation, the $9 \times 7$ Jacobi simulation, and CSV export.
- `tests/CH1_tests.cpp`: Unit tests using `<cassert>`.
- `scripts/test.sh`: Helper script to build and run tests.
- `output/panelTemperature.csv`: Generated temperature field on the $9 \times 7$ grid.

---

## Grid Representation & Coordinate conversions

The `Grid2D` class stores the $N_x \times N_y$ grid (with $N_x \ge 3$, $N_y \ge 3$) in a single flat `std::vector<double>`:

- **Conversion from flat indices to vector index (`flatToIndex`):**  
  $$\text{index}(i, j) = j \cdot N_x + i, \quad i \in [0, N_x - 1],\; j \in [0, N_y - 1]$$
- **Conversion from vector index to flat indices (`indexToFlat`):**  
  $$i = \text{index} \bmod N_x, \quad j = \lfloor \text{index} / N_x \rfloor$$
- **Convertion to physical coordinates (`flatToCoordinates` / `indexToCoordinates`):**  
  $$x_i = L_x \frac{i}{N_x - 1}, \quad y_j = L_y \frac{j}{N_y - 1}$$
  with $\Delta x = L_x / (N_x - 1)$ and $\Delta y = L_y / (N_y - 1)$.
- **Boundary initialization:** Upon construction, all perimeter nodes ($i = 0$, $i = N_x - 1$, $j = 0$, $j = N_y - 1$) are initialized to `T_AMB` ($298.15\text{ K}$), while interior nodes start at `0.0`.

### $3 \times 3$ Analytical Verification

For a $3 \times 3$ grid, $\Delta x = 0.8\text{ m}$ and $\Delta y = 0.5\text{ m}$, leaving a single interior unknown at $(x_1, y_1) = (0.8, 0.5)$.
`Grid2D::computeSMTemperature` computes its exact discrete value:  
$$T_{1,1} = T_{\text{amb}} + \frac{600}{2K\left(\frac{1}{\Delta x^2} + \frac{1}{\Delta y^2}\right) + H} \approx 338.1333403\text{ K}$$

---

## Jacobi Iterative Algorithm

`getJacobiSolution(Grid2D& grid, double tolerance, std::size_t maxIterations)` solves the system on the interior nodes $(i = 1, \dots, N_x - 2;\; j = 1, \dots, N_y - 2)$:

1. **Validation:** Checks that $N_x, N_y \ge 3$, `tolerance > 0` and finite, `maxIterations > 0`, and that physical parameters (`K`, `H`, `L_X`, `L_Y`, `T_AMB`) are valid and finite.
2. **Initialization:** Copies the input `grid` into `oldGrid` and allocates `newGrid` with the same dimensions.
3. **Jacobi sweep:** Defining $a_x = K / \Delta x^2$, $a_y = K / \Delta y^2$, and $D = 2(a_x + a_y) + H$, each interior node is updated using values from the previous sweep:  
   $$T_{i,j}^{(k+1)} = \frac{q(x_i, y_j) + H\,T_{\text{amb}} + a_x\left(T_{i-1,j}^{(k)} + T_{i+1,j}^{(k)}\right) + a_y\left(T_{i,j-1}^{(k)} + T_{i,j+1}^{(k)}\right)}{D}$$
4. **Stopping criterion:** Increments iteration count $k$, tracks $d = \max_{i,j} \left|T_{i,j}^{(k+1)} - T_{i,j}^{(k)}\right|$ during each sweep, stops when $d \le \text{tolerance}$ (updating `grid` from `oldGrid`) or when $k = \text{maxIterations}$, and swaps `oldGrid` and `newGrid`.
5. **Diagnostics:** Prints convergence status, iteration count, final $d$, and (on convergence) the temperature matrix, maximum temperature with its coordinates, and mean temperature.

---

## Build & Run
### Build
To build the main executable (and run it with default parameters) use:
```bash
./scripts/build.sh
```

Otherwise, it can be built manually using:

```bash
mkdir -p build
cmake -S . -B build                                                                 
cmake --build build
```

### Execution
The executable can be executed with default parameters with:
```bash
./build/solar_panel
```

Or by specifing one or more parameters, for example:
```bash
./build/solar_panel --nx 17 --ny 11 --source manufactured \                              
            --tolerance 1e-10 --max-iterations 100000 \
            --output temperature.csv
```

Accepted arguments are:
```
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

The program writes `output/panelTemperature.csv` with header `x,y,temperature` and a row foreach element of the matrix.

---

## Tests

Checkpoint 1 tests are located in `tests/CH1_tests.cpp` and use `<cassert>` (with `#undef NDEBUG` so checks remain active under `-O2`):

1. **Indexing and boundary values (`test_indexing_and_boundaries`):** Verifies grid dimensions, row-major indexing (`j * nx + i`), boundary initialization to `T_AMB`, and isolated reads/writes via `setValue` / `getValue`.
2. **One Jacobi update (`test_one_jacobi_update`):** Verifies the $3 \times 3$ Jacobi solution against the closed-form value while preserving `T_AMB` on boundaries (run with `maxIterations = 2` since the initial interior value is `0`, so the first sweep computes the exact value and the second sweep confirms a `0` residual update).
3. **Convergence and invalid input (`test_convergence_and_invalid_input`):** Verifies $9 \times 7$ Jacobi convergence (`tolerance = 1e-10`, `maxIterations = 100000`), finite interior temperatures above `T_AMB`, mean temperature above `T_AMB`, and exception handling for invalid grid dimensions, out-of-bounds access, non-finite values, and invalid Jacobi parameters.
4. **Hand-computed $3 \times 3$ case (`test_3x3_hand_computed`):** Verifies `computeSMTemperature(unif)` against $338.1333403\text{ K}$, unchanged boundary values, and `std::runtime_error` on non-$3 \times 3$ grids.

After the building process tests can be ran using from:
```bash
./scripts/test.sh
```

Or manually using:

```bash
./build/tests
```
