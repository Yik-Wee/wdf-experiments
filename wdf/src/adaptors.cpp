#include "wdf/adaptors.hpp"

Parallel3Port::Parallel3Port(WdfBaseNode& port_1_node, WdfBaseNode& port_2_node)
    : WdfBaseNode(calc_r0(port_1_node.get_port_resistance(), port_2_node.get_port_resistance())),
      m_port_1_node(port_1_node), m_port_2_node(port_2_node) {}

double Parallel3Port::calc_r0(double r1, double r2) {
    return 1.0 / (1.0 / r1 + 1.0 / r2);
}

void Parallel3Port::propagate_incident(double a0) {
    double r1 = m_port_1_node.get_port_resistance();
    double r2 = m_port_2_node.get_port_resistance();

    m_a0 = a0;

    m_b1 = a0 + (r1 * m_a2 - r1 * m_a1) / (r1 + r2);
    m_b2 = a0 + (r2 * m_a1 - r2 * m_a2) / (r1 + r2);

    m_port_1_node.update_incident(m_b1);
    m_port_2_node.update_incident(m_b2);
};

double Parallel3Port::calc_reflected() {
    // TODO maybe just store r1+r2, but will just leave it like this for now
    double r1 = m_port_1_node.get_port_resistance();
    double r2 = m_port_2_node.get_port_resistance();

    // for downwards facing port, reflected wave from port's node is incident to our node
    m_a1 = m_port_1_node.update_reflected();
    m_a2 = m_port_2_node.update_reflected();

    return (m_a1 * r2 + m_a2 * r1) / (r1 + r2);
};

Series3Port::Series3Port(WdfBaseNode& port_1_node, WdfBaseNode& port_2_node)
    : WdfBaseNode(calc_r0(port_1_node.get_port_resistance(), port_2_node.get_port_resistance())),
      m_port_1_node(port_1_node), m_port_2_node(port_2_node) {}

double Series3Port::calc_r0(double r1, double r2) {
    return r1 + r2;
}

void Series3Port::propagate_incident(double a0) {
    double r1 = m_port_1_node.get_port_resistance();
    double r2 = m_port_2_node.get_port_resistance();

    m_a0 = a0;

    m_b1 = (r2 * m_a1 - r1 * m_a2 - r1 * a0) / (r1 + r2);
    m_b2 = (-r2 * m_a1 + r1 * m_a2 - r2 * a0) / (r1 + r2);

    m_port_1_node.update_incident(m_b1);
    m_port_2_node.update_incident(m_b2);
}

double Series3Port::calc_reflected() {
    double r1 = m_port_1_node.get_port_resistance();
    double r2 = m_port_2_node.get_port_resistance();

    // for downwards facing port, reflected wave from port's node is incident to our node
    m_a1 = m_port_1_node.update_reflected();
    m_a2 = m_port_2_node.update_reflected();

    return -m_a1 - m_a2;
}
