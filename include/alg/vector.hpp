#pragma once

#include "matrix.hpp"

namespace alg {
    /* To be decided, on one hand one may use std::vector but
     * it have not algebra related method. With a custom vector
     * we may be able to make optimization when mult with matrices.
     */
    class Vector : public Matrix {};
}

/*
    CSR

    1 2 0
    3 0 1
    0 2 9

    0 2 4 6
    0 1 0 2 1 2
    1 2 3 1 2 9

    1
    0
    1

    0 1 1 2
    0 0
    1 1

    CSC
    1
    0
    1

    0 2
    0 2
    1 1


 */
