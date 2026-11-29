# clang-format targets:
#   format        formats all C++ sources in place
#   check-format  fails if any C++ source is not formatted

set(AMG_CLANG_FORMAT_VERSION "23.1.5") 

find_program(CLANG_FORMAT_EXE NAMES clang-format)

if(NOT CLANG_FORMAT_EXE)
    message(STATUS "clang-format not found: 'format' and 'check-format' targets are not available")
    return()
endif()

execute_process(COMMAND ${CLANG_FORMAT_EXE} --version
                OUTPUT_VARIABLE _cf_version_output
                OUTPUT_STRIP_TRAILING_WHITESPACE)
string(REGEX MATCH "version ([0-9]+)" _cf_match "${_cf_version_output}")
set(_cf_major "${CMAKE_MATCH_1}")
string(REGEX MATCH "^[0-9]+" _cf_pinned_major "${AMG_CLANG_FORMAT_VERSION}")
if(NOT _cf_major STREQUAL _cf_pinned_major)
    message(WARNING "clang-format major version is '${_cf_major}', the project pins "
                    "${AMG_CLANG_FORMAT_VERSION}!")
endif()

file(GLOB_RECURSE AMG_FORMAT_FILES CONFIGURE_DEPENDS
     ${PROJECT_SOURCE_DIR}/include/*.hpp ${PROJECT_SOURCE_DIR}/include/*.cpp
     ${PROJECT_SOURCE_DIR}/src/*.hpp     ${PROJECT_SOURCE_DIR}/src/*.cpp
     ${PROJECT_SOURCE_DIR}/tests/*.hpp   ${PROJECT_SOURCE_DIR}/tests/*.cpp)

add_custom_target(format
    COMMAND ${CLANG_FORMAT_EXE} -i ${AMG_FORMAT_FILES}
    WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
    COMMENT "Formatting C++ sources with clang-format"
    VERBATIM)

add_custom_target(check-format
    COMMAND ${CLANG_FORMAT_EXE} --dry-run --Werror ${AMG_FORMAT_FILES}
    WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
    COMMENT "Checking C++ formatting with clang-format"
    VERBATIM)
