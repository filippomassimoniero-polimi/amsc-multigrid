#include <alg/matrix.hpp>
#include <gtest/gtest.h>
#include <stdexcept>
#include <utility>
#include <vector>

using alg::Index;
using alg::Matrix;
using alg::Real;

namespace {

using Dense = std::vector<std::vector<Real>>;

/// Builds a matrix from a dense row-major table, storing only non-zero entries.
Matrix from_dense(Dense const& d) {
    std::vector<Matrix::Triplet> trips;
    for (Index i = 0; i < d.size(); ++i) {
        for (Index j = 0; j < d[i].size(); ++j) {
            if (d[i][j] != Real{0}) {
                trips.push_back({i, j, d[i][j]});
            }
        }
    }
    auto const rows = static_cast<Index>(d.size());
    auto const cols = d.empty() ? Index{0} : static_cast<Index>(d.front().size());
    return Matrix::from_triplets(rows, cols, trips);
}

/// Checks dimensions and every entry of `m` against a dense table.
void expect_matrix_eq(Matrix const& m, Dense const& d) {
    ASSERT_EQ(m.nrows(), d.size());
    ASSERT_EQ(m.ncols(), d.empty() ? 0u : d.front().size());
    for (Index i = 0; i < m.nrows(); ++i) {
        for (Index j = 0; j < m.ncols(); ++j) {
            EXPECT_DOUBLE_EQ(m(i, j), d[i][j]) << "at (" << i << ", " << j << ")";
        }
    }
}

// The CSR example in include/alg/vector.hpp.
Dense const A = {
    {1, 2, 0},
    {3, 0, 1},
    {0, 2, 9},
};

} // namespace

/***** CONSTRUCTION *****/

TEST(MatrixConstruction, DefaultIsEmpty) {
    Matrix const m;
    EXPECT_EQ(m.nrows(), 0u);
    EXPECT_EQ(m.ncols(), 0u);
    EXPECT_EQ(m.non_zero(), 0u);
    EXPECT_DOUBLE_EQ(m.norm_frobenius(), 0.0);
}

TEST(MatrixConstruction, ZeroSquare) {
    Matrix const m = Matrix::zero(4);
    EXPECT_EQ(m.nrows(), 4u);
    EXPECT_EQ(m.ncols(), 4u);
    EXPECT_EQ(m.non_zero(), 0u);
    for (Index i = 0; i < 4; ++i) {
        for (Index j = 0; j < 4; ++j) {
            EXPECT_DOUBLE_EQ(m(i, j), 0.0);
        }
    }
}

TEST(MatrixConstruction, ZeroRectangular) {
    Matrix const m = Matrix::zero(2, 5);
    EXPECT_EQ(m.nrows(), 2u);
    EXPECT_EQ(m.ncols(), 5u);
    EXPECT_EQ(m.non_zero(), 0u);
    EXPECT_DOUBLE_EQ(m(1, 4), 0.0);
}

TEST(MatrixConstruction, Identity) {
    Matrix const m = Matrix::identity(3);
    EXPECT_EQ(m.non_zero(), 3u);
    expect_matrix_eq(m, {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}});
}

TEST(MatrixConstruction, IdentityOfSizeZero) {
    Matrix const m = Matrix::identity(0);
    EXPECT_EQ(m.nrows(), 0u);
    EXPECT_EQ(m.ncols(), 0u);
    EXPECT_EQ(m.non_zero(), 0u);
}

TEST(MatrixConstruction, FromTriplets) {
    Matrix const m = from_dense(A);
    EXPECT_EQ(m.non_zero(), 6u);
    expect_matrix_eq(m, A);
}

TEST(MatrixConstruction, FromTripletsAnyOrder) {
    std::vector<Matrix::Triplet> const trips = {
        {2, 2, 9}, {0, 1, 2}, {1, 2, 1}, {0, 0, 1}, {2, 1, 2}, {1, 0, 3},
    };
    Matrix const m = Matrix::from_triplets(3, 3, trips);
    EXPECT_EQ(m.non_zero(), 6u);
    expect_matrix_eq(m, A);
}

