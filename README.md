# Advanced Network Routing Optimizer

## Build
Requires CMake and a C++17 toolchain.

mkdir build && cd build
cmake ..
make -j

Generates two binaries:
- network_optimizer (main demo + benchmarks)
- gen_graph (graph generator)

## Run demo
./network_optimizer

## Generate graph
./gen_graph 5000 0.001 > generated_graph.edgelist

## Design notes
- Dijkstra (src/dijkstra.cpp): classical shortest-path (minimize weight).
- Widest path (src/widest_path.cpp): modified Dijkstra for max-min capacity (use max-heap).
- BFS/DFS (src/traversal.cpp): adjacency search for community queries & reachability.
- PageRank (src/pagerank.cpp): power iteration for node centrality.
- Benchmarks in main.cpp produce wall-clock times for realistic synthetic graphs.

## Next improvements
- Replace adjacency vector with compressed sparse row (CSR) for memory/perf on huge graphs.
- Implement multi-threaded PageRank and parallel Dijkstra (per-source).
- Add unit tests and more sophisticated synthetic graph models (R-MAT, scale-free).
