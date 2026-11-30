include(FetchContent)

function(add_dependencies app)
    FetchContent_Declare(
        Eigen3
        GIT_REPOSITORY https://gitlab.com/libeigen/eigen.git
        GIT_TAG 3.4.0
        GIT_SHALLOW TRUE
        FIND_PACKAGE_ARGS 3.4 CONFIG
    )

    FetchContent_MakeAvailable(Eigen3)

    find_package(OpenMP REQUIRED COMPONENTS CXX)

    target_link_library(app PRIVATE OpenMP::OpenMP_CXX PUBLIC Eigen3::Eigen)
endfunction()
