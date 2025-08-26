#include "graph.hpp"
#include <iostream>
#include <random>
int main(int argc, char** argv) {
    int n = 1000;
    double p = 0.001;
    if (argc > 1) n = atoi(argv[1]);
    if (argc > 2) p = atof(argv[2]);

    std::mt19937_64 rng(std::random_device{}());
    std::uniform_real_distribution<double> prob(0.0,1.0);
    std::uniform_real_distribution<double> wdist(0.1, 10.0);
    std::uniform_real_distribution<double> cdist(1.0, 100.0);

    Graph G(n);
    for (int u=0; u<n; ++u) {
        for (int v=u+1; v<n; ++v) {
            if (prob(rng) < p) {
                G.add_edge(u,v, wdist(rng), cdist(rng), true);
            }
        }
    }
    std::string out = "generated_graph.edgelist";
    G.save_to_file(out);
    std::cout << "Saved " << out << " (n=" << n << ")\n";
    return 0;
}

