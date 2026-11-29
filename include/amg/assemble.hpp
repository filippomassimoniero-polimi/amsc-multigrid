#pragma once

#include "amg/grid.hpp"
#include "amg/linear_system.hpp"
#include "amg/problem.hpp"
#include "amg/types.hpp"

namespace amg {

/**
 * @brief 5-point finite-difference discretization of the poisson equation
 */
LinearSystem assemble(const Problem& problem, const Grid& grid);

/**
 * @brief Interior x plus boundary values g -> field on all nodes
 */
Vector embed_solution(const Problem& problem, const Grid& grid, const Vector& x);

} // namespace amg
