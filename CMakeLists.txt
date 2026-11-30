cmake_minimum_required(VERSION 3.25)
project(amg LANGUAGES CXX)


option(AMG_BUILD_TESTS "Build unit tests (GoogleTest)" ${PROJECT_IS_TOP_LEVEL})
option(AMG_BUILD_BENCH "Build benchmarks (Google Benchmark)" OFF)

list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")
include(CompilerFlags)
include(Dependencies)
include(Format)
include(Docs)

file(
    GLOB SOURCES
    CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_SOURCE_DIR}/include/*.hpp"
)
list(FILTER SOURCES EXCLUDE REGEX ".*/src/main\\.cpp$")
add_library(amg STATIC ${SOURCES})
set_target_properties(amg PROPERTIES LINKER_LANGUAGE CXX)
target_include_directories(amg PUBLIC include)

add_executable(amg_solve src/main.cpp)
target_link_libraries(amg_solve PRIVATE amg)
target_link_libraries(amg PUBLIC OpenMP::OpenMP_CXX)

if(AMG_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()

if(AMG_BUILD_BENCH)
  add_subdirectory(bench)
endif()