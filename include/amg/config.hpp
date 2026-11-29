#pragma once
#include "amg/params.hpp"
#include "amg/types.hpp"

#include <string>

namespace amg {

enum class ExecKind { Serial, OpenMP };

enum class SmootherKind { Jacobi, GaussSeidel };

struct Config {
    // Discretization: number of intervals in x and y
    Index nx = 64, ny = 64;

    // Execution
    ExecKind exec = ExecKind::Serial;

    // Solver
    SmootherKind smoother = SmootherKind::Jacobi;
    SolverParams solver;

    // Output files; an empty path means "don't write it"
    std::string out_solution, out_history, out_summary;
};

} // namespace amg
