set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

add_compile_options(
    -Wall
    -Wextra
    -Wpedantic
    -Wno-unused-parameter # TODO: remove once everything is implemented
)

option(ENABLE_LTO "Enable Link Time Optimization in release builds" ON)
option(
    ENABLE_SANITIZERS
    "Enable all sanitizers supported by the compiler in debug build"
    OFF
)

if(ENABLE_LTO)
    include(CheckIPOSupported)
    check_ipo_supported(RESULT lto_supported OUTPUT lto_output)
    if(lto_supported)
        set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_RELEASE ON)
    else()
        message(STATUS "LTO not supported: ${lto_output}")
    endif()
endif()

if(ENABLE_SANITIZERS)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        add_compile_options(
            "$<$<CONFIG:Debug>:-fsanitize=address,undefined;-fno-omit-frame-pointer;-fno-sanitize-recover=all>"
        )
        if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
            # clang statically links both runtimes with a single flag; GCC needs per-runtime flags.
            add_link_options(
                "$<$<CONFIG:Debug>:-fsanitize=address,undefined;-static-libsan>"
            )
        else()
            add_link_options(
                "$<$<CONFIG:Debug>:-fsanitize=address,undefined;-static-libasan;-static-libubsan>"
            )
        endif()
    endif()
endif()
