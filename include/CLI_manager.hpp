#include <iostream>    

struct ProgramOptions {
    std::size_t nx;
	std::size_t ny;
	std::string sourceType;
	double tolerance;
	std::size_t maxIterations;
	std::string outputFile;
};

// Manage the parsing of arguments
ProgramOptions parseArguments(int argc, char* argv[]);

// Print help informations
void printHelp();