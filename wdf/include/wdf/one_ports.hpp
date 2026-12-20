#pragma once

#include "base_node.hpp"

class Resistor : public WdfBaseNode {
public:
    Resistor(double resistance_ohms);
    void propagate_incident(double a) override;
    double calc_reflected() override;
};

class CapacitorBilinearTransform : public WdfBaseNode {
private:
    double m_a_delayed; // a[n-1]

public:
    CapacitorBilinearTransform(double sample_rate, double capacitance);
    void propagate_incident(double a) override;
    double calc_reflected() override;
};

/**
 * Non-adaptable ideal voltage source. Should be used at the root of the tree.
 * Note that the `port_resistance()` is the child node's upwards facing port resistance.
 */
class IdealVoltageSource : public WdfBaseNode {
private:
    double m_emf = 0.0;
    // double m_a = 0.0;

public:
    IdealVoltageSource(double emf, WdfBaseNode& child_node);
    IdealVoltageSource(WdfBaseNode& child_node);
    /** Incident wave coming from below. Must be called before `reflected()` */
    void propagate_incident(double a) override;
    /**
     * Reflected wave going downwards. Must be called after `set_incident()` since ideal voltage
     * source is non-adaptable
     */
    double calc_reflected() override;

    void set_emf(double emf);
};

// class ResistiveVoltageSource : public WdfBaseNode {
//     // TODO
// private:
//     double m_emf;
//     double m_resistance;

// public:
//     ResistiveVoltageSource(double emf, double resistance);
//     void set_incident(double a) override;
//     double reflected() override;

//     void set_emf(double emf);
// };
