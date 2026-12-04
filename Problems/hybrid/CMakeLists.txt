GLOBALIZER_BENCHMARKS_define_problem(hybrid
    INCLUDE_DIRS
        ${CMAKE_SOURCE_DIR}/Problems/rosenbrock
        ${CMAKE_SOURCE_DIR}/third_party/GCGen/sample_src/GKLS
        ${CMAKE_SOURCE_DIR}/third_party/GCGen/src
)

if(TARGET hybrid)

    set(GCGEN_DIR ${CMAKE_SOURCE_DIR}/third_party/GCGen)

    if(NOT EXISTS ${GCGEN_DIR}/sample_src/GKLS/GKLSProblem.cpp)
        message(FATAL_ERROR
            "GCGen submodule not found. Run: git submodule update --init --recursive")
    endif()

    target_sources(hybrid PRIVATE
        ${GCGEN_DIR}/sample_src/GKLS/GKLSProblem.cpp
        ${GCGEN_DIR}/sample_src/GKLS/GKLSOption.cpp
        ${GCGEN_DIR}/sample_src/GKLS/gkls_random.cpp
        ${GCGEN_DIR}/src/IOptProblem.cpp
        ${GCGEN_DIR}/src/IGeneralOptProblem.cpp
        ${CMAKE_SOURCE_DIR}/Problems/rosenbrock/rosenbrock_function.cpp
    )

endif()