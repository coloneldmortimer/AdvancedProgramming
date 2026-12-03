#include <iostream>
#include <iomanip>
#include <vector>
#include <numeric>
#include <stdexcept>
#include <cmath>
#include <utility>
#include <fstream>
#include "../include/thermal_problem.hpp"
#include "../include/physical_grid.hpp"


// CONSTRUCTOR

Grid2D::Grid2D (std::size_t nx, std::size_t ny, ThermalProblem thermalProblem):
nx(nx), ny(ny), thermalProblem(thermalProblem) {	
	if (!(nx >= 3 && ny >= 3)) {
		throw std::invalid_argument("Grid dimention must be at least 3x3");
	}
	
    if (nx > std::numeric_limits<std::size_t>::max() / ny) {
        throw std::overflow_error("Grid dimensions are too large");
    }

  const double T_AMB = thermalProblem.getTAmb();  
  data = std::vector<double>(nx * ny, T_AMB);   


/*Not necessary 
	// Initialization of the boundary points
	for(std::size_t j = 0; j < ny; ++j){
		if(j == 0 || j == (ny-1)){
			for(std::size_t i = 0; i < nx; ++i){
				data[flatToIndex(i,j)] = T_AMB;
			}
		} else {
			data[flatToIndex(0,j)] = T_AMB;
			data[flatToIndex(nx-1,j)] = T_AMB;
		}
	}
*/
}

////////////////////////////////////////////////////////////////////////////////

// COORDINATE CONVERSIONS

std::size_t Grid2D::flatToIndex(std::size_t i, std::size_t j) const {
	if (i >= nx || j >= ny) {
        throw std::out_of_range("Flat coordinates out of range");
    }
	return j*nx + i;
}

std::size_t Grid2D::sparseToIndex(std::size_t i, std::size_t j) const {
	if (i == 0 || i >= (nx-1) || j == 0 || j >= (ny-1)) {
        throw std::out_of_range("Sparse coordinates out of range");
    }
	return (j-1)*(nx-2) + (i-1);
}

std::size_t Grid2D::coordinatesToIndex(double x, double y) const {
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


std::pair<double, double> Grid2D::flatToCoordinates(std::size_t i, std::size_t j) const {
    const double L_X = thermalProblem.getLx();
    const double L_Y = thermalProblem.getLy();

	if (i >= nx || j >= ny) {
        throw std::out_of_range("Flat coordinates out of range");
    }
	double x = L_X * ((double) i / (nx-1));
	double y = L_Y * ((double) j / (ny-1));

	return std::make_pair(x, y);
}

std::pair<std::size_t, std::size_t> Grid2D::indexToFlat(std::size_t index) const {
    if (index >= data.size()) {
        throw std::out_of_range("Index out of range");
    }

    std::size_t i = index % nx;
    std::size_t j = index / nx;

    return std::make_pair(i, j);
}

std::pair<double, double> Grid2D::indexToCoordinates(std::size_t index) const {
	std::pair<std::size_t, std::size_t> flat_coordinates = this->indexToFlat(index);
	std::pair<double, double> coordinates = flatToCoordinates(flat_coordinates.first, flat_coordinates.second);

	return std::make_pair(coordinates.first, coordinates.second);
}


////////////////////////////////////////////////////////////////////////////////

// GENERAL METHODS

std::size_t Grid2D::getIndex (std::size_t x, std::size_t y) const {
	if (x >= nx || y >= ny) {
		throw std::out_of_range("Coordinates out of range");
	}

	return flatToIndex(x,y);
}

double Grid2D::getValue (std::size_t x, std::size_t y) const {
	if (x >= nx || y >= ny) {
		throw std::out_of_range("Coordinates out of range");
	}

	return data[flatToIndex(x,y)];
}

void Grid2D::setValue(std::size_t x, std::size_t y, double value) {
    if (x >= nx || y >= ny) {
        throw std::out_of_range("Coordinates out of range");
    }
	if (!std::isfinite(value)) {
    	throw std::invalid_argument("Temperature must be finite");
	}

    data[flatToIndex(x,y)] = value;
}

std::size_t Grid2D::getTotColumns() const {
	return(nx);
}

std::size_t Grid2D::getTotRows() const {
	return(ny);
}

void Grid2D::printMatrix() const {
	std::cout << "Grid matrix:\n";
	for(std::size_t j = 0; j < ny; ++j){
		for(std::size_t i = 0; i < nx; ++i){
			std::cout << std::setw(8) << data[flatToIndex(i,j)];
		}
		std::cout << std::endl;
	}
}

void Grid2D::generateCSV() const {
	std::cout << "Creating/opening the CSV file..." << std::endl;

    std::ofstream csvFile("output/panelTemperature.csv");
	if (!csvFile) {
        throw std::runtime_error("Unable to create/open CSV file");
    } else {
		std::cout << "File created/opened with success." << std::endl;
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
	std::cout << "File updated with success." << std::endl;
}

////////////////////////////////////////////////////////////////////////////////

// TEMPERATURE INFORMATIONS

double Grid2D::getMeanTemperature() const{
	double sum = std::accumulate(data.begin(), data.end(), 0.0);
	return sum / data.size();
}

TemperatureInfo Grid2D::getMinTemperature() const{
	double min = data[0];
	std::size_t ind = 0;

	for (std::size_t i = 1; i < data.size(); ++i) {
		if (data[i] < min) {
			min = data[i];
			ind = i;
		}
	}

	TemperatureInfo t_min = {min, ind};
	return t_min;
}

TemperatureInfo Grid2D::getMaxTemperature() const{
	double max = data[0];
	std::size_t ind = 0;

	for (std::size_t i = 1; i < data.size(); ++i) {
		if (data[i] > max) {
			max = data[i];
			ind = i;
		}
	}

	TemperatureInfo t_max = {max, ind};
	return t_max;
}

double Grid2D::getDeltaTemperature() const{
    const double T_AMB = thermalProblem.getTAmb();

	return this->getMaxTemperature().value - T_AMB;
}


void Grid2D::printTemperatureInfo() const{
	std::pair<double, double> maxTemperatureCoordinates = this->indexToCoordinates(this->getMaxTemperature().index);

	std::cout << "\nTemperature informations:"
	<< "\nThe maximum temperature is " << this->getMaxTemperature().value
	<< " K at point (" << maxTemperatureCoordinates.first << ", " << maxTemperatureCoordinates.second << ")."
	<< "\nThe mean temperature is " << this->getMeanTemperature() << " K."
	<< std::endl;
}

////////////////////////////////////////////////////////////////////////////////

// SIMPLE MODEL SOLUTION

void Grid2D::computeSMTemperature (const HeatSource& source) {
    const double K = thermalProblem.getK();
    const double H = thermalProblem.getH();
    const double T_AMB = thermalProblem.getTAmb();

	if (this->nx == 3 && this->ny == 3){
		this->setValue(
			1,
			1,
			T_AMB + (source.value(0.8, 0.5))
			/ (2 * K * ((1.0 / (0.8 * 0.8)) + (1.0 / (0.5 * 0.5))) + H)
		);
	} else {
		return throw std::runtime_error("Error: The specified grid is not a 3x3 grid");
	}
}