TEST(MatrixConstruction, FromTripletsSumsDuplicates) {
    std::vector<Matrix::Triplet> const trips = {{0, 0, 1}, {1, 1, 2}, {0, 0, 4}, {0, 0, -0.5}};
    Matrix const m = Matrix::from_triplets(2, 2, trips);
    EXPECT_EQ(m.non_zero(), 2u);
    expect_matrix_eq(m, {{4.5, 0}, {0, 2}});
}

// The size comes from the arguments, not from the entries.
TEST(MatrixConstruction, FromTripletsUsesGivenSize) {
    std::vector<Matrix::Triplet> const trips = {{1, 0, 7}};
    Matrix const m = Matrix::from_triplets(5, 3, trips);
    EXPECT_EQ(m.nrows(), 5u);
    EXPECT_EQ(m.ncols(), 3u);
    EXPECT_EQ(m.non_zero(), 1u);
    EXPECT_DOUBLE_EQ(m(1, 0), 7.0);
    EXPECT_DOUBLE_EQ(m(4, 2), 0.0);
}

TEST(MatrixConstruction, FromNoTripletsIsZero) {
    Matrix const m = Matrix::from_triplets(2, 3, {});
    EXPECT_EQ(m.nrows(), 2u);
    EXPECT_EQ(m.ncols(), 3u);
    EXPECT_EQ(m.non_zero(), 0u);
}

TEST(MatrixConstruction, FromTripletsOutOfRangeThrows) {
    std::vector<Matrix::Triplet> const bad_row = {{0, 0, 1}, {3, 0, 1}};
    std::vector<Matrix::Triplet> const bad_col = {{0, 3, 1}};
    EXPECT_THROW((void)Matrix::from_triplets(3, 3, bad_row), std::out_of_range);
    EXPECT_THROW((void)Matrix::from_triplets(3, 3, bad_col), std::out_of_range);
}

/***** VALUE SEMANTICS *****/

TEST(MatrixValue, CopyIsIndependent) {
    Matrix a = from_dense(A);
    Matrix const b = a;
    a(0, 0) = 100;
    EXPECT_DOUBLE_EQ(a(0, 0), 100.0);
    expect_matrix_eq(b, A);
}

TEST(MatrixValue, CopyAssignmentIsIndependent) {
    Matrix a = from_dense(A);
    Matrix b;
    b = a;
    a(2, 2) = -1;
    expect_matrix_eq(b, A);
}

TEST(MatrixValue, MoveKeepsContent) {
    Matrix a = from_dense(A);
    Matrix const b = std::move(a);
    expect_matrix_eq(b, A);
}

TEST(MatrixValue, MovedFromCanBeAssigned) {
    Matrix a = from_dense(A);
    Matrix const b = std::move(a);
    a = Matrix::identity(2);
    expect_matrix_eq(a, {{1, 0}, {0, 1}});
}

/***** ACCESSORS *****/

TEST(MatrixAccess, ReadOutsidePatternIsZero) {
    Matrix const m = from_dense(A);
    EXPECT_DOUBLE_EQ(m(0, 2), 0.0);
    EXPECT_DOUBLE_EQ(m(1, 1), 0.0);
    EXPECT_DOUBLE_EQ(m(2, 0), 0.0);
}

TEST(MatrixAccess, WriteInsidePattern) {
    Matrix m = from_dense(A);
    m(1, 2) = 42;
    EXPECT_DOUBLE_EQ(m(1, 2), 42.0);
    EXPECT_EQ(m.non_zero(), 6u);
}

TEST(MatrixAccess, WriteOutsidePatternThrows) {
    Matrix m = from_dense(A);
    EXPECT_THROW(m(0, 2) = 1, std::out_of_range);
    EXPECT_THROW(Matrix::zero(3)(1, 1), std::out_of_range);
}

