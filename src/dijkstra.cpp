#include "graph.hpp"
#include <vector>
#include <queue>
#include <limits>
#include <tuple>

struct DijkstraResult {
    std::vector<double> dist;
    std::vector<int> parent;
};

DijkstraResult dijkstra_shortest_path(const Graph &G, Node source) {
    int n = G.num_nodes();
    const auto &adj = G.adjacency();
    const double INF = std::numeric_limits<double>::infinity();

    std::vector<double> dist(n, INF);
    std::vector<int> parent(n, -1);
    dist[source] = 0.0;

    using Item = std::pair<double, Node>; // (dist, node)
    std::priority_queue<Item, std::vector<Item>, std::greater<Item>> pq;
    pq.push({0.0, source});

    while (!pq.empty()) {
        auto [d,u] = pq.top(); pq.pop();
        if (d != dist[u]) continue;
        for (const auto &e : adj[u]) {
            Node v = e.to;
            double nd = d + e.weight;
            if (nd < dist[v]) {
                dist[v] = nd;
                parent[v] = u;
                pq.push({nd, v});
            }
        }
    }
    return {dist, parent};
}
