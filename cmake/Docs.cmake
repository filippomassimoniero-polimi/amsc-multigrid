# Doxygen documentation:
#   docs  generates HTML from the comments in include/ and src/ into docs/api/html (git-ignored)
# If doxygen is not installed, the target is skipped and the build still works.

find_package(Doxygen)
if(NOT DOXYGEN_FOUND)
    message(STATUS "doxygen not found: 'docs' target not available")
    return()
endif()

set(DOXYGEN_PROJECT_NAME amg)
set(DOXYGEN_EXTRACT_ALL YES)
set(DOXYGEN_JAVADOC_AUTOBRIEF YES)
set(DOXYGEN_USE_MDFILE_AS_MAINPAGE ${PROJECT_SOURCE_DIR}/README.md)
set(DOXYGEN_GENERATE_LATEX NO)
set(DOXYGEN_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/docs/api) # git-ignored

doxygen_add_docs(
    docs
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/src
    ${PROJECT_SOURCE_DIR}/README.md
    COMMENT "Generating documentation with Doxygen"
)
