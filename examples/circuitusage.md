## Example `networksolver` Usage

```cpp
#include <iostream>

#include <networksolver/circuit.hpp>
#include <networksolver/solver.hpp>

int main() {
    networksolver::Circuit circuit;

    const auto a = circuit.add_node();
    const auto b = circuit.add_node();
    const auto gnd = circuit.add_node();

    circuit.set_voltage(a, 12.0);
    circuit.set_ground(gnd);

    const auto r1 = circuit.add_resistor(a, b, 4.0);
    const auto r2 = circuit.add_resistor(b, gnd, 8.0);

    const auto result = networksolver::CircuitSolver::solve(circuit);

    std::cout << result.voltages[b] << '
';  // 8 V
    std::cout << result.currents[r1] << '
'; // 1 A
    std::cout << result.powers[r2] << '
';   // 8 W
}
```
