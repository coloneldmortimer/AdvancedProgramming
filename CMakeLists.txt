cmake_minimum_required(VERSION 3.15)

project(SolarPanel LANGUAGES CXX)

include(CTest)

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
)

target_include_directories(solar_panel_lib PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_features(solar_panel_lib PUBLIC cxx_std_17)
target_compile_options(solar_panel_lib PRIVATE -Wall -Wextra -Wpedantic)
set_target_properties(solar_panel_lib PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/libraries"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/libraries"
)


# Application
add_executable(solar_panel src/main.cpp)
target_link_libraries(solar_panel PRIVATE solar_panel_lib)
target_compile_options(solar_panel PRIVATE -Wall -Wextra -Wpedantic)

# Tests
if(BUILD_TESTING)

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
endif()