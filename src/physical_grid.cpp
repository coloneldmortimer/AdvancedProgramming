#include <iostream>
#include <iomanip>
#include <vector>
#include <numeric>
#include <stdexcept>
#include <cmath>
#include <fstream>

#include "thermal_problem.hpp"
#include "physical_grid.hpp"
#include "validation.hpp"


// Constructor with default initial value
template <typename T>
Grid2D<T>::Grid2D(std::size_t nx, std::size_t ny, const ThermalProblem& thermalProblem):
	Grid2D(nx, ny, static_cast<T>(thermalProblem.getTAmb()), thermalProblem) {}

template <typename T>
Grid2D<T>::Grid2D(std::size_t nx, std::size_t ny, T initialValue, const ThermalProblem& thermalProblem):
	nx(nx), ny(ny), thermalProblem(thermalProblem) {

    if (nx < 3 || ny < 3) {
        throw std::invalid_argument("Grid dimensions must be at least 3x3");
    }

    if (nx > std::numeric_limits<std::size_t>::max() / ny) {
        throw std::overflow_error("Grid dimensions are too large");
    }

    if (!std::isfinite(static_cast<double>(initialValue))) {
        throw std::invalid_argument("Initial value must be finite");
    }

    data = std::vector<T>(nx * ny, initialValue);
}


////////////////////////////////////////////////////////////////////////////////

// COORDINATE CONVERSIONS

// Flat matrix to index
template <typename T>
std::size_t Grid2D<T>::flatToIndex(std::size_t i, std::size_t j) const {
    if (i >= nx || j >= ny) {
        throw std::out_of_range("Flat coordinates out of range");
    }
    return j * nx + i;
}

// Coordinates of point (x,y) to index
template <typename T>
std::size_t Grid2D<T>::coordinatesToIndex(double x, double y) const {
    const double L_X = thermalProblem.getLx();
    const double L_Y = thermalProblem.getLy();

	if (x < 0 || x > L_X || y < 0 || y > L_Y) {
        throw std::out_of_range("Coordinates out of range");
    }
	if (!(std::isfinite(x)) || !(std::isfinite(y))) {
    	throw std::invalid_argument("Coordinates must be finite");
	}

    std::size_t i = std::round(x * (nx - 1) / L_X);
    std::size_t j = std::round(y * (ny - 1) / L_Y);

    return flatToIndex(i, j);
}

// Flat matrix to coordinates (x,y)
template <typename T>
std::pair<double, double> Grid2D<T>::flatToCoordinates(std::size_t i, std::size_t j) const {
    const double L_X = thermalProblem.getLx();
    const double L_Y = thermalProblem.getLy();

	if (i >= nx || j >= ny) {
        throw std::out_of_range("Flat coordinates out of range");
    }
	double x = L_X * ((double) i / (nx-1));
	double y = L_Y * ((double) j / (ny-1));

	return std::make_pair(x, y);
}

// Index to flat matrix
template <typename T>
std::pair<std::size_t, std::size_t> Grid2D<T>::indexToFlat(std::size_t index) const {
    if (index >= data.size()) {
        throw std::out_of_range("Index out of range");
    }

    std::size_t i = index % nx;
    std::size_t j = index / nx;

    return std::make_pair(i, j);
}

// Index to coordinates (x,y)
template <typename T>
std::pair<double, double> Grid2D<T>::indexToCoordinates(std::size_t index) const {
	std::pair<std::size_t, std::size_t> flat_coordinates = this->indexToFlat(index);
	std::pair<double, double> coordinates = flatToCoordinates(flat_coordinates.first, flat_coordinates.second);

	return std::make_pair(coordinates.first, coordinates.second);
}


////////////////////////////////////////////////////////////////////////////////

// GENERAL METHODS

// Get the approximative index of a specified point (x,y)
template <typename T>
std::size_t Grid2D<T>::getIndex (std::size_t x, std::size_t y) const {
	if (x >= nx || y >= ny) {
		throw std::out_of_range("Coordinates out of range");
	}

	return flatToIndex(x,y);
}

// Get the value of temperature of the approximative specified point (x,y)
template <typename T>
T Grid2D<T>::getValue(std::size_t x, std::size_t y) const {
    if (x >= nx || y >= ny) {
        throw std::out_of_range("Coordinates out of range");
    }

    return data[flatToIndex(x, y)];
}

// Set the value of temperature at approximative specified point (x,y)
template <typename T>
void Grid2D<T>::setValue(std::size_t x, std::size_t y, T value) {
    if (x >= nx || y >= ny) {
        throw std::out_of_range("Coordinates out of range");
    }

    if (!std::isfinite(static_cast<double>(value))) {
        throw std::invalid_argument("Grid value must be finite");
    }

    data[flatToIndex(x, y)] = value;
}

// Get the total number of columns of the flat matrix
template <typename T>
std::size_t Grid2D<T>::getTotColumns() const {
	return(nx);
}

