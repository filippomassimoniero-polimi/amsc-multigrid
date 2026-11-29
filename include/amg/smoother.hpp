#pragma once
/**
 * @file smoother.hpp
 * @brief Smoothers (solver side).
 *
 * A smoother is any class satisfying the Smoother concept below. The smoother type is a template
 * parameter of the solvers that use it (SmootherSolver<E, S>, TwoLevelSolver<E, S>)
 */

#include "amg/csr.hpp"
#include "amg/exec.hpp"
#include "amg/params.hpp"
#include "amg/types.hpp"

#include <concepts>

namespace amg {

/**
 * @brief A smoother must provide
 *  - a constructor S(const CsrMatrix& A, const SolverParams& p);
 *  - apply(x, b, sweeps)
 */
template <class S>
concept Smoother =
    std::constructible_from<S, const CsrMatrix&, const SolverParams&> &&
    requires(S& s, Vector& x, const Vector& b, int sweeps) { s.apply(x, b, sweeps); };

/**
 * @brief Weighted Jacobi:
 */
template <ExecPolicy E>
class JacobiSmoother {
  public:
    JacobiSmoother(const CsrMatrix& A, const SolverParams& p)
        : A_(&A), omega_(p.omega), r_(A.rows()) {
        // TODO: implement
    }

    void apply(Vector& x, const Vector& b, int sweeps) {
        // TODO: implement
    }

  private:
    const CsrMatrix* A_;
    Real omega_;
    Vector inv_diag_; // 1 / a_ii
    Vector r_;        // residual
};

/**
 * @brief Gauss-Seidel:
 */
template <ExecPolicy E>
class GaussSeidelSmoother {
  public:
    GaussSeidelSmoother(const CsrMatrix& A, const SolverParams& p) : A_(&A) {}

    void apply(Vector& x, const Vector& b, int sweeps) {
        // TODO: implement
    }

  private:
    const CsrMatrix* A_;
};

} // namespace amg
