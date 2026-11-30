
/**
 * @brief Algebra library
 */
namespace alg {
    /* It exists because index sizes might change */
    using Index = unsigned;
    using Real = double;

    /* To be decided, on one hand one may use std::vector but
     * it have not algebra related method. With a custom vector
     * we may be able to make optimization when mult with matrices.
     */
    class Vector {};
    /* Sparse matrix (probably will be implemented in csr format) */
    class Matrix {};

    /* TODO
     * Define kernel functions (like norm, matrix mul, dot etc) location.
     * - inside Matrix class?
     * - imperative style?
     */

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
    };

    /*************** Compositor leaf solvers ***************/
    class CGSolver: Solver {};
    class JSolver: Solver {};
    class GSSolver: Solver {};

    /*************** Compositor node solvers ***************/
    class TwoLevelSolver: Solver {};
}
