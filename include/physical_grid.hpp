#ifndef PHYSICAL_GRID_HPP
#define PHYSICAL_GRID_HPP

#include <iostream>
#include <iomanip>
#include <limits>
#include <vector>

#include "temperature_info.hpp"
#include "source.hpp"
#include "thermal_problem.hpp"


template <typename T>
class Grid2D {
private:
	std::size_t nx;
	std::size_t ny;
	std::vector<T> data;
	ThermalProblem thermalProblem;

	// Method that returns the index in the vector of the point (i,j) of the flat grid
	std::size_t flatToIndex(std::size_t i, std::size_t j) const;

	// Method that returns the approximated index in the vector of the point (x,y)
	std::size_t coordinatesToIndex(double x, double y) const;

	// Method that returns the coordinates (x,y) of in the panel of a given point of the flat matrix
	std::pair<double, double> flatToCoordinates(std::size_t i, std::size_t j) const;

	// Method that returns the point (i,j) of the flat grid given its index in the vector
	std::pair<std::size_t, std::size_t> indexToFlat(std::size_t index) const;

	// Method that returns the coordinates (x,y) of in the panel of a given index of the vector
	std::pair<double, double> indexToCoordinates(std::size_t index) const;

public:
	// Constructor
	// nx: number of columns of the grid (insert an integer value greater or equal to 3)
	// ny: number of rows of the grid (insert an integer value greater or equal to 3)
	Grid2D (std::size_t nx, std::size_t ny, const ThermalProblem& thermalProblem = ThermalProblem());
	Grid2D (std::size_t nx, std::size_t ny, T initialValue, const ThermalProblem& thermalProblem = ThermalProblem());

	// Method that returns the approximative index of the point (x,y)
	std::size_t getIndex (std::size_t x, std::size_t y) const;

	// Method that returns the value at the approximate point (x,y) of the matrix
	T getValue (std::size_t x, std::size_t y) const;
	
	// Method that sets the specified value of a temperature to approximatively point (x,y)
	void setValue(std::size_t x, std::size_t y, T value);

	// Method that returns the total number of columns of the flat matrix
	std::size_t getTotColumns() const;

	// Method that returns the total number of rows of the flat matrix
	std::size_t getTotRows() const;

	// Method for printing the vector in matrix form
	void printMatrix() const;

	// Method that generates a CSV file with matrix data and saves it with specified filename
	void generateCSV(const std::string filename) const;



	// Method that returns the minimum temperature (and its index) of the solar panel grid
	// getMinTemperature().value for minimum temperature
	// getMinTemperature().x for minimum temperature x coordinate
	// getMinTemperature().y for minimum temperature y coordinate
	TemperatureInfo getMinTemperature() const;

	// Method that returns the maximum temperature (and its index) of the solar panel grid
	// getMaxTemperature().value for maximum temperature
	// getMaxTemperature().x for maximum temperature x coordinate
	// getMaxTemperature().y for maximum temperature y coordinate
	TemperatureInfo getMaxTemperature() const;

	// Method that returns the mean temperature of the solar panel grid
	double getMeanTemperature() const;

	// Method that returns the difference between the maximum and the ambient temperature of the solar panel grid
	double getDeltaTemperature() const;

	// Print temperature informations
	void printTemperatureInfo() const;



	// Compute the temperature of the central point of a simple model (3x3 grid) for a specified source and thermalProblem
	// Avaiable for 3x3 models only
	void computeSMTemperature (const HeatSource& source, const ThermalProblem& thermalProblem);	
};

// Vector mapping interior nodes (i, j) to 0..(nx-2)*(ny-2)-1
Grid2D<std::size_t> buildInteriorIndexMap(std::size_t nx, std::size_t ny, const ThermalProblem& thermalProblem = ThermalProblem());

#endif
