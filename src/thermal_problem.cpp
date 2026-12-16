#include <cmath>
#include <stdexcept>

#include "thermal_problem.hpp"

ThermalProblem::ThermalProblem(double L_X,
                               double L_Y,
                               double K,
                               double H,
                               double T_AMB)
    : L_X(L_X), L_Y(L_Y), K(K), H(H), T_AMB(T_AMB) {

    // Checks if values are non positive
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

ThermalProblem defaultThermalProblem(1.6, 1.0, 0.45, 10.0, 298.15);
