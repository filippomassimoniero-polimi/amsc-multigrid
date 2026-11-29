#pragma once
/**
 * @file two_level.hpp
 * @brief The two-level AMG solver. See NLA P5 slide 25, Prof. Paola F. Antonietti | Numerical
 * Linear Algebra | A.Y. 2026-2027
 */

#include "amg/amg_setup.hpp"
#include "amg/csr.hpp"
#include "amg/exec.hpp"
#include "amg/params.hpp"
#include "amg/smoother.hpp"
#include "amg/solver.hpp"
#include "amg/types.hpp"

#include <utility>

namespace amg {

template <ExecPolicy E, Smoother S>
class TwoLevelSolver {
  public:
    /**
     * @brief Set up the solver on a hierarchy built beforehand.
     * @param A        fine matrix (kept by pointer, must outlive the solver)
     * @param h        hierarchy built with build_two_level(A, p.theta) (moved in, owned)
     * @param smoother already constructed on A
     * @param p        nu1, nu2, tol, maxit, coarse_tol, coarse_maxit are used here
     */
    TwoLevelSolver(const CsrMatrix& A, TwoLevelHierarchy h, S smoother, const SolverParams& p)
        : A_(&A), h_(std::move(h)), smoother_(std::move(smoother)), params_(p),
          coarse_(h_.Ac, p.coarse_tol, p.coarse_maxit), r_(A.rows()), rc_(h_.Ac.rows()),
          ec_(h_.Ac.rows()), e_(A.rows()) {}

    void cycle(Vector& x, const Vector& b) {
        // TODO: implement steps 1-7 with the kernels from kernels.hpp.
    }

    SolveStats solve(Vector& x, const Vector& b) {
        // TODO: implement
        return {};
    }

    const TwoLevelHierarchy& hierarchy() const { return h_; }

  private:
    const CsrMatrix* A_;
    TwoLevelHierarchy h_;
    S smoother_;
    SolverParams params_;
    CGSolver<E> coarse_;
    Vector r_, rc_, ec_, e_;
};

} // namespace amg
