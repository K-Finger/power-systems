/*
 * @file circuit.cpp
 * @brief Circuit implementation.
 */

#include "networksolver/circuit.hpp"
#include <cmath>
#include <stdexcept>

namespace networksolver {

NodeId Circuit::add_node() {
    voltages_.push_back(std::nullopt);
    return voltages_.size() - 1;
}

ResistorId Circuit::add_resistor(NodeId a, NodeId b, double resistance) {
    if (a == b) {
        throw std::invalid_argument("Resistor cannot connect a node to itself");
    }

    if (a >= voltages_.size() || b >= voltages_.size()) {
        throw std::out_of_range("Node does not exist");
    }

    if (resistance <= 0 || !std::isfinite(resistance)) {
        throw std::invalid_argument("Resistance must be finite and positive");
    }

    resistors_.push_back({a, b, resistance});
    return resistors_.size() - 1;
}

void Circuit::set_voltage(NodeId node, double voltage) {
    if (node >= voltages_.size()) {
        throw std::out_of_range("Node does not exist");
    }

    if (!std::isfinite(voltage)) {
        throw std::invalid_argument("Voltage must be finite");
    }

    voltages_[node] = voltage;
}

}
