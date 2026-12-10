#ifndef CLI_MANAGER_HPP
#define CLI_MANAGER_HPP

#include <string>

struct ProgramOptions {
    std::size_t nx = 65;
	std::size_t ny = 41;
	std::string sourceType = "uniform";
	double tolerance = 1e-10;
	std::size_t maxIterations = 100000;
	std::string outputFile = "temperature.csv";
};

// Manage the parsing of arguments
ProgramOptions parseArguments(int argc, char* argv[]);

// Print help informations
void printHelp();

#endif
