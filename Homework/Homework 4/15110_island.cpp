#include <iostream>
#include <vector>
#include <queue>
#include <stack>

int main() {
    int m, n, e, u, v, w;
    std::cin >> m;

    for (int i = 0; i < m; i++)
    {
        std::cin >> n >> e;

        std::vector<std::vector<std::pair<int, int>>> bridge(n);
        std::priority_queue<
            std::pair<int, int>, // (v,w)
            std::vector<std::pair<int, int>>, 
            std::greater<std::pair<int, int>>
        > cheapest_bridges;
        std::vector<bool> visited(n, false);
        
        cheapest_bridges.emplace(0, 0);
        int island_count = 0;
        long long total = 0;

        for (int i = 0; i < e; i++)
        {
            std::cin >> u >> v >> w;
            bridge[u].emplace_back(w, v);
            bridge[v].emplace_back(w, u);
        }
        
        while (!cheapest_bridges.empty() && island_count < n)
        {
            auto [cost, island] = cheapest_bridges.top();
            cheapest_bridges.pop();

            if (visited[island])
            {
                continue;
            }
            
            visited[island] = true;
            island_count++;
            total += cost;

            for (auto & [bridge_cost, neighbor] : bridge[island])
            {
                if (!visited[neighbor])
                {
                    cheapest_bridges.emplace(bridge_cost, neighbor);
                }
            }
        }

        if (island_count == n)
        {
            std::cout << total << '\n';
        }
        else
        {
            std::cout << "IMPOSSIBLE\n";
        }        
    }

    return 0;
}