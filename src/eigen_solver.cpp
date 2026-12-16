
#include <Eigen/Sparse>
#include <Eigen/SparseLU>
#include <vector>
#include <cmath>
#include <stdexcept>

#include "../include/eigen_solver.hpp"


EigenSolver::EigenSolver(const ThermalProblem& thermalProblem): thermalProblem(thermalProblem) {}
EigenResult EigenSolver::solve(Grid2D<double>& grid, const HeatSource& source) const {

    // Grid dimensions
    const std::size_t nx = grid.getTotColumns();
    const std::size_t ny = grid.getTotRows();

    // Physical parameters
    const double L_X = thermalProblem.getLx();
    const double L_Y = thermalProblem.getLy();
    const double K = thermalProblem.getK();
    const double H = thermalProblem.getH();
    const double T_AMB = thermalProblem.getTAmb();

    // Check physical parameters
    if (nx < 3 || ny < 3 ||
        K <= 0 || H <= 0 || L_X <= 0 || L_Y <= 0 ||
        !std::isfinite(K) || !std::isfinite(H) ||
        !std::isfinite(L_X) || !std::isfinite(L_Y) ||
        !std::isfinite(T_AMB)) {
        throw std::invalid_argument("Invalid physical parameters");
    }

    // Grid spacing and coefficients
    const double dx = L_X / (nx - 1);
    const double dy = L_Y / (ny - 1);

    const double ax = K / (dx * dx);
    const double ay = K / (dy * dy);
    const double diagonal = 2 * (ax + ay) + H;

    if (!std::isfinite(diagonal)) {
        throw std::invalid_argument("Invalid matrix coefficients");
    }

    // Number of interior unknowns
    const std::size_t n = (nx - 2) * (ny - 2);
    const Eigen::Index N = static_cast<Eigen::Index>(n);

    Eigen::SparseMatrix<double> A(N, N);
    Eigen::VectorXd b = Eigen::VectorXd::Zero(N);

    std::vector<Eigen::Triplet<double>> triplets;

    // Assemble the linear system
    for (std::size_t j = 1; j < ny - 1; ++j) {
        for (std::size_t i = 1; i < nx - 1; ++i) {

            const Eigen::Index p = static_cast<Eigen::Index>((j - 1) * (nx - 2) + (i - 1));
            const double x = i * dx;
            const double y = j * dy;
            const double q = source.value(x, y, thermalProblem);

            if (!std::isfinite(q)) {
                throw std::invalid_argument("Invalid heat source value");
            }

            // Diagonal coefficient
            triplets.emplace_back(p, p, diagonal);

            // Right side
            b[p] = q + H * T_AMB;

            // Left neighbor
            if (i > 1) {
                triplets.emplace_back(p, p - 1, -ax);
            } else {
                b[p] += ax * T_AMB;
            }

            // Right neighbor
            if (i < nx - 2) {
                triplets.emplace_back(p, p + 1, -ax);
            } else {
                b[p] += ax * T_AMB;
            }

            // Bottom neighbor
            if (j > 1) {
                triplets.emplace_back(p, p - static_cast<Eigen::Index>(nx - 2), -ay);
            } 
            else {
                b[p] += ay * T_AMB;
            }

            // Top neighbor
            if (j < ny - 2) {
                triplets.emplace_back(p, p + static_cast<Eigen::Index>(nx - 2), -ay);
            } 
            else {
                b[p] += ay * T_AMB;
            }
        }
    }

    // Build sparse matrix
    A.setFromTriplets(triplets.begin(), triplets.end());
    A.makeCompressed();

    // Solve using SparseLU
    Eigen::SparseLU<Eigen::SparseMatrix<double>> solver;
    solver.compute(A);

    if (solver.info() != Eigen::Success) {
        throw std::runtime_error("Eigen factorization failed");
    }

    Eigen::VectorXd temperatures = solver.solve(b);

    if (solver.info() != Eigen::Success || !temperatures.allFinite()) {
        throw std::runtime_error("Eigen solution failed");
    }

    // Compute relative residual
    const double residualNorm = (b - A * temperatures).norm();
    const double rhsNorm = b.norm();

    const double relativeResidual =
        rhsNorm > 0 ? residualNorm / rhsNorm : residualNorm;

    if (!std::isfinite(relativeResidual)) {
        throw std::runtime_error("Invalid relative residual");
    }

    // Store results in the full grid
    Grid2D<double> solution(nx, ny, thermalProblem);

    for (std::size_t j = 1; j < ny - 1; ++j) {
        for (std::size_t i = 1; i < nx - 1; ++i) {

            const Eigen::Index p = static_cast<Eigen::Index>((j - 1) * (nx - 2) + (i - 1));
            solution.setValue(i, j, temperatures[p]);
        }
    }

    // Return the object
    grid = solution;
    return {
        solution,
        n,
        static_cast<std::size_t>(A.nonZeros()),
        relativeResidual
    };
}
