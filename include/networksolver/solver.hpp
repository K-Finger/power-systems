#ifndef SOLVER_HPP
#define SOLVER_HPP

#include <vector>

#include "networksolver/circuit.hpp"

namespace networksolver {

struct SolverResult {
    std::vector<double> voltages;
    std::vector<double> currents;
    std::vector<double> powers;
};

class CircuitSolver {
public:
    [[nodiscard]] static SolverResult solve(const Circuit& circuit);
};

}

#endif
