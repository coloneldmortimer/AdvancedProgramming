
cmake_minimum_required(VERSION 3.15)

project(SolarPanel LANGUAGES CXX)

find_package(Eigen3 REQUIRED NO_MODULE)

# Library
add_library(solar_panel_lib STATIC
    src/CLI_manager.cpp
    src/jacobi.cpp
    src/physical_grid.cpp
    src/source.cpp
    src/source_factory.cpp
    src/thermal_problem.cpp
    src/validation.cpp
    src/eigen_solver.cpp
)

target_include_directories(solar_panel_lib PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_features(solar_panel_lib PUBLIC cxx_std_17)
target_compile_options(solar_panel_lib PRIVATE -Wall -Wextra -Wpedantic)
target_link_libraries(solar_panel_lib PRIVATE Eigen3::Eigen)

# Application
add_executable(solar_panel src/main.cpp)
target_link_libraries(solar_panel PRIVATE solar_panel_lib)
target_compile_options(solar_panel PRIVATE -Wall -Wextra -Wpedantic)

# Tests
enable_testing()

# Checkpoint 1 tests
add_executable(ch1_tests tests/CH1_tests.cpp)
target_link_libraries(ch1_tests PRIVATE solar_panel_lib)
target_compile_options(ch1_tests PRIVATE -Wall -Wextra -Wpedantic)

# Checkpoint 3 tests
add_executable(ch3_tests tests/CH3_tests.cpp)
target_link_libraries(ch3_tests PRIVATE solar_panel_lib)
target_compile_options(ch3_tests PRIVATE -Wall -Wextra -Wpedantic)

# Register tests with CTest
add_test(NAME ch1_tests COMMAND ch1_tests)
add_test(NAME ch3_tests COMMAND ch3_tests)
