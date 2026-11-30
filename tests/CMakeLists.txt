include(GoogleTest)
if(NOT AMG_TEST_SOURCES)
    message(STATUS "no .cpp in tests/: 'amg_tests' not created")
    return()
endif()

file(GLOB AMG_TEST_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp)

add_executable(amg_tests ${AMG_TEST_SOURCES})
target_link_libraries(amg_tests PRIVATE amg GTest::gtest_main)

# Registers each TEST() with CTest, so `ctest` lists them one by one
gtest_discover_tests(amg_tests)


