#include "amg/amg_setup.hpp"

namespace amg {

StrengthGraph strength(const CsrMatrix& A, Real theta) {
    // TODO
    return {};
}

StrengthGraph transpose(const StrengthGraph& S) {
    // TODO
    return {};
}

CFSplit ruge_stuben_split(const StrengthGraph& S) {
    // TODO:
    return {};
}

CsrMatrix direct_interpolation(const CsrMatrix& A, const CFSplit& split, const StrengthGraph& S) {
    // TODO
    return {};
}

CsrMatrix galerkin(const CsrMatrix& R, const CsrMatrix& A, const CsrMatrix& P) {
    // TODO:
    return {};
}

TwoLevelHierarchy build_two_level(const CsrMatrix& A, Real theta) {
    // TODO
    return {};
}

} // namespace amg
