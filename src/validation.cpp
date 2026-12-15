#include <iostream>
#include <stdexcept>
#include <limits>

void validateOutputFile(const std::string& filename) {
    const std::string extension = ".csv";

    if (filename.size() < extension.size() ||
        filename.substr(filename.size() - extension.size()) != extension) {
        throw std::invalid_argument(
            "Output filename must have the .csv extension"
        );
    }
}