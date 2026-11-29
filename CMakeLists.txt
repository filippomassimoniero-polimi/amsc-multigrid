cmake_minimum_required(VERSION 3.20)
project(amg LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# Library: useful for testing later
add_library(amg STATIC
  src/csr.cpp
  src/dense.cpp
  src/assemble.cpp
  src/amg_setup.cpp
  src/io.cpp
)
target_include_directories(amg PUBLIC include)
# -Wno-unused-parameter: the stubs ignore their arguments. TODO: remove once everything is implemented.
target_compile_options(amg PUBLIC -Wall -Wextra -Wno-unused-parameter)

# OpenMP:
find_package(OpenMP)
if(OpenMP_CXX_FOUND)
  target_link_libraries(amg PUBLIC OpenMP::OpenMP_CXX)
endif()

add_executable(amg_solve src/main.cpp)
target_link_libraries(amg_solve PRIVATE amg)

include(cmake/Format.cmake)
include(cmake/Docs.cmake)