/***** ADDITION AND SUBTRACTION *****/

TEST(MatrixAdd, CompoundAdd) {
    Matrix m = from_dense(A);
    m += Matrix::identity(3);
    expect_matrix_eq(m, {{2, 2, 0}, {3, 1, 1}, {0, 2, 10}});
}

TEST(MatrixAdd, CompoundSubtract) {
    Matrix m = from_dense(A);
    m -= Matrix::identity(3);
    expect_matrix_eq(m, {{0, 2, 0}, {3, -1, 1}, {0, 2, 8}});
}

TEST(MatrixAdd, BinaryAddReturnsSum) {
    Matrix const a = from_dense(A);
    Matrix const b = Matrix::identity(3);
    expect_matrix_eq(a + b, {{2, 2, 0}, {3, 1, 1}, {0, 2, 10}});
    // Operands are left untouched.
    expect_matrix_eq(a, A);
    expect_matrix_eq(b, {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}});
}

TEST(MatrixAdd, BinarySubtract) {
    Matrix const a = from_dense(A);
    expect_matrix_eq(a - Matrix::identity(3), {{0, 2, 0}, {3, -1, 1}, {0, 2, 8}});
}

TEST(MatrixAdd, AddZeroIsNeutral) {
    expect_matrix_eq(from_dense(A) + Matrix::zero(3), A);
}

TEST(MatrixAdd, SelfSubtractionIsZero) {
    Matrix const a = from_dense(A);
    Matrix const d = a - a;
    EXPECT_DOUBLE_EQ(d.norm_frobenius(), 0.0);
}

TEST(MatrixAdd, ChainedRvalues) {
    Matrix const a = from_dense(A);
    expect_matrix_eq(a + a + a, {{3, 6, 0}, {9, 0, 3}, {0, 6, 27}});
}

TEST(MatrixAdd, Negation) {
    expect_matrix_eq(-from_dense(A), {{-1, -2, 0}, {-3, 0, -1}, {0, -2, -9}});
}

TEST(MatrixAdd, DimensionMismatchThrows) {
    Matrix m = Matrix::zero(3);
    Matrix const r = Matrix::zero(3, 2);
    EXPECT_THROW(m += r, std::invalid_argument);
    EXPECT_THROW(m -= r, std::invalid_argument);
    EXPECT_THROW((void)(m + r), std::invalid_argument);
    EXPECT_THROW((void)(m - r), std::invalid_argument);
}

/***** SCALAR MULTIPLICATION *****/

TEST(MatrixScalar, CompoundScale) {
    Matrix m = from_dense(A);
    m *= 2;
    expect_matrix_eq(m, {{2, 4, 0}, {6, 0, 2}, {0, 4, 18}});
}

TEST(MatrixScalar, ScaleIsCommutative) {
    Matrix const a = from_dense(A);
    Dense const expected = {{0.5, 1, 0}, {1.5, 0, 0.5}, {0, 1, 4.5}};
    expect_matrix_eq(a * 0.5, expected);
    expect_matrix_eq(0.5 * a, expected);
}

TEST(MatrixScalar, ScaleByZeroGivesZeroValues) {
    Matrix const m = from_dense(A) * 0.0;
    EXPECT_EQ(m.nrows(), 3u);
    EXPECT_EQ(m.ncols(), 3u);
    EXPECT_DOUBLE_EQ(m.norm_frobenius(), 0.0);
}

/***** MATRIX PRODUCT *****/

TEST(MatrixProduct, Square) {
    Matrix const a = from_dense(A);
    // A * A computed by hand.
    expect_matrix_eq(a * a, {{7, 2, 2}, {3, 8, 9}, {6, 18, 83}});
}

