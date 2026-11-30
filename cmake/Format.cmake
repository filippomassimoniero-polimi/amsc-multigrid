# clang-format targets:
#   format        formats all C++ sources in place
#   check-format  fails if any C++ source is not formatted

find_program(CLANG_FORMAT_EXE NAMES clang-format)

if(CLANG_FORMAT_EXE)
    file(
        GLOB_RECURSE AMG_FORMAT_FILES
        CONFIGURE_DEPENDS
        ${PROJECT_SOURCE_DIR}/include/*.hpp
        ${PROJECT_SOURCE_DIR}/include/*.cpp
        ${PROJECT_SOURCE_DIR}/src/*.hpp
        ${PROJECT_SOURCE_DIR}/src/*.cpp
        ${PROJECT_SOURCE_DIR}/tests/*.hpp
        ${PROJECT_SOURCE_DIR}/tests/*.cpp
        ${PROJECT_SOURCE_DIR}/bench/*.cpp
    )

    add_custom_target(
        format
        COMMAND ${CLANG_FORMAT_EXE} -i ${AMG_FORMAT_FILES}
        WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
        COMMENT "Formatting C++ sources with clang-format"
        VERBATIM
    )

    add_custom_target(
        check-format
        COMMAND ${CLANG_FORMAT_EXE} --dry-run --Werror ${AMG_FORMAT_FILES}
        WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
        COMMENT "Checking C++ formatting with clang-format"
        VERBATIM
    )

else()
    message(
        STATUS
        "clang-format not found: 'format' and 'check-format' targets are not available"
    )
endif()

option(ENABLE_CLANG_TIDY "Enable clang-tidy analysis" ON)

if(ENABLE_CLANG_TIDY)
    find_program(CLANG_TIDY_EXECUTABLE NAMES clang-tidy)
    if(CLANG_TIDY_EXECUTABLE)
        set(CMAKE_CXX_CLANG_TIDY "${CLANG_TIDY_EXECUTABLE}")
    endif()
endif()
