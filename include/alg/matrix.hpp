#pragma once

#include "common.hpp"
#include <vector>
/* TODO
 * Define kernel functions (like norm, matrix mul, dot etc) location.
 * - inside Matrix class?
 * - imperative style?
 */

namespace alg {
    /**
     * @brief Sparse matrix of Real values.
     *
     * Only the non-zero entries (the *sparsity pattern*) are stored.
     * Matrices are created through the static factory functions.
     *
     * Matrix is a regular value type: copies are independent, and two matrices
     * compare equal when they have the same dimensions and the same values.
     *
     * @warning A moved-from Matrix is in a valid but unspecified state:
     *          it may only be assigned to or destroyed.
     */
    class Matrix {

    public:
        /**
         * @brief A single `(row, col, value)` entry, used to build a matrix.
         */
        struct Triplet {
            Index row, col;
            Real value;
        };

        /** @name Construction
         *  @{
         */

        /// @brief Creates an empty 0x0 matrix.
        Matrix() = default;

        /* For now we use plain vectors to make use of move semantics,
         * but in future may be implemented a version with ranges or iterators.
         */

        /**
         * @brief Builds a matrix from a list of `(row, col, value)` triplets.
         *
         * @note If one want to build a large matrix whose values are far from
         *       the "right border", you probably would like to have rows and
         *       cols parameters, otherwise it would be necessary to implement
         *       a scan of triplets to determine the minimum matrix size.
         *
         * @param rows  Number of rows.
         * @param cols  Number of columns.
         * @param trips Entries, in any order. Duplicate `(row, col)` entries
         *              are summed.
         * @return The assembled matrix.
         * @throws std::out_of_range if a triplet lies outside `rows x cols`.
         */
        static Matrix from_triplets(std::vector<Triplet> const& trips);

        /**
         * @brief Builds the identity matrix (square).
         * @param size Number of rows and columns.
         * @return The `size x size` identity matrix.
         */
        static Matrix identity(Index size);

        /**
         * @brief Builds a square zero matrix.
         * @param size Number of rows and columns.
         * @return The `size x size` zero matrix.
         */
        static Matrix zero(Index size);

        /**
         * @brief Builds a zero matrix.
         * @param rows Number of rows.
         * @param cols Number of columns.
         * @return The `rows x cols` zero matrix.
         */
        static Matrix zero(Index rows, Index cols);

        /** @} */

        /** @name Accessors
         *  @{
         */

        /// @brief Number of rows.
        Index nrows() const;

        /// @brief Number of columns.
        Index ncols() const;

        /// @brief Number of entries in the sparsity pattern.
        unsigned non_zero() const;

        /**
         * @brief Reads an entry.
         *
         * @note In C++23 this can be translated into operator[]
         *
         * @param row Row index.
         * @param col Column index.
         * @return The value at `(row, col)`, 0 if it is outside the sparsity pattern.
         * @pre `row < nrows()` and `col < ncols()`.
         */
        Real operator()(Index const row, Index const col) const;

        /**
         * @brief Writable reference to an entry of the sparsity pattern.
         *
         * The sparsity pattern cannot be changed through this function:
         * to add entries, rebuild the matrix with from_triplets().
         *
         * @param row Row index.
         * @param col Column index.
         * @return Reference to the value at `(row, col)`.
         * @throws std::out_of_range if `(row, col)` is outside the sparsity pattern.
         */
        Real& operator()(Index const row, Index const col);

        /** @} */

        /** @name Compound assignment
         *  @{
         */

        /* operator+ is a non-member so both operands are treated symmetrically:
         * as a member, `a + b` becomes `a.operator+(b)`, and the left operand
         * (`this`) is never implicitly converted, so `m * 5` compiles but `5 * m`
         * doesn't. As a free function, either side can be converted.
         * `friend` grants access to private members.
         */

        /**
         * @brief Adds `rhs` to this matrix.
         * @throws std::invalid_argument if the dimensions differ.
         */
        Matrix& operator+=(Matrix const&);

        /**
         * @brief Subtracts `rhs` from this matrix.
         * @throws std::invalid_argument if the dimensions differ.
         */
        Matrix& operator-=(Matrix const&);

        /**
         * @brief Right-multiplies this matrix by `rhs`: `*this = *this * rhs`.
         * @throws std::invalid_argument if `ncols() != rhs.nrows()`.
         */
        Matrix& operator*=(Matrix const&);

