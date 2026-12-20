#pragma once

class WdfBaseNode {
private:
    /** Upwards facing port resistance */
    double m_port_resistance;

public:
    WdfBaseNode(double port_resistance) : m_port_resistance(port_resistance) {};

    virtual ~WdfBaseNode() = default;

    /** Upwards facing port resistance */
    double get_port_resistance() const {
        return m_port_resistance;
    };

    /** Returns the volatge across the upwards facing port ( v = (a0+b0)/2 ) */
    double voltage() const {
        return (m_a0 + m_b0) / 2.0;
    };

    /**
     * Sets the upwards facing port's incident wave then propogates it. Must be called after
     * `update_reflected()`.
     */
    void update_incident(double a0) {
        m_a0 = a0;
        propagate_incident(a0);
    };

    /**
     * Calculates the upwards facing port's reflected wave and stores it (in `m_b0`). Must be called
     * before `update_incident()`.
     */
    double update_reflected() {
        m_b0 = calc_reflected();
        return m_b0;
    }

protected:
    /**
     * Propogate upwards facing port's incident wave. Must be called after
     * `reflected()`. For one-port root nodes, this is the incident wave coming from below.
     */
    virtual void propagate_incident(double a0) = 0;

    /**
     * Calculates upwards facing port's reflected wave. Must be called before `set_incident()`.
     * For one-port root nodes, this is the reflected wave going downwards.
     */
    virtual double calc_reflected() = 0;

protected:
    // incident wave of upwards facing port 0 a0[n] (downwards facing port for one-port root node)
    double m_a0 = 0.0;
    // reflected wave of upwards facing port 0 b0[n] (downwards facing port for one-port root node)
    double m_b0 = 0.0;
};
