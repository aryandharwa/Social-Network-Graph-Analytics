#pragma once
#include <vector>
#include <string>
#include <unordered_map>
#include <cstdint>
#include <utility>

using Node = int;
struct Edge {
    Node to;
    double weight;    // e.g., latency or cost
    double capacity;  // e.g., bandwidth
    Edge(Node t=0, double w=0.0, double c=0.0): to(t), weight(w), capacity(c) {}
};

class Graph {
public:
    Graph(int n = 0);
    void add_edge(Node u, Node v, double weight=1.0, double capacity=1.0, bool undirected=true);
    int num_nodes() const;
    const std::vector<std::vector<Edge>>& adjacency() const;
    // load/save textual graph (simple edge list)
    void save_to_file(const std::string& path) const;
    static Graph load_from_file(const std::string& path);

private:
    int n_;
    std::vector<std::vector<Edge>> adj_;
};
