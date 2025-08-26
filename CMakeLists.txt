cmake_minimum_required(VERSION 3.10)
project(network_optimizer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(include)

add_executable(network_optimizer
    src/main.cpp
    src/graph.cpp
    src/dijkstra.cpp
    src/widest_path.cpp
    src/traversal.cpp
    src/pagerank.cpp
)

add_executable(gen_graph tools/generate_graph.cpp)
target_compile_options(network_optimizer PRIVATE -O3 -march=native)
target_compile_options(gen_graph PRIVATE -O3 -march=native)
