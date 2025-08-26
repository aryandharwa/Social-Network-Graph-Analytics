#include "graph.hpp"
#include <iostream>
#include <chrono>
#include <random>
#include <algorithm>
#include <iomanip>

// forward declarations (implementations in other cpp files)
DijkstraResult dijkstra_shortest_path(const Graph &G, Node source);
WidestPathResult widest_path(const Graph &G, Node source);
std::vector<int> bfs(const Graph &G, Node start);
std::vector<int> dfs(const Graph &G, Node start);
std::vector<double> pagerank(const Graph &G, double damping, int max_iter, double tol);

using namespace std::chrono;

void demo_small_graph();
Graph generate_erdos_renyi(int n, double p, double max_weight=10.0, double max_capacity=100.0);

int main(int argc, char** argv) {
    std::cout << "Advanced Network Routing Optimizer — demo & benchmark\n";
    demo_small_graph();

    // benchmark on increasing sizes
    std::vector<int> sizes = {1000, 2000, 5000};
    for (int n : sizes) {
        std::cout << "\nBenchmark graph n=" << n << "\n";
        Graph G = generate_erdos_renyi(n, 0.0015); // sparse graph
        Node src = 0, tgt = n-1;

        auto t0 = high_resolution_clock::now();
        auto resD = dijkstra_shortest_path(G, src);
        auto t1 = high_resolution_clock::now();
        std::cout << "Dijkstra time: " << duration_cast<milliseconds>(t1-t0).count() << " ms\n";

        t0 = high_resolution_clock::now();
        auto resW = widest_path(G, src);
        t1 = high_resolution_clock::now();
        std::cout << "Widest-path time: " << duration_cast<milliseconds>(t1-t0).count() << " ms\n";

        t0 = high_resolution_clock::now();
        auto pr = pagerank(G, 0.85, 100, 1e-6);
        t1 = high_resolution_clock::now();
        std::cout << "PageRank time: " << duration_cast<milliseconds>(t1-t0).count() << " ms\n";

        // display sample outputs
        std::cout << "Shortest dist to target: " << resD.dist[tgt] << ", widest capacity to target: " << resW.capacity[tgt] << "\n";
    }
    return 0;
}

void demo_small_graph() {
    Graph G(6);
    G.add_edge(0,1,1.0,10.0);
    G.add_edge(0,2,5.0,30.0);
    G.add_edge(1,2,2.0,5.0);
    G.add_edge(1,3,1.0,20.0);
    G.add_edge(2,4,1.0,50.0);
    G.add_edge(3,4,2.0,10.0);
    G.add_edge(4,5,1.0,100.0);

    Node src = 0, dst = 5;
    auto dres = dijkstra_shortest_path(G, src);
    auto wres = widest_path(G, src);
    auto order = bfs(G, src);
    auto dorder = dfs(G, src);
    auto pr = pagerank(G, 0.85, 100, 1e-6);

    std::cout << "\nDemo on small graph:\n";
    std::cout << "BFS order:";
    for (auto v : order) std::cout << " " << v;
    std::cout << "\nDFS order:";
    for (auto v : dorder) std::cout << " " << v;
    std::cout << "\nShortest distance to dst: " << dres.dist[dst] << "\n";
    std::cout << "Widest path capacity to dst: " << wres.capacity[dst] << "\n";

    std::cout << "Top PageRank nodes:\n";
    int n = pr.size();
    std::vector<std::pair<double,int>> prp;
    for (int i=0;i<n;++i) prp.push_back({pr[i], i});
    std::sort(prp.begin(), prp.end(), std::greater<>());
    for (int i=0;i<std::min(5,n); ++i) {
        std::cout << std::fixed << std::setprecision(4) << prp[i].first << " (node " << prp[i].second << ")\n";
    }
}

Graph generate_erdos_renyi(int n, double p, double max_weight, double max_capacity) {
    Graph G(n);
    std::mt19937_64 rng(std::random_device{}());
    std::uniform_real_distribution<double> prob(0.0,1.0);
    std::uniform_real_distribution<double> wdist(0.1, max_weight);
    std::uniform_real_distribution<double> cdist(1.0, max_capacity);

    for (int u=0; u<n; ++u) {
        for (int v=u+1; v<n; ++v) {
            if (prob(rng) < p) {
                double w = wdist(rng);
                double c = cdist(rng);
                G.add_edge(u,v,w,c,true);
            }
        }
    }
    return G;
}
