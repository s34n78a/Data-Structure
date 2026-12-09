#include <iostream>
#include <queue>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int test_cases;
    std::cin >> test_cases;

    while (test_cases--) {
        int island_count, bridge_count;
        std::cin >> island_count >> bridge_count;

        std::vector<std::vector<std::pair<int, int>>> bridges(island_count);
        for (int i = 0; i < bridge_count; ++i) {
            int from, to, cost;
            std::cin >> from >> to >> cost;
            bridges[from].emplace_back(cost, to);
            bridges[to].emplace_back(cost, from);
        }

        std::priority_queue<
            std::pair<int, int>,
            std::vector<std::pair<int, int>>,
            std::greater<std::pair<int, int>>
        > cheapest_bridges;
        std::vector<bool> visited(island_count, false);
        cheapest_bridges.emplace(0, 0);

        int islands_connected = 0;
        long long total_cost = 0;

        while (!cheapest_bridges.empty() && islands_connected < island_count) {
            const auto [cost, island] = cheapest_bridges.top();
            cheapest_bridges.pop();

            if (visited[island]) {
                continue;
            }

            visited[island] = true;
            ++islands_connected;
            total_cost += cost;

            for (const auto& [bridge_cost, neighbor] : bridges[island]) {
                if (!visited[neighbor]) {
                    cheapest_bridges.emplace(bridge_cost, neighbor);
                }
            }
        }

        if (islands_connected == island_count) {
            std::cout << total_cost << '\n';
        } else {
            std::cout << "IMPOSSIBLE\n";
        }
    }

    return 0;
}