        /// @brief Multiplies every entry by `s`.
        Matrix& operator*=(Real s) noexcept;

        /** @} */

        /** @name Arithmetic operators
         *  @{
         */

        /// @brief Matrix sum. @throws std::invalid_argument if dimensions differ.
        friend Matrix operator+(Matrix lhs, Matrix const& rhs)
        { lhs += rhs; return rhs; }

        /// @brief Matrix difference. @throws std::invalid_argument if dimensions differ.
        friend Matrix operator-(Matrix lhs, Matrix const& rhs)
        { lhs -= rhs; return lhs; };

        /// @brief Negation.
        friend Matrix operator-(Matrix m) noexcept
        { m *= Real{-1}; return m; }

        /**
         * @brief Matrix product. Not commutative: in general `A * B != B * A`.
         * @remark This operation differ from addition because of the possible
         *         different sizes of the output matrix.
         * @throws std::invalid_argument if `lhs.ncols() != rhs.nrows()`.
         */
        friend Matrix operator*(Matrix const&, Matrix const&);

        /// @brief Matrix times scalar.
        friend Matrix operator*(Matrix m, Real s) noexcept { m *= s; return m; }

        /// @brief Scalar times matrix.
        friend Matrix operator*(Real s, Matrix m) noexcept { m *= s; return m; }

        /** @} */

        /* TODO equality up to a tolerance */


        /// @brief Frobenius norm: square root of the sum of squared entries.
        Real norm_frobenius() const noexcept;
        /**
         * @brief Transposed matrix.
         * @return A new `ncols() x nrows()` matrix.
         */
        Matrix transpose() const;

    private:
        /*
         * Implementation notes
         * --------------------
         * Storage: CSR (compressed sparse row), see the data members below.
         *
         * Construction: non-trivial matrices are built only by the factories,
         * which validate their input and hand finished arrays to the private
         * constructor, so the invariants below cannot be violated from outside.
         * Copy, move and destruction are implicit (rule of zero).
         *
         * Moved-from state: rows_/cols_ keep their old values while the vectors
         * are emptied, hence the "assign or destroy only" rule in the public docs.
         *
         * Operators: compound assignments are members (they modify *this).
         * Binary operators are hidden friends built on them: both operands are
         * plain parameters, so neither side is privileged, and they are found
         * only via ADL. The left operand is taken by value: it is the copy that
         * gets modified and returned, and rvalues are moved in (a + b + c).
         * The sparse product cannot be computed in place, so operator*= on
         * matrices delegates to operator*.
         *
         * Element access: operator() binary-searches the column indices of the
         * row, O(log k) for k entries in that row. coeff_ref() refuses entries
         * outside the pattern because inserting into CSR costs O(nnz).
         *
         * Equality: coeff_ref() can store an explicit zero, so the arrays are
         * not guaranteed canonical and operator== cannot simply compare them;
         * it must treat stored zeros and missing entries as equal.
         *
         * norm2(): power iteration on A^T A.
         *
         * Parallelization: to be chosen per operation (e.g. an execution policy
         * argument) rather than by templating the type, so that matrices with
         * different policies remain the same type.
         */

        /**
         * @brief Takes ownership of already validated CSR arrays.
         *
         * Used only by the factories.
         *
         * @pre The arrays satisfy the class invariants.
         */
        Matrix(Index rows, Index cols,
               std::vector<Index> row_ptr,
               std::vector<Index> col_idx,
               std::vector<Real> values) noexcept
            : rows_(rows), cols_(cols),
              row_ptr_(std::move(row_ptr)),
              col_idx_(std::move(col_idx)),
              values_(std::move(values)) {}

        /**
         * @invariant `row_ptr_.size() == rows_ + 1`, `row_ptr_.front() == 0`,
         *            non-decreasing (all arrays empty for the default 0x0 matrix).
         * @invariant `col_idx_.size() == values_.size() == row_ptr_.back()`.
         * @invariant Column indices within each row are sorted, unique and `< cols_`.
         */
        Index rows_{0};              ///< Number of rows.
        Index cols_{0};              ///< Number of columns.
        std::vector<Index> row_ptr_{0};  ///< Offset of each row's first entry in col_idx_/values_.
        std::vector<Index> col_idx_{};  ///< Column index of each stored entry.
        std::vector<Real> values_{};    ///< Value of each stored entry.
    };
}
