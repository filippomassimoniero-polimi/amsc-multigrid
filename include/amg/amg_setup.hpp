#pragma once
/**
 * @file amg_setup.hpp
 * @brief build the coarse level from the matrix A
 *
 * To move between the two levels the cycle we need
 *  - P  (interpolation): coarse vector -> fine vector
 *  - R  (restriction): fine vector -> coarse vector
 *  - Ac: the coarse version of A
 */

#include "amg/csr.hpp"
#include "amg/types.hpp"

#include <cstdint>
#include <vector>

namespace amg {

enum class Point : std::uint8_t {
    Undecided, // not assigned yet
    C,         // coarse point
    F          // fine point
};

using CFSplit = std::vector<Point>;

/**
 * @brief Strength-of-connection graph: pattern only (no values)
 * Row i lists S_i = the points j that strongly influence i.
 */
struct StrengthGraph {
    Index n = 0;                   // number of vertices (= rows of A)
    std::vector<Index> row_ptr{0}; // row i is col_idx[row_ptr[i] .. row_ptr[i+1])
    std::vector<Index> col_idx;    // strong neighbours
};

/**
 * @brief Strength of connection: which neighbours strongly influence each unknown
 *
 * @param A     fine matrix
 * @param theta threshold
 * @return the graph S, row i = S_i
 */
StrengthGraph strength(const CsrMatrix& A, Real theta);

/**
 * @brief Transposed strength graph
 *
 * Used by ruge_stuben_split for the measure of importance.
 *
 * @param S strength graph from strength()
 * @return S^T
 */
StrengthGraph transpose(const StrengthGraph& S);

/**
 * @brief Standard (Ruge-Stueben) coarsening: split the unknowns into C and F points.
 *
 * @param S strength graph
 * @return CFSplit one Point per unknown
 */
CFSplit ruge_stuben_split(const StrengthGraph& S);

/**
 * @brief Direct interpolation:
 *
 * @param A     fine matrix
 * @param split C/F split
 * @param S     strength graph
 * @return P matrix of size n_fine x n_coarse
 */
CsrMatrix direct_interpolation(const CsrMatrix& A, const CFSplit& split, const StrengthGraph& S);

/**
 * @brief Builds the coarse matrix Ac = R A P.
 *
 * @param R restriction, n_coarse x n_fine
 * @param A fine matrix, n_fine x n_fine
 * @param P interpolation, n_fine x n_coarse
 * @return Ac, of size n_coarse x n_coarse
 */
CsrMatrix galerkin(const CsrMatrix& R, const CsrMatrix& A, const CsrMatrix& P);

struct TwoLevelHierarchy {
    CsrMatrix P;   // interpolation (prolongation), n_fine x n_coarse
    CsrMatrix R;   // restriction = P^T, n_coarse x n_fine
    CsrMatrix Ac;  // coarse operator
    CFSplit split; // C/F split
};

/**
 * @brief Run the whole AMG setup for a two-level method (one fine and one coarse level).
 *
 * @param A     fine matrix (SPD)
 * @param theta strength threshold
 * @return P, R, Ac and the C/F split
 */
TwoLevelHierarchy build_two_level(const CsrMatrix& A, Real theta);

} // namespace amg
