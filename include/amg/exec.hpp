#pragma once
/**
 * @file exec.hpp
 * @brief Execution policies: run a kernel/solver serially or with OpenMP.
 *
 * Code that can run in parallel is a template on a policy (Serial or OpenMP):
 *
 * To parallelize a loop, write it once and add the pragma, switched on/off by the policy
 * @code
 *   #pragma omp parallel for if(E::parallel)
 *   for (Index i = 0; i < n; ++i) { ... }
 * @endcode
 */

#include <concepts>

namespace amg {

struct Serial {
    static constexpr bool parallel = false;
};

struct OpenMP {
    static constexpr bool parallel = true;
};

template <class E>
concept ExecPolicy = requires {
    { E::parallel } -> std::convertible_to<bool>;
};

} // namespace amg
