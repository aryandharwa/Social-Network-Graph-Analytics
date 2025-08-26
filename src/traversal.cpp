#include "graph.hpp"
#include <vector>
#include <stack>
#include <queue>

std::vector<int> bfs(const Graph &G, Node start) {
    int n = G.num_nodes();
    std::vector<int> visited(n, 0), order;
    std::queue<Node> q;
    q.push(start); visited[start] = 1;
    while (!q.empty()) {
        Node u = q.front(); q.pop();
        order.push_back(u);
        for (const auto &e : G.adjacency()[u]) {
            if (!visited[e.to]) {
                visited[e.to] = 1;
                q.push(e.to);
            }
        }
    }
    return order;
}

std::vector<int> dfs(const Graph &G, Node start) {
    int n = G.num_nodes();
    std::vector<int> visited(n, 0), order;
    std::stack<Node> st;
    st.push(start);
    while (!st.empty()) {
        Node u = st.top(); st.pop();
        if (visited[u]) continue;
        visited[u] = 1;
        order.push_back(u);
        for (const auto &e : G.adjacency()[u]) {
            if (!visited[e.to]) st.push(e.to);
        }
    }
    return order;
}
