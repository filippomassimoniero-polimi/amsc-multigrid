#pragma once
/**
 * @file problem.hpp
 * @brief Problem definition
 *
 * @warning The problem data is given as functions of (x, y). If we later want to import raw value
 *       arrays instead of functions, this struct and assemble() need a rework of
 */

#include "amg/types.hpp"

#include <functional>
#include <optional>
#include <string>

namespace amg {

struct Rect {
    Real x0 = 0, x1 = 1, y0 = 0, y1 = 1;
};

/**
 * @brief A scalar function of (x, y).
 */
using Fn2 = std::function<Real(Real, Real)>;

/**
 * @brief One test problem
 *
 *  - a     : diffusion coefficient, must be > 0 everywhere in the domain
 *  - f     : right-hand side (forcing term)
 *  - g     : Dirichlet boundary values
 *  - exact : exact solution, if known, for an error check
 */
struct Problem {
    std::string name;
    Rect domain;
    Fn2 a, f, g;
    std::optional<Fn2> exact;
};

} // namespace amg
