#pragma once
/**
 * @file kernels.hpp
 * @brief Vector and sparse-matrix kernels, templated on the execution policy (see exec.hpp).
 */

#include "amg/csr.hpp"
#include "amg/exec.hpp"
#include "amg/types.hpp"

namespace amg {

template <ExecPolicy E>
void spmv(const CsrMatrix& A, const Vector& x, Vector& y) {
    // TODO: implement
}

template <ExecPolicy E>
void residual(const CsrMatrix& A, const Vector& x, const Vector& b, Vector& r) {
    // TODO: implement
}

template <ExecPolicy E>
Real dot(const Vector& x, const Vector& y) {
    // TODO: implement
    return 0;
}

template <ExecPolicy E>
Real norm2(const Vector& x) {
    // TODO: implement
    return 0;
}

template <ExecPolicy E>
void axpy(Real a, const Vector& x, Vector& y) {
    // TODO: implement
}

template <ExecPolicy E>
void scale(Real a, Vector& x) {
    // TODO: implement
}

template <ExecPolicy E>
void fill(Vector& x, Real v) {
    // TODO: implement
}

template <ExecPolicy E>
void copy(const Vector& x, Vector& y) {
    // TODO: implement
}

} // namespace amg
