#include <algorithm>
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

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
        std::vector<std::pair<int, std::size_t>> dfs;
        int components = 0;
        bool firstOutput = true;

        auto printVertex = [&](int vertex) {
            if (!firstOutput) std::cout << ' ';
            std::cout << vertex;
            firstOutput = false;
        };

        for (int root = 0; root < n; ++root) {
            if (visited[root]) continue;

            ++components;
            visited[root] = true;
            printVertex(root);
            dfs.push_back({root, 0});

            while (!dfs.empty()) {
                int vertex = dfs.back().first;
                std::size_t& next = dfs.back().second;

                if (next == adj[vertex].size()) {
                    dfs.pop_back();
                    continue;
                }

                int neighbor = adj[vertex][next++];
                if (visited[neighbor]) continue;

                visited[neighbor] = true;
                printVertex(neighbor);
                dfs.push_back({neighbor, 0});
            }
        }

        std::cout << '\n' << components << '\n';
    }
}
