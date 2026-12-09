#include <iostream>
#include <queue>
#include <vector>

int main() {
    int n, m;
    std::cin >> n >> m;

    std::vector<std::vector<int>> adj(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    int s, t;
    std::cin >> s >> t;

    std::vector<int> distance(n, -1);
    std::queue<int> toVisit;
    distance[s] = 0;
    toVisit.push(s);

    while (!toVisit.empty()) {
        int user = toVisit.front();
        toVisit.pop();

        for (int neighbor : adj[user]) {
            if (distance[neighbor] == -1) {
                distance[neighbor] = distance[user] + 1;
                toVisit.push(neighbor);
            }
        }
    }

    std::cout << distance[t] << '\n';
    return 0;
}
