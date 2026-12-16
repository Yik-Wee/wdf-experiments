#include "wdf/one_ports.hpp"

Resistor::Resistor(double resistance_ohms) : WdfBaseNode(resistance_ohms) {};

void Resistor::set_incident(double a) {}

double Resistor::reflected() {
    return 0;
}

CapacitorBilinearTransform::CapacitorBilinearTransform(double sample_rate, double capacitance)
    : WdfBaseNode(1 / (2 * sample_rate * capacitance)), m_a_delayed(0.0) {};

void CapacitorBilinearTransform::set_incident(double a) {
    m_a_delayed = a;
}

double CapacitorBilinearTransform::reflected() {
    return m_a_delayed;
}
