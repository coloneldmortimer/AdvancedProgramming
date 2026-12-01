# AI Usage — Checkpoint 1

This document declares the use of generative AI tools during **Checkpoint 1** of the Solar Panel project, in accordance with the course regulations.

## 1. AI Tools Used

- **Google Antigravity**
- **ChatGPT**

## 2. Tasks Assisted by AI

- **Unit test design:** Guidance on structuring the four Checkpoint 1 unit tests using `<cassert>` (`tests/CH1_tests.cpp`).
- **Code review & edge-case analysis:** Checking existing files in `include/` and `src/` against Checkpoint 1 requirements (input validation, `const`-correctness, standard-library headers, and Jacobi stopping/copy behavior).
- **Documentation drafting:** Drafting and organizing the English `README.md` and this `AI_USAGE.md` file.

## 3. Representative Examples of Generated Suggestions or Code

1. **Test structure and assertions (`tests/CH1_tests.cpp`):**
   AI suggested the structure for the `<cassert>` test functions (`test_indexing_and_boundaries`, `test_one_jacobi_update`, `test_convergence_and_invalid_input`, `test_3x3_hand_computed`) and a template helper `throws<ExType>(Fn&& fn)` to verify expected exceptions.
2. **Documentation (`README.md`):**
   AI generated a draft layout covering Repository Structure, Grid Representation & Coordinate Mapping and Jacobi Iterative Algorithm.

## 4. Verification, Corrections, and Rejections

- **Rejected suggestions:**
  - Rejected replacing `<cassert>` with a custom `CHECK(...)` macro, opting instead for standard `<cassert>` with `#undef NDEBUG`.
- **Modified / adapted suggestions:**
  - In `tests/CH1_tests.cpp`, adapted the suggested test functions and `throws<ExType>(const Fn&)`, completed the exception checks in `test_convergence_and_invalid_input` and `test_3x3_hand_computed`, and configured `test_one_jacobi_update` with `maxIterations = 2` (documenting why two iterations are needed to reach a zero residual starting from an interior value of `0`).
  - Fixed `src/jacobi.cpp` independently (`oldGrid = grid`, `k < maxIterations`, and incrementing `k` before the convergence check) so that iteration counts match the actual sweeps performed.
  - Edited `README.md` to match the group's exact build target (`build/solarPanel_v1`), `c++ -std=c++11` test build script (`scripts/test.sh`), and implementation details.
- **Verification:**
  - Compiled and tested the executable (`build/solarPanel_v1`) and unit tests (`tests/CH1_tests.cpp`) with `-O2 -Wall -Wextra -pedantic`, checking the $3 \times 3$ analytical value ($\approx 338.1333403\text{ K}$), $9 \times 7$ convergence, and `output/panelTemperature.csv`.

## 5. Components Completed Without AI Assistance

All core C++ design and implementation in `include/` and `src/`—including `physical_constrains.hpp`, `temperature_info.hpp`, `source.hpp`, `source.cpp`, `physical_grid.hpp`, `physical_grid.cpp`, `jacobi.hpp`, `jacobi.cpp`, `main.cpp`, `validation.cpp`, as well as `scripts/test.sh` and the initial test prototypes—were written by the group members without AI code generation.
