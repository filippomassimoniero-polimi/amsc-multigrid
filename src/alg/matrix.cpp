#include <alg/matrix.hpp>
#include <stdexcept>
#include <string>

namespace alg {

namespace {

/// Signals a function that has not been implemented yet.
[[noreturn]] void not_implemented(char const* name) {
    throw std::logic_error(std::string("alg::Matrix: not implemented: ") + name);
}

} // namespace

/***** CONSTRUCTION *****/

Matrix Matrix::from_triplets(Index /*rows*/, Index /*cols*/, std::span<Triplet const> /*trips*/) {
    not_implemented("from_triplets");
}

Matrix Matrix::identity(Index /*size*/) {
    not_implemented("identity");
}

Matrix Matrix::zero(Index /*size*/) {
    not_implemented("zero(size)");
}

Matrix Matrix::zero(Index /*rows*/, Index /*cols*/) {
    not_implemented("zero(rows, cols)");
}

/***** ACCESSORS *****/

Index Matrix::nrows() const {
    not_implemented("nrows");
}

Index Matrix::ncols() const {
    not_implemented("ncols");
}

unsigned Matrix::non_zero() const {
    not_implemented("non_zero");
}

Real Matrix::operator()(Index const /*row*/, Index const /*col*/) const {
    not_implemented("operator() const");
}

Real& Matrix::operator()(Index const /*row*/, Index const /*col*/) {
    not_implemented("operator()");
}

/***** COMPOUND ASSIGNMENT *****/

Matrix& Matrix::operator+=(Matrix const& /*rhs*/) {
    not_implemented("operator+=");
}

Matrix& Matrix::operator-=(Matrix const& /*rhs*/) {
    not_implemented("operator-=");
}

Matrix& Matrix::operator*=(Matrix const& /*rhs*/) {
    not_implemented("operator*=(Matrix)");
}

Matrix& Matrix::operator*=(Real /*s*/) noexcept {
    // TODO: not implemented (noexcept: cannot throw, returns unchanged).
    return *this;
}

/***** ARITHMETIC OPERATORS *****/

Matrix operator*(Matrix const& /*lhs*/, Matrix const& /*rhs*/) {
    not_implemented("operator*(Matrix, Matrix)");
}

/***** UTILITIES *****/

Real Matrix::norm_frobenius() const noexcept {
    // TODO: not implemented (noexcept: cannot throw, returns 0).
    return Real{0};
}

Matrix Matrix::transpose() const {
    not_implemented("transpose");
}

} // namespace alg
