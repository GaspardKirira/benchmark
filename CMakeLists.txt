cmake_minimum_required(VERSION 3.20)
project(benchmark LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(benchmark INTERFACE)
add_library(benchmark::benchmark ALIAS benchmark)

target_include_directories(benchmark INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

if (MSVC)
  target_compile_options(benchmark INTERFACE /W4 /permissive-)
else()
  target_compile_options(benchmark INTERFACE -Wall -Wextra -Wpedantic)
endif()

include(CTest)
enable_testing()

add_executable(benchmark_basic_test tests/test_basic.cpp)
target_link_libraries(benchmark_basic_test PRIVATE benchmark::benchmark)
add_test(NAME benchmark.basic COMMAND benchmark_basic_test)
