#include "amg/config.hpp"
#include "amg/driver.hpp"
#include "amg/exec.hpp"
#include "amg/io.hpp"
#include "amg/problem.hpp"
#include "amg/smoother.hpp"

#include <cmath>

using namespace amg;

// Settings for this run.
// TODO Read them from the command line (to decide how)
Config parse_args(int argc, char** argv) {
    Config config;
    config.nx = 64;
    config.ny = 64;
    config.exec = ExecKind::Serial;
    config.smoother = SmootherKind::Jacobi;
    config.solver.nu1 = 1;
    config.solver.nu2 = 1;
    config.solver.omega = 0.8;
    config.solver.tol = 1e-10;
    config.solver.maxit = 200;
    return config;
}

// The problem, hardcoded for now. Need to read from the command line
// We give the exact solution u to see if it works (it is optional)
// u = e^x e^{-2y}, f = -5 e^x e^{-2y}, g = u
Problem make_problem() {
    Problem p;
    p.name = "stanford";
    p.domain = Rect{0, 1, 0, 1};
    auto u = [](Real x, Real y) { return std::exp(x - 2.0 * y); };
    p.a = [](Real, Real) { return 1.0; };
    p.f = [u](Real x, Real y) { return -5.0 * u(x, y); };
    p.g = u;
    p.exact = u;
    return p;
}

int main(int argc, char** argv) {
    const Config config = parse_args(argc, argv);
    const Problem problem = make_problem();

    // TODO Pick the (execution policy, smoother) combination
    // hardcoded for now, need to be able to change it based on Config
    const RunResult result = run<Serial, JacobiSmoother<Serial>>(problem, config);

    // Output
    if (!config.out_solution.empty())
        write_solution(config.out_solution, result.grid, result.field);
    if (!config.out_history.empty())
        write_history(config.out_history, result.stats);
    if (!config.out_summary.empty())
        write_summary(config.out_summary, config, result);
    print_summary(config, result);

    // TODO: return 1 when the solver did not converge
    return 0;
}
