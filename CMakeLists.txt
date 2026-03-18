cmake_minimum_required(VERSION 3.10)
project(SuRF_Benchmark)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3")

add_executable(run_benchmark src/run_benchmark.cpp)