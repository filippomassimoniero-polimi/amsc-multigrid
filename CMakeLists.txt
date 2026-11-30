cmake_minimum_required(VERSION 3.20)
project(amg LANGUAGES CXX)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")
include(Format)
include(Docs)
include(CompilerFlags)
include(Dependencies)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(
    amg
    STATIC
    src/csr.cpp
    src/dense.cpp
    src/assemble.cpp
    src/amg_setup.cpp
    src/io.cpp
)
target_include_directories(amg PUBLIC include)

add_executable(amg_solve src/main.cpp)
target_link_libraries(amg_solve PRIVATE amg)
