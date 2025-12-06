cmake_minimum_required(VERSION 3.10)
project(LatencyBenchmarks)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Optimize for performance
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -march=native")

# Order processor benchmark
add_executable(order_processor order_processor.cpp)
target_compile_options(order_processor PRIVATE -Wall -Wextra)

# Data structure benchmark
add_executable(data_structure_bench data_structure_bench.cpp)
target_compile_options(data_structure_bench PRIVATE -Wall -Wextra)

