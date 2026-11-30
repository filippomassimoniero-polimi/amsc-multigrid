#pragma once
#include "matrix.hpp"
#include "vector.hpp"

namespace alg {

    struct LinearSystem {
        Matrix const& A;
        Vector const& b;
    };

    struct SolveStats;
    struct Solver {
        /**
         * Use the current config of this solver to find x of the linear
         * system Ax = b
         */
        virtual SolveStats operator()(LinearSystem const& system, Vector &x) = 0;
        virtual ~Solver() = 0;
    };

    /*************** Compositor leaf solvers ***************/
    class CGSolver: Solver {};
    class JSolver: Solver {};
    class GSSolver: Solver {};

    /*************** Compositor node solvers ***************/
    class TwoLevelSolver: Solver {};
}
