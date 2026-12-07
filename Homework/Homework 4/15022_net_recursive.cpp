#include <algorithm>
#include <iostream>
#include <vector>

void dfs(int vertex, const std::vector<std::vector<int>>& adj,
         std::vector<bool>& visited, bool& firstOutput) {
    visited[vertex] = true;

    if (!firstOutput) std::cout << ' ';
    std::cout << vertex;
    firstOutput = false;

    for (int neighbor : adj[vertex]) {
        if (!visited[neighbor]) {
            dfs(neighbor, adj, visited, firstOutput);
        }
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int testCases;
    std::cin >> testCases;

    while (testCases--) {
        int n, e;
        std::cin >> n >> e;

        std::vector<std::vector<int>> adj(n);
        while (e--) {
            int u, v;
            std::cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        for (auto& neighbors : adj) {
            std::sort(neighbors.begin(), neighbors.end());
        }

        std::vector<bool> visited(n, false);
        int components = 0;
        bool firstOutput = true;

        for (int root = 0; root < n; ++root) {
            if (!visited[root]) {
                ++components;
                dfs(root, adj, visited, firstOutput);
            }
        }

        std::cout << '\n' << components << '\n';
    }
}
