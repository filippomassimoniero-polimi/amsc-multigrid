#include "amg/csr.hpp"

#include <utility>

namespace amg {

CsrMatrix::CsrMatrix(Index rows, Index cols, std::vector<Index> row_ptr, std::vector<Index> col_idx,
                     std::vector<Real> values)
    : rows_(rows), cols_(cols), row_ptr_(std::move(row_ptr)), col_idx_(std::move(col_idx)),
      values_(std::move(values)) {}

CsrMatrix CsrMatrix::from_triplets(Index rows, Index cols, std::vector<Triplet> triplets) {
    // TODO: implement
    return CsrMatrix(rows, cols, std::vector<Index>(rows + 1, 0), {}, {});
}

Real CsrMatrix::at(Index i, Index j) const {
    // TODO: implement
    return 0;
}

Vector CsrMatrix::diagonal() const {
    // TODO: implement
    return {};
}

CsrMatrix CsrMatrix::transpose() const {
    // TODO: implement
    return {};
}

CsrMatrix multiply(const CsrMatrix& A, const CsrMatrix& B) {
    // TODO: implement
    return {};
}

} // namespace amg
