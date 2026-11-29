#include "amg/dense.hpp"

namespace amg {

DenseMatrix::DenseMatrix(Index rows, Index cols, Real value)
    : rows_(rows), cols_(cols), data_(static_cast<std::size_t>(rows) * cols, value) {}

DenseMatrix DenseMatrix::from_csr(const CsrMatrix& A) {
    // TODO
    return {};
}

Vector DenseMatrix::diagonal() const {
    // TODO
    return {};
}

DenseMatrix DenseMatrix::transpose() const {
    // TODO
    return {};
}

DenseMatrix multiply(const DenseMatrix& A, const DenseMatrix& B) {
    // TODO
    return {};
}

void matvec(const DenseMatrix& A, const Vector& x, Vector& y) {
    // TODO
}

} // namespace amg
