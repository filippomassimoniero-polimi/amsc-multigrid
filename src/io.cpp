#include "amg/io.hpp"
#include <iostream>

namespace amg {

void write_solution(const std::string& path, const Grid& grid, const Vector& field) {
    // TODO
}

void write_history(const std::string& path, const SolveStats& stats) {
    // TODO
}

void write_summary(const std::string& path, const Config& config, const RunResult& result) {
    // TODO
}

void print_summary(const Config& config, const RunResult& result) {
    // TODO
    std::cout << "AMG run successfully" << std::endl;
}

} // namespace amg
