# shipcalc: sample C project for the Parasoft C/C++test coverage demo.
#
# Normal build (no coverage):
#   cmake -S . -B build && cmake --build build
#
# Instrumented build for application coverage:
#   cmake -S . -B build -DCPPTEST_COVERAGE=ON -DCPPTEST_HOME=<cppptest install> \
#         [-DCPPTEST_COMPILER_ID=gcc_13-64]
#   cmake --build build
cmake_minimum_required(VERSION 3.16)
project(shipcalc C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# The Parasoft coverage extension must be included before any target is
# defined, so it can wrap the compiler and linker command lines.
# It is a no-op unless -DCPPTEST_COVERAGE=ON is passed to cmake.
include(cmake/cpptest-coverage.cmake)

add_executable(shipcalc
    src/main.c
    src/pricing.c
    src/parser.c
    src/batch.c
)

target_include_directories(shipcalc PRIVATE include)
target_compile_options(shipcalc PRIVATE -Wall -Wextra)

# Enable the full math behaviors if a port ever needs -lm; harmless here.
if(UNIX)
  target_link_libraries(shipcalc PRIVATE m)
endif()
