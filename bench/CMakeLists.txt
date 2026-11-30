file(GLOB AMG_BENCH_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp)

if(NOT AMG_BENCH_SOURCES)
    message(STATUS "no .cpp in bench/: 'amg_bench' not created")
    return()
endif()

add_executable(amg_bench ${AMG_BENCH_SOURCES})

target_link_libraries(amg_bench PRIVATE amg benchmark::benchmark_main)


