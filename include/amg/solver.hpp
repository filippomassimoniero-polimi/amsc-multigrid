#pragma once
/**
 * @file solver.hpp
 * @brief Standalone iterative solvers
 */

#include "amg/csr.hpp"
#include "amg/exec.hpp"
#include "amg/smoother.hpp"
#include "amg/types.hpp"

#include <utility>
#include <vector>

namespace amg {

struct SolveStats {
    bool converged = false;
    int iterations = 0;
    Real final_rel_residual = 0; 
    /**
     * @brief Relative residual after each iteration
     */
    std::vector<Real> history;
};

/**
 * @brief Conjugate Gradient for SPD A. Used as the coarse-grid solver of the two-level method.
 */
template <ExecPolicy E>
class CGSolver {
  public:
    CGSolver(const CsrMatrix& A, Real tol, int maxit)
        : A_(&A), tol_(tol), maxit_(maxit), r_(A.rows()), p_(A.rows()), Ap_(A.rows()) {}

    SolveStats solve(Vector& x, const Vector& b) {
        // TODO: implement
        return {};
    }

  private:
    const CsrMatrix* A_;
    Real tol_;
    int maxit_;
    Vector r_, p_, Ap_;
};

/**
 * @brief Plain smoother iteration: repeat one sweep of S until converged.
 */
template <ExecPolicy E, Smoother S>
class SmootherSolver {
  public:
    SmootherSolver(const CsrMatrix& A, S smoother, Real tol, int maxit)
        : A_(&A), smoother_(std::move(smoother)), tol_(tol), maxit_(maxit), r_(A.rows()) {}

    SolveStats solve(Vector& x, const Vector& b) {
        // TODO: implement
        return {};
    }

  private:
    const CsrMatrix* A_;
    S smoother_;
    Real tol_;
    int maxit_;
    Vector r_;
};

} // namespace amg
