# AI Usage

This document declares the use of generative AI tools across **Checkpoints 1, 2, and 3** of the Solar Panel project, in accordance with the course regulations.

## 1. AI Tools Used

- **Google Antigravity**
- **ChatGPT**

## 2. Tasks Assisted by AI

- **Unit test design & code review:** Guidance on structuring `<cassert>` unit tests and reviewing `include/` and `src/` for input validation, `const`-correctness, exception handling, `std::make_unique` usage, manufactured-solution error norms, and `pybind11` CMake discovery.
- **`Grid2D<T>` template adaptation:** ChatGPT was used to clarify how to adapt `Grid2D<T>` for `std::size_t` and to identify all existing call sites across the codebase requiring template updates.
- **Eigen sparse solver:** ChatGPT was used to understand how to construct and use `Eigen::Triplet<double>` and `Eigen::SparseLU`.
- **Python scripts (`python/`):** The overall structure was written manually; ChatGPT was used to verify behavior, format and lay out the terminal output, and improve code clarity.
- **Debugging & documentation:** Occasional debugging assistance in the areas above, and drafting/updating `README.md` and `AI_USAGE.md`.

## 3. Representative Examples of Generated Suggestions or Code

1. **Test structure and assertions (`tests/`):**
   Proposed the four-topic `<cassert>` test layout, the `throws<ExType>` helper, non-convergence checks (`SolverResult::converged == false`), and manufactured-solution threshold assertions (`e2 < 0.04`, `eInf < 0.06`).
2. **Design, CMake, and bug-fix suggestions:**
   Flagged missing `#ifndef` header guards (`CLI_manager.hpp`, `validation.hpp`, `manufactured_error_analysis.hpp`), uninitialized defaults in `ProgramOptions`, `finalUpdate < 0` vs. `<= 0` in `SolverResult`, the manufactured exact temperature formula (`T_amb + 20 * sin(...) * sin(...)`), `std::make_unique` in `source_factory.cpp`, and automatic `pybind11 --cmakedir` discovery in `CMakeLists.txt`.
3. **Templates, Eigen, and Python formatting:**
   Provided guidance on `Grid2D<T>` instantiation with `double` and `std::size_t`, triplet-based assembly with `Eigen::SparseLU`, and formatting the comparison table in `python/compare_solutions.py`.
4. **Documentation (`README.md` and `AI_USAGE.md`):**
   Drafted updated project descriptions, dependency tables, build/run instructions, and AI-usage records.

## 4. Verification, Corrections, and Rejections

- **Rejected suggestions:**
  - Rejected replacing `<cassert>` with a custom `CHECK(...)` macro, preferring standard `<cassert>` with `#undef NDEBUG`.
- **Modified / adapted suggestions:**
  - Organized tests into separate topic files (`main_tests.cpp`, `test_grid.cpp`, `test_sources.cpp`, `test_jacobi.cpp`, `test_eigen.cpp`, `test_validation.cpp`) registered as five CTest targets.
  - Kept explicit instantiations `Grid2D<double>` and `Grid2D<std::size_t>` in `src/physical_grid.cpp` rather than moving all template definitions into the header.
  - Adapted the Python visualization/comparison output and CLI options (`--solver`, `--compare`, `--plot`) to match the team's workflow.
- **Verification:**
  - Built all targets (`solar_panel_lib`, `solar_panel`, `solar_panel_py`, `tests`) via `./scripts/build.sh` with `-Wall -Wextra -Wpedantic` and C++17.
  - Ran `./scripts/test.sh` (`ctest`: 5/5 tests passed: `gridTests`, `sourcesTests`, `jacobiTests`, `eigenTests`, `validationTests`).
  - Verified C++ CLI runs (`uniform`, `hotspot`, `manufactured` on $33 \times 21$, plus invalid-argument nonzero exit) and the Python/SciPy comparison (`python3 python/solar_panel.py --compare`, confirming $d_{\text{rel}} \approx 6.92 \times 10^{-16} \le 10^{-8}$).

## 5. Components Completed Without AI Assistance

The overall project architecture and core implementations—including the `Grid2D` design and Checkpoint 1 baseline methods, `ThermalProblem`, the `HeatSource` hierarchy, `JacobiSolver`, `EigenSolver`, `CLI_manager`, `validation`, `manufactured_error_analysis`, `main.cpp`, `python_bindings.cpp`, the core structure of the Python modules (`solar_panel.py`, `compare_solutions.py`, `panel_visualizer.py`), `CMakeLists.txt`, and shell scripts—were designed, authored, and integrated by the group members (Mattia Siega and Alessio Scatigna).
