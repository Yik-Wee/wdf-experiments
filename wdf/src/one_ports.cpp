#include "wdf/one_ports.hpp"

Resistor::Resistor(double resistance_ohms) : WdfBaseNode(resistance_ohms) {};

void Resistor::propagate_incident(double a) {}

double Resistor::calc_reflected() {
    return 0;
}

CapacitorBilinearTransform::CapacitorBilinearTransform(double sample_rate, double capacitance)
    : WdfBaseNode(1 / (2 * sample_rate * capacitance)), m_a_delayed(0.0) {};

void CapacitorBilinearTransform::propagate_incident(double a) {
    m_a_delayed = a;
}

double CapacitorBilinearTransform::calc_reflected() {
    return m_a_delayed;
}

IdealVoltageSource::IdealVoltageSource(double emf, WdfBaseNode& child_node)
    : WdfBaseNode(child_node.get_port_resistance()), m_emf(emf) {}

IdealVoltageSource::IdealVoltageSource(WdfBaseNode& child_node)
    : WdfBaseNode(child_node.get_port_resistance()) {}

void IdealVoltageSource::propagate_incident(double a) {
    // m_a = a;
}

double IdealVoltageSource::calc_reflected() {
    return 2 * m_emf - m_a0;
}

void IdealVoltageSource::set_emf(double emf) {
    m_emf = emf;
}
