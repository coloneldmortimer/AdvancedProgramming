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

#endif
