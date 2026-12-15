# AI Usage

This document declares the use of generative AI tools, in accordance with the course regulations.

## 1. AI Tools Used

- **Google Antigravity**
- **ChatGPT**

## 2. Tasks Assisted by AI

- **Unit test design:** Guidance on structuring the four Checkpoint 1 unit tests using `<cassert>` (`tests/tests.cpp`).
- **Code review & edge-case analysis:** Checking existing files in `include/` and `src/` against Checkpoint 2 requirements (input validation, `const`-correctness, exception handling, std::make_unique usage, manufactured-solution error norms).
- **Documentation drafting:** Drafting and organizing the English `README.md` and this `AI_USAGE.md` file.

## 3. Representative Examples of Generated Suggestions or Code

1. **Test structure and assertions (`tests/tests.cpp`):**
   AI suggested the structure for the `<cassert>` test functions (`test_indexing_and_boundaries`, `test_one_jacobi_update`, `test_convergence_and_invalid_input`, `test_3x3_hand_computed`) and a template helper `throws<ExType>(Fn&& fn)` to verify expected exceptions.
2. **Design & bug-fix suggestions:**
   AI flagged missing `#ifndef` header guards (`CLI_manager.hpp`, `validation.hpp`, `manufactured_error_analysis.hpp`), uninitialized defaults in `ProgramOptions`, `finalUpdate < 0` vs `<= 0` in `SolverResult`, the manufactured exact temperature formula (`T_amb + 20 * sin(...) * sin(...)`), and using `std::make_unique` instead of raw `new` in `source_factory.cpp`.
3. **Documentation (`README.md` and `AI_USAGE.md`):**
   AI generated drafts describing the repository structure, class architecture, build/run commands, and test suites.

## 4. Verification, Corrections, and Rejections

- **Rejected suggestions:**
  - Rejected replacing `<cassert>` with a custom `CHECK(...)` macro, opting instead for standard `<cassert>` with `#undef NDEBUG`.
- **Modified / adapted suggestions:**
  - Separated manufactured error calculation into a dedicated module (`include/manufactured_error_analysis.hpp`, `src/manufactured_error_analysis.cpp`) computing $E_2$ over interior nodes, and split CLI/validation into `CLI_manager` and `validation`.
  - Converted `Grid2D` into a template (`Grid2D<T>`) with explicit instantiations in `src/physical_grid.cpp` instead of moving all method definitions into the header.
  - Adapted `README.md` and `tests/tests.cpp` to match the group's exact APIs, CMake setup, and scripts (`scripts/build.sh`, `scripts/test.sh`).
- **Verification:**
  - Built all CMake targets (`solar_panel_lib`, `solar_panel`, `tests`) with `-Wall -Wextra -Wpedantic` and C++17, verified that all 4 tests in `./build/tests` pass, and tested CLI runs for `uniform`, `hotspot`, and `manufactured` sources.

## 5. Components Completed Without AI Assistance

All core C++ design and implementation in `include/`, `src/`, `CMakeLists.txt`, and `scripts/`—including `ThermalProblem`, `Grid2D<T>`, `HeatSource` and its concrete subclasses, `source_factory`, `JacobiSolver`, `CLI_manager`, `validation`, `manufactured_error_analysis`, and `main.cpp`—were implemented by the group members.
