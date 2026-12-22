#pragma once

#include "base_node.hpp"

/**
 * For voltage waves,
 * b0 =       (R2/(R1+R2)) a1 +  (R1/(R1+R2)) a2
 * b1 = a0 + (-R1/(R1+R2)) a1 +  (R1/(R1+R2)) a2
 * b2 = a0 +  (R2/(R1+R2)) a1 + (-R2/(R1+R2)) a2
 *
 * where R0 = 1/(1/R1 + 1/R2) to adapt port 0 (upwards facing port)
 */
class Parallel3Port : public WdfBaseNode {
private:
    WdfBaseNode& m_port_1_node;
    WdfBaseNode& m_port_2_node;

    // double m_a0 = 0.0;
    double m_a1 = 0.0, m_a2 = 0.0; // cached from reflected() call

    double m_b1 = 0.0;
    double m_b2 = 0.0;

public:
    Parallel3Port(WdfBaseNode& port_1_node, WdfBaseNode& port_2_node);

    /** Calculates port resistance of port 0 (upwards facing port), R0 */
    static double calc_r0(double r1, double r2);

protected:
    /** Sets incident wave a0 of upwards facing port then calculates b1 and b2 */
    void propagate_incident(double a0) override;

    /** Calculates b0 */
    double calc_reflected() override;
};

/**
 * For voltage waves,
 * b0 =                      - a1 +            - a2
 * b1 = (-R1/(R1+R2)) a0 +  (R2/(R1+R2)) a1 + (-R1/(R1+R2)) a2
 * b2 = (-R2/(R1+R2)) a0 + (-R2/(R1+R2)) a1 +  (R1/(R1+R2)) a2
 *
 * where R0 = R1 + R2
 */
class Series3Port : public WdfBaseNode {
private:
    WdfBaseNode& m_port_1_node;
    WdfBaseNode& m_port_2_node;

    // double m_a0 = 0.0;
    double m_a1 = 0.0, m_a2 = 0.0; // cached from reflected() call

    double m_b1 = 0.0;
    double m_b2 = 0.0;

public:
    Series3Port(WdfBaseNode& port_1_node, WdfBaseNode& port_2_node);

    /** Calculates port resistance of port 0 (upwards facing port), R0 */
    static double calc_r0(double r1, double r2);

protected:
    /** Sets incident wave a0 of upwards facing port then calculates b1 and b2 */
    void propagate_incident(double a0) override;

    /** Calculates b0 */
    double calc_reflected() override;
};
