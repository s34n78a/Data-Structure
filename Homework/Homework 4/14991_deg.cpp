#include <iostream>
#include <queue>
#include <vector>

int main() {
    int n, m;
    std::cin >> n >> m;

    std::vector<std::vector<int>> adj(n);
    
    for (int i = 0; i < m; i++)
    {
        int u, v;
        std::cin >> u >> v;

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    int s, t;
    std::cin >> s >> t;

    std::vector<int> distance(n, -1);
    std::queue<int> blmVisit;
    distance[s] = 0;
    blmVisit.push(s);
    
    while (!blmVisit.empty())
    {
        int v = blmVisit.front();
        blmVisit.pop();

        for (int i = 0; i < adj[v].size(); i++)
        {
            int neighbor = adj[v][i];
            if (distance[neighbor] == -1)
            {
                distance[neighbor] = distance[v] + 1;
                blmVisit.push(neighbor);
            }
        }
    }
    
    std::cout << distance[t] << '\n';
    
    return 0;
}