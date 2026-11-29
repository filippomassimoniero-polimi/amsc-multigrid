#pragma once
/**
 * @file matrix.hpp
 *
 * Both DenseMatrix (dense.hpp) and CsrMatrix (csr.hpp) satisfy the Matrix concept. They are
 * otherwise independent classes (no common base class, no virtual functions). The concept lets us
 * write helpers once
 */

#include "amg/types.hpp"

#include <concepts>

namespace amg {

/**
 * @brief A matrix knows its size and can return entry (i, j) (0 for entries not stored).
 */
template <class M>
concept Matrix = requires(const M& m, Index i, Index j) {
    { m.rows() } -> std::convertible_to<Index>;
    { m.cols() } -> std::convertible_to<Index>;
    { m.at(i, j) } -> std::convertible_to<Real>;
};

template <Matrix M>
bool is_symmetric(const M& m, Real tol) {
    // TODO: implement
    return false;
}

/**
 * @brief Largest difference max_{i,j} |a(i,j) - b(i,j)|.
 */
template <Matrix A, Matrix B>
Real max_abs_diff(const A& a, const B& b) {
    // TODO: implement
    return 0;
}

} // namespace amg
