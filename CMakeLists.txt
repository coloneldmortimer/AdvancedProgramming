
cmake_minimum_required(VERSION 3.15)

project(SolarPanel LANGUAGES CXX)

include(CTest)

find_package(Eigen3 REQUIRED NO_MODULE)

# Library
add_library(solar_panel_lib STATIC
    src/CLI_manager.cpp
    src/jacobi.cpp
    src/manufactured_error_analysis.cpp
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

set_target_properties(solar_panel_lib PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/libraries"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/libraries"
    POSITION_INDEPENDENT_CODE ON
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN ON
)

# Application
add_executable(solar_panel src/main.cpp)
target_link_libraries(solar_panel PRIVATE solar_panel_lib)
target_compile_options(solar_panel PRIVATE -Wall -Wextra -Wpedantic)

# Python bindings
find_package(Python COMPONENTS Interpreter Development.Module REQUIRED)

if(NOT pybind11_DIR)
    execute_process(
        COMMAND "${Python_EXECUTABLE}" -m pybind11 --cmakedir
        OUTPUT_VARIABLE _pybind11_cmakedir
        OUTPUT_STRIP_TRAILING_WHITESPACE
        RESULT_VARIABLE _pybind11_status
    )

    if(_pybind11_status EQUAL 0 AND EXISTS "${_pybind11_cmakedir}")
        set(pybind11_DIR "${_pybind11_cmakedir}")
    endif()
endif()

find_package(pybind11 CONFIG REQUIRED)

pybind11_add_module(solar_panel_py
    src/python_bindings.cpp
)

target_link_libraries(solar_panel_py
    PRIVATE solar_panel_lib
)

set_target_properties(solar_panel_py PROPERTIES
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN ON
)

# Tests
if(BUILD_TESTING)

    # Existing tests
    add_executable(tests
        tests/main_tests.cpp
        tests/test_grid.cpp
        tests/test_sources.cpp
        tests/test_jacobi.cpp
        tests/test_validation.cpp
    )

    target_link_libraries(tests PRIVATE solar_panel_lib)
    target_compile_options(tests PRIVATE -Wall -Wextra -Wpedantic)

    add_test(NAME gridTests COMMAND tests grid)
    add_test(NAME sourcesTests COMMAND tests sources)
    add_test(NAME jacobiTests COMMAND tests jacobi)
    add_test(NAME validationTests COMMAND tests validation)

    # Eigen tests
    add_executable(ch3_tests tests/CH3_tests.cpp)
    target_link_libraries(ch3_tests PRIVATE solar_panel_lib)
    target_compile_options(ch3_tests PRIVATE -Wall -Wextra -Wpedantic)

    add_test(NAME eigenTests COMMAND ch3_tests)

endif()
