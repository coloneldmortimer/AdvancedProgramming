#include <iostream>
#include <string>

void test_grid_and_3x3_analytical();
void test_polymorphic_sources();
void test_jacobi_and_manufactured();
void test_eigen_3x3();
void test_eigen_sparse_matrix();
void test_validation_and_errors();

int main(int argc, char* argv[]) {

    if (argc != 2) {
        std::cerr << "Usage: tests <grid|sources|jacobi|eigen|validation>\n";
        return 1;
    }

    const std::string testName = argv[1];

    try {
        if (testName == "grid") {
            test_grid_and_3x3_analytical();
        }
        else if (testName == "sources") {
            test_polymorphic_sources();
        }
        else if (testName == "jacobi") {
            test_jacobi_and_manufactured();
        }
        else if (testName == "eigen") {
            test_eigen_3x3();
            test_eigen_sparse_matrix();
        }
        else if (testName == "validation") {
            test_validation_and_errors();
        }
        else {
            std::cerr << "Unknown test: " << testName << '\n';
            return 1;
        }

        std::cout << testName << " tests passed!\n";
        return 0;
    }
    catch (const std::exception& e) {
        std::cerr << "Test failed: " << e.what() << '\n';
        return 1;
    }
}
