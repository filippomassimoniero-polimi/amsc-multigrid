#pragma once
/**
 * @file params.hpp
 * @brief Numerical parameters of the solver side
 */

#include "amg/types.hpp"

namespace amg {

struct SolverParams {
    // Smoothing
    int nu1 = 1;      // pre-smoothing sweeps per cycle
    int nu2 = 1;      // post-smoothing sweeps per cycle
    Real omega = 0.8; // Jacobi damping factor, 0 < omega <= 1 (ignored by Gauss-Seidel)

    // Outer iteration (stopping: ||r_k|| / ||r_0|| < tol or maxit iterations)
    Real tol = 1e-10;
    int maxit = 200;

    // Coarse
    Real coarse_tol = 1e-1;
    int coarse_maxit = 1000;

    // strength-of-connection threshold theta, 0 < theta <= 1
    Real theta = 0.25;
};

} // namespace amg
