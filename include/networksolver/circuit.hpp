/**
 * @file circuit.hpp
 * @brief Circuit construction API.
 */

#ifndef CIRCUIT_HPP
#define CIRCUIT_HPP

#include <cstddef>
#include <optional>
#include <vector>

/// @brief Electrical network modelling and solving.
namespace networksolver {

/// @brief Identifier of a node within a Circuit.
using NodeId = std::size_t;
/// @brief Identifier of a resistor within a Circuit.
using ResistorId = std::size_t;

struct Resistor {
    NodeId a;
    NodeId b;
    double resistance;
};

/**
 * @brief Electrical circuit made of nodes and the components between them.
 */
class Circuit {
public:
    /**
    * @brief Creates an electrical node.
    * @return Unique identifier of the created node.
    */
    [[nodiscard]] NodeId add_node();
    [[nodiscard]] ResistorId add_resistor(NodeId a, NodeId b, double resistance);

    void set_voltage(NodeId node, double voltage);
    void set_ground(NodeId node) {
        set_voltage(node, 0.0);
    }

private:
    friend class CircuitSolver;

    std::vector<std::optional<double>> voltages_;
    std::vector<Resistor> resistors_;
};

} // namespace networksolver


#endif
