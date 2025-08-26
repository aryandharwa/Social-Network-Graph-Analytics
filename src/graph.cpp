#include "graph.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>

Graph::Graph(int n): n_(n), adj_(n) {}

void Graph::add_edge(Node u, Node v, double weight, double capacity, bool undirected) {
    if (u < 0 || v < 0) throw std::out_of_range("node index negative");
    int maxidx = std::max(u, v);
    if (maxidx >= n_) {
        adj_.resize(maxidx+1);
        n_ = maxidx+1;
    }
    adj_[u].emplace_back(v, weight, capacity);
    if (undirected) adj_[v].emplace_back(u, weight, capacity);
}

int Graph::num_nodes() const { return n_; }
const std::vector<std::vector<Edge>>& Graph::adjacency() const { return adj_; }

void Graph::save_to_file(const std::string& path) const {
    std::ofstream ofs(path);
    ofs << n_ << "\n";
    for (Node u = 0; u < n_; ++u) {
        for (const auto &e : adj_[u]) {
            ofs << u << " " << e.to << " " << e.weight << " " << e.capacity << "\n";
        }
    }
}

Graph Graph::load_from_file(const std::string& path) {
    std::ifstream ifs(path);
    if (!ifs) throw std::runtime_error("cannot open file " + path);
    int n;
    ifs >> n;
    Graph G(n);
    int u,v; double w,c;
    while (ifs >> u >> v >> w >> c) {
        G.add_edge(u,v,w,c,false); // file likely contains each edge once
    }
    return G;
}
