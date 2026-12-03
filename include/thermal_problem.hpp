#ifndef THERMAL_PROBLEM_HPP
#define THERMAL_PROBLEM_HPP

#include <memory>
#include "source.hpp"

class ThermalProblem {
private:
    double L_X;
    double L_Y;
    double K;
    double H;
    double T_AMB;
    /*std::unique_ptr<HeatSource> source;*/

public:
    ThermalProblem(/*std::unique_ptr<HeatSource> source,*/
                   double L_X = 1.6,
                   double L_Y = 1.0,
                   double K = 0.45,
                   double H = 10.0,
                   double T_AMB = 298.15);

    double getLx() const;
    double getLy() const;
    double getK() const;
    double getH() const;
    double getTAmb() const;
    /*const HeatSource& getSource() const;*/
};

#endif