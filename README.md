## Requirements
- C++20 compiler
- CMake >= 3.25 and make
- OpenMP 
- clang-format 23.1.5 (optional: for formatting)
- Doxygen (optional: for the documentation)
- GoogleTest 
- Google Benchmark

## Build

CMake is the build system; the `Makefile` in the root only gives short names to its commands
(see the `Makefile` for the full `cmake` calls)

```sh
make            # configure (first time) + compile, Release, in build/
make debug      # Debug + AddressSanitizer/UBSan, in build-debug/ (index bugs in CSR code)
make clean      # delete all build folders
make test        # build + run the unit tests
make test-debug  # unit tests under ASan/UBSan
make bench       # Release build + run the benchmarks (ARGS="..." to pass flags)
```

## Run

```sh
make run                                # build + run
OMP_NUM_THREADS=4 ./build/amg_solve     # number of threads for the OpenMP version
```

TODO Settings and comparing results

## Tests and benchmarks

Every `.cpp` in `tests/` and `bench/` is picked up automatically: don't write a `main()` in them

Run only part of the test suite/bench suite:

```sh
ctest --test-dir build -R Alg                   # only tests whose name matches "Alg"
make bench ARGS="--benchmark_filter=Dot"        # only benchmarks whose name matches "Dot"
```

Save benchmark results to a file (JSON):

```sh
make bench ARGS="--benchmark_out=build-release/results.json --benchmark_out_format=json"
```

## Documentation

Generated with Doxygen from the comments into `docs/api/`:

```sh
make docs
```
Then open the file `docs/api/html/index.html`

## Formatting

C++ code is formatted with clang-format (style in `.clang-format`). Run `format`
before committing:

```sh
make format        # format all sources in place
make check-format  # fail if anything is not formatted
```

