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

IdealVoltageSource::IdealVoltageSource(double emf, WdfBaseNode& child_node)
    : WdfBaseNode(child_node.port_resistance()), m_emf(emf) {}

IdealVoltageSource::IdealVoltageSource(WdfBaseNode& child_node)
    : WdfBaseNode(child_node.port_resistance()) {}

void IdealVoltageSource::set_incident(double a) {
    m_a = a;
}

double IdealVoltageSource::reflected() {
    return 2 * m_emf - m_a;
}

void IdealVoltageSource::set_emf(double emf) {
    m_emf = emf;
}
