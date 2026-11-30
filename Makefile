# Shorthand for the CMake commands

.PHONY: all build run test bench debug test-debug format check-format docs clean

all: build

# Configure once, the first time (or after `make clean`)
build/CMakeCache.txt:
	cmake -B build -DAMG_BUILD_BENCH=ON

build-release/CMakeCache.txt:
	cmake -B build-release -DCMAKE_BUILD_TYPE=Release -DAMG_BUILD_TESTS=OFF -DAMG_BUILD_BENCH=ON

# Benchmarks only make sense optimized: use release and run the bench
bench: build-release/CMakeCache.txt
	cmake --build build-release -j --target amg_bench
	./build-release/bench/amg_bench $(ARGS)

build: build/CMakeCache.txt
	cmake --build build -j

run: build
	./build/amg_solve

test: build
	ctest --test-dir build --output-on-failure -j

debug:
	cmake -B build-debug -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -fno-omit-frame-pointer"
	cmake --build build-debug -j

test-debug: debug
	ctest --test-dir build-debug --output-on-failure -j

format check-format docs: build/CMakeCache.txt
	cmake --build build --target $@

clean:
	rm -rf build build-debug build-release docs/api
