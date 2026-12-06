cmake_minimum_required(VERSION 3.15)

project(SolarPanel LANGUAGES CXX)

# Library
add_library(solar_panel_lib STATIC
    src/CLI_manager.cpp
    src/jacobi.cpp
    src/physical_grid.cpp
    src/source.cpp
    src/source_factory.cpp
    src/thermal_problem.cpp
    src/validation.cpp
)

target_include_directories(solar_panel_lib PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_features(solar_panel_lib PUBLIC cxx_std_17)
target_compile_options(solar_panel_lib PRIVATE -Wall -Wextra -Wpedantic)

# Application
add_executable(solar_panel src/main.cpp)
target_link_libraries(solar_panel PRIVATE solar_panel_lib)
target_compile_options(solar_panel PRIVATE -Wall -Wextra -Wpedantic)

# Tests
add_executable(ch1_tests tests/CH1_tests.cpp)
target_link_libraries(ch1_tests PRIVATE solar_panel_lib)
target_compile_options(ch1_tests PRIVATE -Wall -Wextra -Wpedantic)
