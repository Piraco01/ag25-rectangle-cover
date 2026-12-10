# Our own minimal build of the HiGHS 1.11.0 C++ library (static), written 2026-12-10.
# Source: PyPI highspy-1.11.0.tar.gz, sha256 771e58c076122d207ff1b19759c21d3227f0da5b80dfd89a4145681524969cef
# (matches PyPI's published hash), unpacked to ../src. Only the plain list of library sources is taken from HiGHS
# (src/cmake/sources.cmake: it only sets variables); HConfig.h is written here; no other HiGHS cmake code runs.
# Build: cmake -S build_script -B <dir> -G Ninja -DCMAKE_BUILD_TYPE=Release && cmake --build <dir> -j N
cmake_minimum_required(VERSION 3.15)
project(highs_static LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
set(HSRC ${CMAKE_CURRENT_SOURCE_DIR}/../src)
set(PROJECT_SOURCE_DIR ${HSRC})
set(HIGHS_BINARY_DIR ${CMAKE_CURRENT_BINARY_DIR})
include(${HSRC}/cmake/sources.cmake)
file(WRITE ${CMAKE_CURRENT_BINARY_DIR}/HConfig.h
"#ifndef HCONFIG_H_\n#define HCONFIG_H_\n#define FAST_BUILD\n#define CUPDLP_CPU\n#define CMAKE_BUILD_TYPE \"Release\"\n#define HIGHS_HAVE_MM_PAUSE\n#define HIGHS_HAVE_BUILTIN_CLZ\n#define HIGHS_GITHASH \"n/a\"\n#define HIGHS_VERSION_MAJOR 1\n#define HIGHS_VERSION_MINOR 11\n#define HIGHS_VERSION_PATCH 0\n#endif\n")
set(all_src)
foreach(f ${highs_sources} ${cupdlp_sources} ${ipx_sources} ${basiclu_sources})   # paths are relative to src/highs
  list(APPEND all_src ${HSRC}/highs/${f})
endforeach()
add_library(highs STATIC ${all_src})
target_include_directories(highs PUBLIC ${include_dirs})
target_compile_definitions(highs PUBLIC LIBHIGHS_STATIC_DEFINE)
target_compile_options(highs PRIVATE -O2 -w)