TEST(MatrixProduct, Rectangular) {
    Matrix const l = from_dense({{1, 0, 2}, {0, 3, 1}});   // 2x3
    Matrix const r = from_dense({{1, 4}, {0, 1}, {5, 2}}); // 3x2
    expect_matrix_eq(l * r, {{11, 8}, {5, 5}});
    expect_matrix_eq(r * l, {{1, 12, 6}, {0, 3, 1}, {5, 6, 12}});
}

TEST(MatrixProduct, IdentityIsNeutral) {
    Matrix const a = from_dense(A);
    expect_matrix_eq(a * Matrix::identity(3), A);
    expect_matrix_eq(Matrix::identity(3) * a, A);
}

TEST(MatrixProduct, ZeroAnnihilates) {
    Matrix const p = from_dense(A) * Matrix::zero(3);
    EXPECT_EQ(p.nrows(), 3u);
    EXPECT_EQ(p.ncols(), 3u);
    EXPECT_DOUBLE_EQ(p.norm_frobenius(), 0.0);
}

TEST(MatrixProduct, NotCommutative) {
    Matrix const a = from_dense({{1, 1}, {0, 1}});
    Matrix const b = from_dense({{1, 0}, {1, 1}});
    expect_matrix_eq(a * b, {{2, 1}, {1, 1}});
    expect_matrix_eq(b * a, {{1, 1}, {1, 2}});
}

TEST(MatrixProduct, CompoundMatchesBinary) {
    Matrix const l = from_dense({{1, 0, 2}, {0, 3, 1}});
    Matrix const r = from_dense({{1, 4}, {0, 1}, {5, 2}});
    Matrix m = l;
    m *= r;
    expect_matrix_eq(m, {{11, 8}, {5, 5}});
}

TEST(MatrixProduct, SelfCompound) {
    Matrix m = from_dense(A);
    m *= m;
    expect_matrix_eq(m, {{7, 2, 2}, {3, 8, 9}, {6, 18, 83}});
}

TEST(MatrixProduct, DimensionMismatchThrows) {
    Matrix m = Matrix::zero(2, 3);
    Matrix const r = Matrix::zero(2, 3);
    EXPECT_THROW((void)(m * r), std::invalid_argument);
    EXPECT_THROW(m *= r, std::invalid_argument);
}

/***** UTILITIES *****/

TEST(MatrixUtilities, NormFrobenius) {
    // 1 + 4 + 9 + 1 + 4 + 81 = 100
    EXPECT_DOUBLE_EQ(from_dense(A).norm_frobenius(), 10.0);
    EXPECT_DOUBLE_EQ(Matrix::identity(4).norm_frobenius(), 2.0);
    EXPECT_DOUBLE_EQ(Matrix::zero(3, 7).norm_frobenius(), 0.0);
}

TEST(MatrixUtilities, NormFrobeniusIgnoresSign) {
    EXPECT_DOUBLE_EQ((-from_dense(A)).norm_frobenius(), 10.0);
}

TEST(MatrixUtilities, TransposeSquare) {
    expect_matrix_eq(from_dense(A).transpose(), {{1, 3, 0}, {2, 0, 2}, {0, 1, 9}});
}

TEST(MatrixUtilities, TransposeRectangular) {
    Matrix const t = from_dense({{1, 0, 2}, {0, 3, 1}}).transpose();
    expect_matrix_eq(t, {{1, 0}, {0, 3}, {2, 1}});
    EXPECT_EQ(t.non_zero(), 4u);
}

TEST(MatrixUtilities, TransposeTwiceIsIdentity) {
    expect_matrix_eq(from_dense(A).transpose().transpose(), A);
}

TEST(MatrixUtilities, TransposeOfProduct) {
    // (L R)^T == R^T L^T
    Matrix const l = from_dense({{1, 0, 2}, {0, 3, 1}});
    Matrix const r = from_dense({{1, 4}, {0, 1}, {5, 2}});
    expect_matrix_eq((l * r).transpose(), {{11, 5}, {8, 5}});
    expect_matrix_eq(r.transpose() * l.transpose(), {{11, 5}, {8, 5}});
}
