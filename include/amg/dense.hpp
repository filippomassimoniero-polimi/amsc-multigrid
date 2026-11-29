#pragma once
/**
 * @file dense.hpp
 * @brief Dense matrix, row-major. Serial reference implementation only.
 *
 * It exists only to test that sparse operations work.
 * Don't use this in the solver
 */

#include "amg/csr.hpp"
#include "amg/matrix.hpp"
#include "amg/types.hpp"

#include <vector>

namespace amg {

class DenseMatrix {
  public:
    DenseMatrix() = default;
    DenseMatrix(Index rows, Index cols, Real value = 0);

    /**
     * @brief Copy of a sparse matrix
     */
    static DenseMatrix from_csr(const CsrMatrix& A);

    Index rows() const { return rows_; }
    Index cols() const { return cols_; }

    Real at(Index i, Index j) const { return data_[i * cols_ + j]; }
    Real& operator()(Index i, Index j) { return data_[i * cols_ + j]; }
    Real operator()(Index i, Index j) const { return data_[i * cols_ + j]; }

    Vector diagonal() const;
    DenseMatrix transpose() const;

  private:
    Index rows_ = 0, cols_ = 0;
    std::vector<Real> data_;
};

static_assert(Matrix<DenseMatrix>); // Check that DenseMatrix is a Matrix

DenseMatrix multiply(const DenseMatrix& A, const DenseMatrix& B);

void matvec(const DenseMatrix& A, const Vector& x, Vector& y);

} // namespace amg
