#ifndef THERMAL_PROBLEM_HPP
#define THERMAL_PROBLEM_HPP

// This class contains the thermal problem physical constants:
// L_X: Lenght of the solar panel
// L_Y: Height of the solar panel
// K: In-plane conductivity multiplied by panel thickness
// H: Effective heat loss from the panel faces
// T_AMB: Ambient temperature
class ThermalProblem {
private:
    double L_X;
    double L_Y;
    double K;
    double H;
    double T_AMB;

public:
    ThermalProblem(double L_X = 1.6,
                   double L_Y = 1.0,
                   double K = 0.45,
                   double H = 10.0,
                   double T_AMB = 298.15);

    // Return lenght of the panel
    double getLx() const;

    // Return height of the panel
    double getLy() const;

    // Return K constant (in-plane conductivity multiplied by panel thickness)
    double getK() const;

    // Return H constant (effective heat loss from the panel faces)
    double getH() const;

    // Return ambient temperature
    double getTAmb() const;
};

#endif
