#pragma once
/**
 * @file driver.hpp
 * @brief The execution pipeline for one run
 */

#include "amg/amg_setup.hpp"
#include "amg/assemble.hpp"
#include "amg/config.hpp"
#include "amg/exec.hpp"
#include "amg/grid.hpp"
#include "amg/linear_system.hpp"
#include "amg/problem.hpp"
#include "amg/smoother.hpp"
#include "amg/solver.hpp"
#include "amg/two_level.hpp"
#include "amg/types.hpp"

#include <chrono>
#include <utility>

namespace amg {

struct RunResult {
    Grid grid;
    Vector x{};     // solution on the interior nodes
    Vector field{}; // solution on all nodes, boundary included
    SolveStats stats{};
    double setup_seconds = 0; // build_two_level + solver construction
    double solve_seconds = 0; // solve() only
};

template <ExecPolicy E, Smoother S>
RunResult run(const Problem& problem, const Config& config) {
    // TODO run and track time
    return RunResult{.grid = Grid(problem.domain, config.nx, config.ny)};
}

} // namespace amg
