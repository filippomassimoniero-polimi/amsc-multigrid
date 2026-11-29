# Shorthand for the CMake commands

.PHONY: all build run debug serial format check-format docs clean

all: build

# Configure once, the first time (or after `make clean`)
build/CMakeCache.txt:
	cmake -B build

build: build/CMakeCache.txt
	cmake --build build -j

run: build
	./build/amg_solve

# Debug build with AddressSanitizer + UndefinedBehaviorSanitizer 
debug:
	cmake -B build-debug -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined"
	cmake --build build-debug -j

# Serial build, without OpenMP
serial:
	cmake -B build-serial -DCMAKE_DISABLE_FIND_PACKAGE_OpenMP=ON
	cmake --build build-serial -j

format check-format docs: build/CMakeCache.txt
	cmake --build build --target $@

clean:
	rm -rf build build-debug build-serial
