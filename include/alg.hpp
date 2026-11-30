
/**
 * @brief Algebra library
 */
#include <ranges>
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
    class Matrix {
        /* The matrix should be templated by run config?
         * In this way one can choose the parallelization for each matrix
         * object. It seems compliated and useless, but dunno...
         */

        Index nrows() const;
        Index ncols() const;

        Real& at(Index const row, Index const col);
        Real at(Index const row, Index const col) const;

        //operator+=();
        //operator+();
        //operator-();
        //operator*(vector);
        //operator==

        // TODO implement iterator pattern
        //Real operator[](Index const row, Index const col) const;

        unsigned non_zero() const;

        /***** static factories *****/
        struct Triplet {
            Index row, col;
            Real value;
        };
        //static Matrix from_triplets(std::ranges::iterator_t<Triplet> trips);
        //static Matrix identity(Index size);
        //static Matrix diag(Index size, Real value, offset); //see matlab
        //static Matrix tridiag(Index size, Real value);
    };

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
        virtual ~Solver() = 0;
    };

    /*************** Compositor leaf solvers ***************/
    class CGSolver: Solver {};
    class JSolver: Solver {};
    class GSSolver: Solver {};

    /*************** Compositor node solvers ***************/
    class TwoLevelSolver: Solver {};
}
