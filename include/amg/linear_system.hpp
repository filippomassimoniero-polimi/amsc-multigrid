#pragma once
/**
 * @file linear_system.hpp
 * @brief The problem side (problem, grid, assemble) produces a LinearSystem; the solver side
 * (kernels, smoother, solver, amg_setup, two_level) only ever sees this struct
 *
 */

#include "amg/csr.hpp"
#include "amg/types.hpp"

namespace amg {

/**
 * @brief A x = b, with A sparse SPD (n x n) and b of size n.
 */
struct LinearSystem {
    CsrMatrix A;
    Vector b;
};

} // namespace amg
