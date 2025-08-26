#include "graph.hpp"
#include <vector>
#include <cmath>
#include <algorithm>

std::vector<double> pagerank(const Graph &G, double damping=0.85, int max_iter=100, double tol=1e-6) {
    int n = G.num_nodes();
    const auto &adj = G.adjacency();

    // build out-degree and adjacency list
    std::vector<int> outdeg(n,0);
    for (int u=0; u<n; ++u) outdeg[u] = adj[u].size();

    std::vector<double> rank(n, 1.0 / n), new_rank(n, 0.0);

    for (int it = 0; it < max_iter; ++it) {
        std::fill(new_rank.begin(), new_rank.end(), (1.0 - damping) / n);
        // distribute ranks
        for (int u = 0; u < n; ++u) {
            if (outdeg[u] == 0) continue;
            double share = damping * rank[u] / outdeg[u];
            for (const auto &e : adj[u]) {
                new_rank[e.to] += share;
            }
        }
        // handle sinks (nodes with zero outdeg) by distributing equally
        double sink_sum = 0.0;
        for (int u = 0; u < n; ++u) if (outdeg[u] == 0) sink_sum += rank[u];
        double add = damping * sink_sum / n;
        for (int i = 0; i < n; ++i) new_rank[i] += add;

        double diff = 0.0;
        for (int i = 0; i < n; ++i) diff += std::abs(new_rank[i] - rank[i]);
        rank.swap(new_rank);
        if (diff < tol) break;
    }
    return rank;
}
