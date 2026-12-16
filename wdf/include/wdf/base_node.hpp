#pragma once

class WdfBaseNode {
public:
    /** Upwards facing port resistance */
    double m_port_resistance;

    WdfBaseNode(double port_resistance) : m_port_resistance(port_resistance) {};

    virtual ~WdfBaseNode() = default;

    /** Sets upwards facing port's incident wave */
    virtual void set_incident(double a) = 0;

    /** Calculates upwards facing port's reflected wave */
    virtual double reflected() = 0;

    /** Upwards facing port resistance */
    double port_resistance() const {
        return m_port_resistance;
    };
};
