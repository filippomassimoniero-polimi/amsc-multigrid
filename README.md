## Requirements
- C++20 compiler
- CMake >= 3.20 and make
- OpenMP 
- clang-format 23.1.5 (optional: for formatting)
- Doxygen (optional: for the documentation)

## Build

CMake is the build system; the `Makefile` in the root only gives short names to its commands
(see the `Makefile` for the full `cmake` calls)

```sh
make            # configure (first time) + compile, Release, in build/
make debug      # Debug + AddressSanitizer/UBSan, in build-debug/ (index bugs in CSR code)
make serial     # without OpenMP, in build-serial/
make clean      # delete all build folders
```

## Run

```sh
make run                                # build + run
OMP_NUM_THREADS=4 ./build/amg_solve     # number of threads for the OpenMP version
```

TODO Settings and comparing results



## Documentation

Generated with Doxygen from the comments into `docs/api/`:

```sh
make docs
```
Then open the file `docs/api/html/index.html`

## Formatting

C++ code is formatted with clang-format **23.1.5** (style in `.clang-format`). Run `format`
before committing:

```sh
make format        # format all sources in place
make check-format  # fail if anything is not formatted
```

