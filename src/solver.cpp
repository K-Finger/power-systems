#include "networksolver/solver.hpp"
#include <stdexcept>
#include <Eigen/Dense>

namespace networksolver {

SolverResult CircuitSolver::solve(const Circuit& circuit) {
    std::size_t n = circuit.voltages_.size();

    // TODO: G is dense (n*n memory, O(m^3) solve) but each resistor only
    // touches 4 entries, so it is almost all zeros. For large circuits switch
    // to Eigen::SparseMatrix<double> (assembled from Eigen::Triplet<double>)
    // and Eigen::SimplicialLDLT, which scales roughly linearly for typical
    // circuits. Build the reduced matrix directly in one pass over the
    // resistors instead of building G first and copying out of it.
    Eigen::MatrixXd G = Eigen::MatrixXd::Zero(n, n);

    for (const auto& resistor : circuit.resistors_) {
        const double g = 1.0 / resistor.resistance;
        const NodeId a = resistor.a;
        const NodeId b = resistor.b;

        G(a, a) += g;
        G(b, b) += g;
        G(a, b) -= g;
        G(b, a) -= g;
    }

    std::vector<NodeId> unknown;
    std::vector<NodeId> fixed;

    for (NodeId i = 0; i < n; ++i) {
        if (circuit.voltages_[i].has_value()) {
            fixed.push_back(i);
        } else {
            unknown.push_back(i);
        }
    }

    const std::size_t m = unknown.size();

    Eigen::MatrixXd G_reduced = Eigen::MatrixXd::Zero(m, m);
    Eigen::VectorXd rhs = Eigen::VectorXd::Zero(m);

    for (std::size_t i = 0; i < m; ++i) {
        const NodeId a = unknown[i];

        for (std::size_t j = 0; j < m; ++j) {
            const NodeId b = unknown[j];
            G_reduced(i, j) = G(a, b);
        }

        for (const NodeId b : fixed) {
            rhs(i) -= G(a, b) * circuit.voltages_[b].value();
        }
    }

    SolverResult result;
    result.voltages.resize(n);

    for (const NodeId node : fixed) {
        result.voltages[node] = circuit.voltages_[node].value();
    }

    if (m > 0) {
        // G_reduced is symmetric positive definite when every connected part
        // of the circuit has a fixed voltage, so Cholesky (LLT) applies. It
        // fails on floating nodes, which have no unique solution.
        const Eigen::LLT<Eigen::MatrixXd> llt(G_reduced);

        if (llt.info() != Eigen::Success) {
            throw std::runtime_error("Circuit has no unique solution");
        }

        const Eigen::VectorXd solution = llt.solve(rhs);

        if (!solution.allFinite()) {
            throw std::runtime_error("Circuit has no unique solution");
        }

        for (std::size_t i = 0; i < m; ++i) {
            result.voltages[unknown[i]] = solution(i);
        }
    }

    result.currents.reserve(circuit.resistors_.size());
    result.powers.reserve(circuit.resistors_.size());

    for (const auto& resistor : circuit.resistors_) {
        const double current =
            (result.voltages[resistor.a] - result.voltages[resistor.b]) / resistor.resistance;

        result.currents.push_back(current);
        result.powers.push_back(current * current * resistor.resistance);
    }

    return result;
}

} // namespace networksolver
