#pragma once

class WdfBaseNode {
private:
    /** Upwards facing port resistance */
    double m_port_resistance;

public:
    WdfBaseNode(double port_resistance) : m_port_resistance(port_resistance) {};

    virtual ~WdfBaseNode() = default;

    /**
     * Sets upwards facing port's incident wave. Must be called after `reflected()`.
     * For one-port root nodes, this is the incident wave coming from below.
     */
    virtual void set_incident(double a) = 0;

    /**
     * Calculates upwards facing port's reflected wave. Must be called before `set_incident()`.
     * For one-port root nodes, this is the reflected wave going downwards.
     */
    virtual double reflected() = 0;

    /** Upwards facing port resistance */
    double port_resistance() const {
        return m_port_resistance;
    };
};
