#pragma once

#include "base_node.hpp"

class Resistor : public WdfBaseNode {
public:
    Resistor(double resistance_ohms);
    void set_incident(double a) override;
    double reflected() override;
};

class CapacitorBilinearTransform : public WdfBaseNode {
private:
    double m_a_delayed; // a[n-1]

public:
    CapacitorBilinearTransform(double sample_rate, double capacitance);
    void set_incident(double a) override;
    double reflected() override;
};
