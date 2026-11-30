namespace amg {
    /**
     * @brief Mathematical definitions of the problem.
     * It includes the constants and the functions def (possibly through
     * lambdas) of the quantities involved: f, mu etc.
     *
     * It will be used by io module for input?
     */
    struct Problem;

    /**
     * @brief The grid information.
     * Could store the dimesion, the lattice spacing and other stuff that I
     * do not know ATM.
     */
    struct Grid;

    /**
     * @brief Store the configuration of the solving strategies.
     * For example parallel execution or serial.
     * TODO decide if this configuration should be placed outside this
     *   namespace since it represent a compilation config.
     * We might use concept to represent Serial or Parallel, in this way we can
     * conditionally use openmp:
     * ```
     * #pragma omp parallel ... if(E::Parallel)
     * ```
     */
    struct RunConfig;

    /**
     * @brief the result of our program!
     * It will be used by the io module for output
     */
    struct RunResult;
}
