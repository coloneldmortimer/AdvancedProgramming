#include <iostream>

#include "../include/CLI_manager.hpp"

void validateOutputFile(const std::string& filename) {
    const std::string extension = ".csv";

    if (filename.size() < extension.size() ||
        filename.substr(filename.size() - extension.size()) != extension) {
        throw std::invalid_argument(
            "Output filename must have the .csv extension"
        );
    }
}

// Manage the parsing of arguments
ProgramOptions parseArguments(int argc, char* argv[]) {

    ProgramOptions options;

    for (int i = 1; i < argc; ++i) {

        std::string arg = argv[i];

        if (arg == "--help") {
            printHelp();
            std::exit(0);
        }

        // Check that an option has a value
        if (i + 1 >= argc)
            throw std::invalid_argument("Missing value for " + arg);

        std::string value = argv[++i];

        if (arg == "--nx") {
            std::size_t pos;
            long long n = std::stoll(value, &pos);

            if (pos != value.size() || n <= 0)
                throw std::invalid_argument("Invalid value for --nx");

            options.nx = static_cast<std::size_t>(n);
        }

        else if (arg == "--ny") {
            std::size_t pos;
            long long n = std::stoll(value, &pos);

            if (pos != value.size() || n <= 0)
                throw std::invalid_argument("Invalid value for --ny");

            options.ny = static_cast<std::size_t>(n);
        }

        else if (arg == "--source") {
            if (value != "uniform" &&
                value != "hotspot" &&
                value != "manufactured")
                throw std::invalid_argument("Invalid source type");

            options.sourceType = value;
        }

        else if (arg == "--tolerance") {
            std::size_t pos;
            double tol = std::stod(value, &pos);

            if (pos != value.size() ||
                !std::isfinite(tol) || tol <= 0)
                throw std::invalid_argument("Invalid tolerance");

            options.tolerance = tol;
        }

        else if (arg == "--max-iterations") {
            std::size_t pos;
            long long n = std::stoll(value, &pos);

            if (pos != value.size() || n <= 0)
                throw std::invalid_argument("Invalid max iterations");

            options.maxIterations = static_cast<std::size_t>(n);
        }

        else if (arg == "--output") {
            if (value.empty())
                throw std::invalid_argument("Output filename cannot be empty");
            
            options.outputFile = value;
            validateOutputFile(options.outputFile);
        }

        else {
            throw std::invalid_argument("Unknown option: " 
                                        + arg 
                                        + "\nUse --help for usage information.\n");
        }
    }

    return options;
}


void printHelp() {
    std::cout << "Usage: solarPanel [OPTIONS]\n\n" 
    << "Options:\n"
    << "--nx N                 Horizontal grid points (default: 65)\n"
    << "--ny N                 Vertical grid points (default: 41)\n"
    << "--source TYPE          Heat source (default: uniform)\n"
    << "                       uniform | hotspot | manufactured\n"
    << "--tolerance VALUE      Convergence tolerance (default: 1e-10)\n"
    << "--max-iterations N     Maximum iterations (default: 100000)\n"
    << "--output FILE          Output CSV file (default: temperature.csv)\n"
    << "--help                 Show this help message\n"
    << std::endl;
}