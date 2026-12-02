#include <stdexcept>
#include "../include/source.hpp"
#include "../include/physical_constrains.hpp"
#include <cmath>

//check coordinates
static void checkCoordinates(double x, double y){
    if (!std::isfinite(x) || !std::isfinite(y)) {
        throw std::invalid_argument("Coordinates must be finite");
    }
    if(x<0.0 || x > L_X || y < 0.0 || y > L_Y){
        throw std::out_of_range("Coordinates out of range");
    }
}

//unifrom source
UniformSource::UniformSource(double energy): energy(energy){
    if (energy <=0 || !std::isfinite(energy)){
        throw std::invalid_argument("Energy must be positive and finite");
    }
}

double UniformSource::value(double x, double y) const {
     checkCoordinates(x,y);
     return energy;
}

//Hot spot source

double HotSpotSource::value(double x, double y) const {
    checkCoordinates(x,y);
    if (x>=0.60 && x<=1.00 && y>=0.35 && y<=0.65) {return 1200.0;}
    return 600.0;
}

//manufactured source 
double ManufacturedSource::value(double x, double y) const{
    checkCoordinates(x,y);
    const double pi= std::acos(-1.0);
    double sx = std::sin(pi*x/L_X);
    double sy = std::sin(pi*y/L_Y);

    double coefficient = K * (pi*pi / (L_X * L_X) + pi*pi / (L_Y * L_Y)) + H;
    return coefficient * 20.0 * sx * sy;
}



/*
Source::Source(double energy, double energy_alt, double x_min, double x_max, double y_min, double y_max)
: energy(energy), energy_alt(energy_alt), x_min(x_min), x_max(x_max), y_min(y_min), y_max(y_max){
    if(!(x_min >= 0.0 && x_max <= 1.60 && y_min >= 0.0 && y_max <= 1.00)){
        throw std::invalid_argument("Error: Boundaries must be smaller than the dimension of the panel!");
    }
}


double Source::getEnergy (double x, double y) const {
    if ((x >= x_min && x <= x_max) || (y >= y_min && y <= y_max)) {
        return energy;
    } else{
        return energy_alt;
    }
}

// Define default sources of heat (uniform or with a local hotspot)
Source unif(600);
Source hot(600, 1200, 0.60, 1.00, 0.35, 0.65);
*/