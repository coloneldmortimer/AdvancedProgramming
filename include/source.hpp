#ifndef SOURCE_HPP
#define SOURCE_HPP


// Abstract class for the heat sources
class HeatSource {
public:
    virtual double value(double x, double y) const = 0;
    virtual ~HeatSource() = default;
};

// Uniform heat source
class UniformSource : public HeatSource {
private:
    double energy;

public:
    UniformSource(double energy = 600.0);
    double value(double x, double y) const override;
};

// Heat source with a local hot spot
class HotSpotSource : public HeatSource {
public:
    double value(double x, double y) const override;
};

// Heat source for the manufactured solution
class ManufacturedSource : public HeatSource {
public:
    double value(double x, double y) const override;
};

/*
class Source {
private:
    double energy;
    double energy_alt;
    double x_min;
    double x_max;
    double y_min;
    double y_max;

public:
    Source(double energy,
           double energy_alt = 600,
           double x_min = 0.00,
           double x_max = 1.60,
           double y_min = 0.00,
           double y_max = 1.00);

    double getEnergy(double x, double y) const;
};

extern Source hot;
extern Source unif;
*/

#endif
