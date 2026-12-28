# Пути - от папки задачи (CMAKE_SOURCE_DIR - корень внешней сборки, когда Problems - подпроект
# Globalizer или generativedesign). GCGen - подмодуль Problems, иначе - GCGen Globalizer.
set(HYBRID_GCGEN_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../third_party/GCGen")
if(NOT EXISTS "${HYBRID_GCGEN_DIR}/sample_src/GKLS/GKLSProblem.cpp")
    set(HYBRID_GCGEN_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../GCGen")
endif()
set(HYBRID_ROSENBROCK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../rosenbrock")

GLOBALIZER_BENCHMARKS_define_problem(hybrid
    INCLUDE_DIRS
        ${HYBRID_ROSENBROCK_DIR}
        ${HYBRID_GCGEN_DIR}/sample_src/GKLS
        ${HYBRID_GCGEN_DIR}/src
)

if(TARGET hybrid)

    if(NOT EXISTS ${HYBRID_GCGEN_DIR}/sample_src/GKLS/GKLSProblem.cpp)
        message(FATAL_ERROR
            "GCGen submodule not found. Run: git submodule update --init --recursive")
    endif()

    target_sources(hybrid PRIVATE
        ${HYBRID_GCGEN_DIR}/sample_src/GKLS/GKLSProblem.cpp
        ${HYBRID_GCGEN_DIR}/sample_src/GKLS/GKLSOption.cpp
        ${HYBRID_GCGEN_DIR}/sample_src/GKLS/gkls_random.cpp
        ${HYBRID_GCGEN_DIR}/src/IOptProblem.cpp
        ${HYBRID_GCGEN_DIR}/src/IGeneralOptProblem.cpp
        ${HYBRID_ROSENBROCK_DIR}/rosenbrock_function.cpp
    )

endif()
