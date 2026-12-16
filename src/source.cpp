#include <cmath>
#include <stdexcept>

#include "source.hpp"
#include "thermal_problem.hpp"


// SUPPORT FUNCTIONS -----------------------------------------------------------

// Function to check coordinates
static void checkCoordinates(double x, double y, const ThermalProblem& thermalProblem){
    const double L_X = thermalProblem.getLx();
    const double L_Y = thermalProblem.getLy();

    if (!std::isfinite(x) || !std::isfinite(y)) {
        throw std::invalid_argument("Coordinates must be finite");
    }
    if(x<0.0 || x > L_X || y < 0.0 || y > L_Y){
        throw std::out_of_range("Coordinates out of range");
    }
}


// CLASS MEMBERS ---------------------------------------------------------------
// Unifrom source
UniformSource::UniformSource(double energy): energy(energy){
    if (energy <=0 || !std::isfinite(energy)){
        throw std::invalid_argument("Energy must be positive and finite");
    }
}

// Uniform source initialization
double UniformSource::value(double x, double y, const ThermalProblem& thermalProblem) const {
     checkCoordinates(x,y, thermalProblem);
     return energy;
}

// Hot spot source initialization
double HotSpotSource::value(double x, double y, const ThermalProblem& thermalProblem) const {
    checkCoordinates(x,y, thermalProblem);
    if (x>=0.60 && x<=1.00 && y>=0.35 && y<=0.65) {return 1200.0;}
    return 600.0;
}

// Manufactured source initialization
double ManufacturedSource::value(double x, double y, const ThermalProblem& thermalProblem) const{
    const double L_X = thermalProblem.getLx();
    const double L_Y = thermalProblem.getLy();
    const double K = thermalProblem.getK();
    const double H = thermalProblem.getH();

    checkCoordinates(x,y, thermalProblem);
    const double pi= std::acos(-1.0);
    double sx = std::sin(pi*x/L_X);
    double sy = std::sin(pi*y/L_Y);

    double coefficient = K * (pi*pi / (L_X * L_X) + pi*pi / (L_Y * L_Y)) + H;
    return coefficient * 20.0 * sx * sy;
}

