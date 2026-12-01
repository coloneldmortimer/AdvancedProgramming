# Project for the 'Advanced Programming for Computational Sciences' course offered in SISSA
## Group members: Mattia Siega, Alessio Scatigna
### Project track: [1 - Solar panel](https://github.com/pcafrica/apcs_2026-2027/blob/main/projects/project_1_solar_panel.md)

Develop a C++ program for computing the steady-state temperature of a simplified photovoltaic panel. The work starts from a transparent standard-library implementation and grows into a reusable library with sparse solvers, tests, CMake, Python bindings, and comparison with SciPy.

No previous knowledge of partial differential equations, numerical grids, sparse matrices, third-party C++ libraries, or Python bindings is assumed. The model and the numerical formulas needed for the project are specified below.

---

## Repository Structure

- `include/`
  - `physical_constrains.hpp`: Physical constants (`L_X`, `L_Y`, `K`, `H`, `T_AMB`).
  - `temperature_info.hpp`: `TemperatureInfo` struct storing a temperature value and its flat index.
  - `source.hpp`: `Source` class representing the heat source (`unif` for the uniform $600 W/m^2$ source, `hotspot` for the hotspot one provided).
  - `physical_grid.hpp`: `Grid` class managing the 2D grid, coordinate convertions, diagnostics, and CSV output.
  - `jacobi.hpp`: Declaration of the Jacobi iterative solver (`getJacobiSolution`) and summary printer (`printJacobiInfo`).
- `src/`
  - `physical_grid.cpp`: Implementation of `Grid` methods.
  - `jacobi.cpp`: Implementation of the Jacobi solver and convergence informations.
  - `source.cpp`: Implementation of `Source` and global `unif` / `hot` objects.
  - `main.cpp`: Main file running the $3 \times 3$ validation, the $9 \times 7$ Jacobi simulation, and CSV export.
- `tests/CH1_tests.cpp`: Unit tests using `<cassert>`.
- `scripts/test.sh`: Helper script to build and run tests.
- `output/panelTemperature.csv`: Generated temperature field on the $9 \times 7$ grid.

---

## Grid Representation & Coordinate conversions

The `Grid` class stores the $N_x \times N_y$ grid (with $N_x \ge 3$, $N_y \ge 3$) in a single flat `std::vector<double>`:

- **Convertion from flat coordinates to index (`flatToIndex`):**  
  $$\text{index}(i, j) = j \cdot N_x + i, \quad i \in [0, N_x - 1],\; j \in [0, N_y - 1]$$
- **Convertion to flat coordinates (`indexToFlat`):**  
  $$i = \text{index} \bmod N_x, \quad j = \lfloor \text{index} / N_x \rfloor$$
- **Convertion to physical coordinates (`flatToCoordinates` / `indexToCoordinates`):**  
  $$x_i = L_x \frac{i}{N_x - 1}, \quad y_j = L_y \frac{j}{N_y - 1}$$
  with $\Delta x = L_x / (N_x - 1)$ and $\Delta y = L_y / (N_y - 1)$.
- **Boundary initialization:** Upon construction, all perimeter nodes ($i = 0$, $i = N_x - 1$, $j = 0$, $j = N_y - 1$) are initialized to `T_AMB` ($298.15\text{ K}$).

### $3 \times 3$ Analytical Verification

For a $3 \times 3$ grid, $\Delta x = 0.8\text{ m}$ and $\Delta y = 0.5\text{ m}$, leaving a single interior unknown point at $(x_1, y_1) = (0.8, 0.5)$.
`Grid::computeSMTemperature` computes its analytical solution:
$$T_{1,1} = T_{\text{amb}} + \frac{600}{2K\left(\frac{1}{\Delta x^2} + \frac{1}{\Delta y^2}\right) + H} \approx 338.1333403\text{ K}$$

---

## Jacobi Iterative Algorithm

`getJacobiSolution(Grid& grid, double tolerance, std::size_t maxIterations)` solves the system on the interior nodes $(i = 1, \dots, N_x - 2;\; j = 1, \dots, N_y - 2)$:

1. **Validation:** Checks that $N_x, N_y \ge 3$, `tolerance > 0` and finite, `maxIterations > 0`, and that physical parameters are positive and finite.
2. **Initialization:** Allocates two grids (`oldGrid` and `newGrid`) initialized to `T_AMB`.
3. **Jacobi sweep:** Defining $a_x = K / \Delta x^2$, $a_y = K / \Delta y^2$, and $D = 2(a_x + a_y) + H$, each interior node is updated using values from the previous sweep:
   $$T_{i,j}^{(k+1)} = \frac{q(x_i, y_j) + H\,T_{\text{amb}} + a_x\left(T_{i-1,j}^{(k)} + T_{i+1,j}^{(k)}\right) + a_y\left(T_{i,j-1}^{(k)} + T_{i,j+1}^{(k)}\right)}{D}$$
4. **Stopping criterion:** Checks $d = \max_{i,j} \left|T_{i,j}^{(k+1)} - T_{i,j}^{(k)}\right|$ during each sweep, swaps `oldGrid` and `newGrid`, and stops when $d \le \text{tolerance}$ or $k = \text{maxIterations}$.
5. **Diagnostics:** Prints convergence status, iteration count, final $d$, and (on convergence) informations on the temperature of the matrix.

---

## Build & Run

Compile the main executable using:

```bash
mkdir -p build
c++ -O2 -Wall -Wextra -pedantic src/*.cpp -Iinclude -o build/solarPanel_v1
```

Run on the $9 \times 7$ grid passing `<tolerance>` and `<sweeps>` as command-line arguments:

```bash
./build/solarPanel_v1 1e-10 100000
```

### CSV Output

The program writes `output/panelTemperature.csv` with header `x,y,temperature`
and all the matrix datas in the following rows.

---

## Tests

Checkpoint 1 tests are located in `tests/CH1_tests.cpp` (they are built using
the `<cassert>` standard library as asked for Checkpoint 1):

1. **Indexing and boundary values** (`test_indexing_and_boundaries`)
2. **Single Jacobi update** (`test_one_jacobi_update`)
3. **Convergence and invalid input** (`test_convergence_and_invalid_input`)
4. **Hand-computed $3 \times 3$ case** (`test_3x3_hand_computed`)

Compile and run the test executable as following:

```bash
mkdir -p build/tests
c++ -O2 -Wall -Wextra -pedantic -Iinclude \
    tests/CH1_tests.cpp src/physical_grid.cpp src/jacobi.cpp src/source.cpp \
    -o build/tests/CH1_tests
./build/tests/CH1_tests
```