// Get the total number of rows of the flat matrix
template <typename T>
std::size_t Grid2D<T>::getTotRows() const {
	return(ny);
}

// Print the matrix
template <typename T>
void Grid2D<T>::printMatrix() const {
	std::cout << "Grid matrix:\n";
	for(std::size_t j = 0; j < ny; ++j){
		for(std::size_t i = 0; i < nx; ++i){
			std::cout << std::setw(8) << data[flatToIndex(i,j)];
		}
		std::cout << std::endl;
	}
}

// Generate the CSV file
template <typename T>
void Grid2D<T>::generateCSV(const std::string filename) const {

	validateOutputFile(filename);

    std::ofstream csvFile("output/" + filename);
	if (!csvFile) {
        throw std::runtime_error("Unable to create/open CSV file");
	}

	csvFile << 	std::setprecision(std::numeric_limits<double>::max_digits10);

    csvFile << "x,y,temperature\n";

    for (std::size_t j = 0; j < ny; ++j) {
        for (std::size_t i = 0; i < nx; ++i) {
			std::pair<double, double> coordinates = flatToCoordinates(i,j);
            csvFile << coordinates.first << "," << coordinates.second << "," << this->data[this->flatToIndex(i,j)] << '\n';
        }
    }

    if (!csvFile) {
        throw std::runtime_error("Error while writing CSV file");
    }
	std::cout << "\nCSV file generated with success." << std::endl;
}

////////////////////////////////////////////////////////////////////////////////

// TEMPERATURE INFORMATIONS

// Get the mean temperature of the grid
template <typename T>
double Grid2D<T>::getMeanTemperature() const{
	double sum = std::accumulate(data.begin(), data.end(), 0.0);
	return sum / data.size();
}

// Get the minimum temperature of the grid and its approximative coordinates
template <typename T>
TemperatureInfo Grid2D<T>::getMinTemperature() const{
	double min = data[0];
	std::size_t ind = 0;

	for (std::size_t i = 1; i < data.size(); ++i) {
		if (data[i] < min) {
			min = data[i];
			ind = i;
		}
	}

	std::pair<double, double> minCoordinates = indexToCoordinates(ind);

	TemperatureInfo t_min = {min, minCoordinates.first, minCoordinates.second};
	return t_min;
}

// Get the maximum temperature of the grid and its approximative coordinates
template <typename T>
TemperatureInfo Grid2D<T>::getMaxTemperature() const{
	double max = data[0];
	std::size_t ind = 0;

	for (std::size_t i = 1; i < data.size(); ++i) {
		if (data[i] > max) {
			max = data[i];
			ind = i;
		}
	}

	std::pair<double, double> maxCoordinates = indexToCoordinates(ind);

	TemperatureInfo t_max = {max, maxCoordinates.first, maxCoordinates.second};
	return t_max;
}

// Get the difference between the maximum temperature and ambient temperature
template <typename T>
double Grid2D<T>::getDeltaTemperature() const{
    const double T_AMB = thermalProblem.getTAmb();

	return this->getMaxTemperature().value - T_AMB;
}

// Print temperature informations
template <typename T>
void Grid2D<T>::printTemperatureInfo() const{
	std::cout << "\nTemperature informations:"
	<< "\nThe maximum temperature is " << this->getMaxTemperature().value
	<< " K at point (" << this->getMaxTemperature().x << ", " << this->getMaxTemperature().y << ")."
	<< "\nThe mean temperature is " << this->getMeanTemperature() << " K."
	<< std::endl;
}

////////////////////////////////////////////////////////////////////////////////

// SIMPLE MODEL SOLUTION
template <typename T>
void Grid2D<T>::computeSMTemperature(const HeatSource& source, const ThermalProblem& thermalProblem) {
    const double K = thermalProblem.getK();
    const double H = thermalProblem.getH();
    const double T_AMB = thermalProblem.getTAmb();

	if (this->nx == 3 && this->ny == 3){
		this->setValue(
			1,
			1,
			T_AMB + (source.value(0.8, 0.5, thermalProblem))
			/ (2 * K * ((1.0 / (0.8 * 0.8)) + (1.0 / (0.5 * 0.5))) + H)
		);
	} else {
		return throw std::runtime_error("Error: The specified grid is not a 3x3 grid");
	}
}

// Build the grid representing the interior grid
Grid2D<std::size_t> buildInteriorIndexMap(std::size_t nx,std::size_t ny, const ThermalProblem& thermalProblem) {
    Grid2D<std::size_t> indexMap(nx, ny, thermalProblem);

    std::size_t index = 0;

    for (std::size_t j = 1; j < ny - 1; ++j) {
        for (std::size_t i = 1; i < nx - 1; ++i) {
            indexMap.setValue(i, j, index++);
        }
    }

    return indexMap;
}

template class Grid2D<double>;
template class Grid2D<std::size_t>;
