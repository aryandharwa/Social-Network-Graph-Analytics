#include "graph.hpp"
#include <vector>
#include <queue>
#include <limits>

struct WidestPathResult {
    std::vector<double> capacity; // max-min capacity from source to node
    std::vector<int> parent;
};

WidestPathResult widest_path(const Graph &G, Node source) {
    int n = G.num_nodes();
    const auto &adj = G.adjacency();
    const double NEG_INF = -1.0;

    std::vector<double> cap(n, NEG_INF);
    std::vector<int> parent(n, -1);
    cap[source] = std::numeric_limits<double>::infinity();

    // max-heap on capacity
    using Item = std::pair<double, Node>; // (capacity, node)
    std::priority_queue<Item> pq;
    pq.push({cap[source], source});

    while (!pq.empty()) {
        auto [c,u] = pq.top(); pq.pop();
        if (c < cap[u]) continue;
        for (const auto &e : adj[u]) {
            Node v = e.to;
            double bottleneck = std::min(cap[u], e.capacity);
            if (bottleneck > cap[v]) {
                cap[v] = bottleneck;
                parent[v] = u;
                pq.push({cap[v], v});
            }
        }
    }
    return {cap, parent};
}
