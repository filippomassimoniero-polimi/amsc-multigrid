#pragma once
/**
 * @file csr.hpp
 * @brief Sparse matrix in CSR (compressed sparse row) format
 */

#include "amg/matrix.hpp"
#include "amg/types.hpp"

#include <span>
#include <vector>

namespace amg {

struct Triplet {
    Index row, col;
    Real value;
};

class CsrMatrix {
  public:
    CsrMatrix() = default;

    /**
     * @brief Build from the three CSR arrays directly.
     */
    CsrMatrix(Index rows, Index cols, std::vector<Index> row_ptr, std::vector<Index> col_idx,
              std::vector<Real> values);

    /**
     * @brief Build from an unordered list of triplets
     */
    static CsrMatrix from_triplets(Index rows, Index cols, std::vector<Triplet> triplets);

    Index rows() const { return rows_; }
    Index cols() const { return cols_; }
    Index nnz() const { return static_cast<Index>(values_.size()); }

    const std::vector<Index>& row_ptr() const { return row_ptr_; }
    const std::vector<Index>& col_idx() const { return col_idx_; }
    const std::vector<Real>& values() const { return values_; }

    /**
     * @brief Writable view of the values: can edit the values, but can't change the size
     */
    std::span<Real> values() { return values_; }

    Real at(Index i, Index j) const;

    Vector diagonal() const;

    CsrMatrix transpose() const;

  private:
    Index rows_ = 0, cols_ = 0;
    std::vector<Index> row_ptr_{0};
    std::vector<Index> col_idx_;
    std::vector<Real> values_;
};

static_assert(Matrix<CsrMatrix>); // Check that CsrMatrix is a Matrix

CsrMatrix multiply(const CsrMatrix& A, const CsrMatrix& B);

} // namespace amg
