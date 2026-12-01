#undef NDEBUG
#include <cassert>
#include <cmath>
#include <iostream>
// #include <limits>
#include <stdexcept>

#include "../include/jacobi.hpp"
#include "../include/physical_constrains.hpp"
#include "../include/physical_grid.hpp"
// #include "../include/source.hpp"

/*
template <typename ExType, typename Fn>
bool throws(Fn&& fn) {
    try {
        fn();
    } catch (const ExType&) {
        return true;
    }
    return false;
}
*/


// TEST 1 - Indexing and boundary values
void test_indexing_and_boundaries() {

    // Test flat matrix dimension
    const std::size_t nx = 4;
    const std::size_t ny = 3;
    Grid test_grid(nx, ny);

    assert(test_grid.getTotColumns() == nx);
    assert(test_grid.getTotRows() == ny);

    
    // Test if boundary values have been correctly set at T_AMB by the constructor
    for (std::size_t j = 0; j < ny; ++j) {
        for (std::size_t i = 0; i < nx; ++i) {
            assert(test_grid.getIndex(i, j) == j * nx + i);
            if (i == 0 || i == nx - 1 || j == 0 || j == ny - 1) {
                assert(test_grid.getValue(i, j) == T_AMB);
            }
        }
    }

    // Test if setValue works correctly
    test_grid.setValue(1, 1, 310.5);
    assert(test_grid.getValue(1, 1) == 310.5);
    assert(test_grid.getValue(2, 1) != 310.5);
    assert(test_grid.getValue(0, 1) == T_AMB);
}

// TEST 2 - One Jacobi update
void test_one_jacobi_update() {
    
    // Test jacobi solver one the 3x3 case
    Grid test_grid(3, 3);
    const double dx = L_X / 2.0; // 0.8
    const double dy = L_Y / 2.0; // 0.5
    const double expected =
        T_AMB + 600.0 / (2.0 * K * (1.0 / (dx * dx) + 1.0 / (dy * dy)) + H);

    getJacobiSolution(test_grid, 1e-10, 10);

    assert(std::abs(test_grid.getValue(1, 1) - expected) < 1e-12);
    assert(test_grid.getValue(0, 0) == T_AMB);
    assert(test_grid.getValue(2, 2) == T_AMB);
}


/* IMPLEMENTING ...
// TEST 3 - Convergence and invalid input
void test_convergence_and_invalid_input() {

    // Test jacobi solution for 9x7 matrix dimension case
    Grid test_grid(9, 7);
    getJacobiSolution(test_grid, 1e-10, 100000);

    // Test if elements of the matrix are defined,
    // if boundaries are set to T_AMB
    // and if non-boundary elements are more than T_AMB
    for (std::size_t j = 0; j < 7; ++j) {
        for (std::size_t i = 0; i < 9; ++i) {
            const double val = test_grid.getValue(i, j);
            assert(std::isfinite(val));
            if (i == 0 || i == 8 || j == 0 || j == 6) {
                assert(val == T_AMB);
            } else {
                assert(val > T_AMB);
            }
        }
    }

    // Test if the mean temperature is greater than the ambient temperature
    assert(test_grid.getMeanTemperature() > T_AMB);

    // SISTEMARE DA QUI IN POI <------------------------------------------------
    assert(throws<std::invalid_argument>([] { Grid bad(2, 3); }));
    assert(throws<std::invalid_argument>([] { Grid bad(3, 0); }));
    assert(throws<std::out_of_range>([&] { (void)test_grid.getValue(9, 0); }));
    assert(throws<std::invalid_argument>([&] {
        test_grid.setValue(1, 1, std::numeric_limits<double>::quiet_NaN());
    }));
    assert(throws<std::invalid_argument>([&] {
        test_grid.setValue(1, 1, std::numeric_limits<double>::infinity());
    }));

    // Input non validi su Jacobi
    assert(throws<std::invalid_argument>([&] { getJacobiSolution(g, 0.0, 100); }));
    assert(throws<std::invalid_argument>([&] { getJacobiSolution(g, -1e-5, 100); }));
    assert(throws<std::invalid_argument>([&] {
        getJacobiSolution(g, std::numeric_limits<double>::quiet_NaN(), 100);
    }));
    assert(throws<std::invalid_argument>([&] { getJacobiSolution(g, 1e-10, 0); }));
}

// TEST 4 - Hand-computed 3x3 case
void test_3x3_hand_computed() {
    Grid g(3, 3);
    g.computeSMTemperature(unif);

    assert(std::abs(g.getValue(1, 1) - 338.1333403) < 1e-7);

    for (std::size_t j = 0; j < 3; ++j) {
        for (std::size_t i = 0; i < 3; ++i) {
            if (i != 1 || j != 1) {
                assert(g.getValue(i, j) == T_AMB);
            }
        }
    }

    Grid g4(4, 4);
    assert(throws<std::runtime_error>([&] { g4.computeSMTemperature(unif); }));
}
*/
int main() {
    test_indexing_and_boundaries();
    test_one_jacobi_update();
    // test_convergence_and_invalid_input();
    // test_3x3_hand_computed();

    std::cout << "2 Checkpoint 1 tests passed.\n";
    return 0;
}
