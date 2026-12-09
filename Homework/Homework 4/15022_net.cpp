#include <iostream>
#include <stack>
#include <vector>
#include <algorithm>

int main() {
    int m;
    std::cin >> m;

    for (int i = 0; i < m; i++)
    {
        int n, e;
        std::cin >> n >> e;

        std::vector<std::vector<int>> adj(n);
        std::vector<bool> visited(n, false);
        std::stack<std::pair<int, int>> s;
        int components = 0;
        bool first = true;

        for (int j = 0; j < e; j++)
        {
            int u, v;
            std::cin >> u >> v;

            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        for (int j = 0; j < n; j++)
        {
            std::sort(adj[j].begin(), adj[j].end());
        }

        for (int j = 0; j < n; j++)
        {
            if (!visited[j])
            {
                components++;  
                if (!first)
                {
                    std::cout << ' ';
                }
                first = false;
                std::cout << j;

                visited[j] = true;
                s.push({j,0});

                while (!s.empty())
                {
                    int v = s.top().first;
                    int& next = s.top().second;

                    if (next == adj[v].size())
                    {
                        s.pop();
                        continue;
                    }
                    
                    int neighbor = adj[v][next];
                    next++;

                    if (!visited[neighbor])
                    {
                        if (!first)
                        {
                            std::cout << ' ';
                        }
                        std::cout << neighbor;

                        visited[neighbor] = true;
                        s.push({neighbor, 0});
                    }
                }
            }
        }

        std::cout << '\n' << components << '\n';
    }

    return 0;
}