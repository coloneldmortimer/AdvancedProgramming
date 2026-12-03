#include <cmath>
#include <stdexcept>
#include <utility>
#include "../include/thermal_problem.hpp"

ThermalProblem::ThermalProblem(/*std::unique_ptr<HeatSource> source,*/
                               double L_X,
                               double L_Y,
                               double K,
                               double H,
                               double T_AMB)
    : L_X(L_X), L_Y(L_Y), K(K), H(H), T_AMB(T_AMB)/*, source(std::move(source))*/ {
    /*
    if (!this->source) {
        throw std::invalid_argument("HeatSource cannot be null");
    }
    */
    if (L_X <= 0.0 || L_Y <= 0.0 || K <= 0.0 || H <= 0.0 ||
        !std::isfinite(L_X) || !std::isfinite(L_Y) ||
        !std::isfinite(K) || !std::isfinite(H) || !std::isfinite(T_AMB)) {
        throw std::invalid_argument("Thermal problem parameters must be positive and finite");
    }
}

double ThermalProblem::getLx() const { return L_X; }
double ThermalProblem::getLy() const { return L_Y; }
double ThermalProblem::getK() const { return K; }
double ThermalProblem::getH() const { return H; }
double ThermalProblem::getTAmb() const { return T_AMB; }
/*
const HeatSource& ThermalProblem::getSource() const { return *source; }
*/