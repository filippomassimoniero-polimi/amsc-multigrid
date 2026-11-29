#pragma once
/**
 * @file io.hpp
 * @brief Output.
 *
 * @todo All stubs for now: file formats (VTK? CSV?) and any library are still to be decided.
 */

#include "amg/config.hpp"
#include "amg/driver.hpp"
#include "amg/grid.hpp"
#include "amg/solver.hpp"
#include "amg/types.hpp"

#include <string>

namespace amg {

/**
 * @brief Write the full solution field for plotting.
 */
void write_solution(const std::string& path, const Grid& grid, const Vector& field);

/**
 * @brief Write the residual history for convergence plots.
 */
void write_history(const std::string& path, const SolveStats& stats);

/**
 * @brief Append one line describing this run to the summary table at `path`
 */
void write_summary(const std::string& path, const Config& config, const RunResult& result);

void print_summary(const Config& config, const RunResult& result);

} // namespace amg
