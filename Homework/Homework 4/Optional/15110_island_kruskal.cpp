#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

struct Bridge {
    int from;
    int to;
    int cost;
};

class DisjointSet {
public:
    explicit DisjointSet(int size) : parent(size), component_size(size, 1) {
        std::iota(parent.begin(), parent.end(), 0);
    }

    int find(int island) {
        if (parent[island] != island) {
            parent[island] = find(parent[island]);
        }
        return parent[island];
    }

    bool unite(int first, int second) {
        first = find(first);
        second = find(second);
        if (first == second) {
            return false;
        }

        if (component_size[first] < component_size[second]) {
            std::swap(first, second);
        }
        parent[second] = first;
        component_size[first] += component_size[second];
        return true;
    }

private:
    std::vector<int> parent;
    std::vector<int> component_size;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int test_cases;
    std::cin >> test_cases;

    while (test_cases--) {
        int island_count, bridge_count;
        std::cin >> island_count >> bridge_count;

        std::vector<Bridge> bridges(bridge_count);
        for (Bridge& bridge : bridges) {
            std::cin >> bridge.from >> bridge.to >> bridge.cost;
        }

        std::sort(bridges.begin(), bridges.end(),
                  [](const Bridge& first, const Bridge& second) {
                      return first.cost < second.cost;
                  });

        DisjointSet sets(island_count);
        int bridges_used = 0;
        long long total_cost = 0;

        for (const Bridge& bridge : bridges) {
            if (sets.unite(bridge.from, bridge.to)) {
                total_cost += bridge.cost;
                ++bridges_used;
                if (bridges_used == island_count - 1) {
                    break;
                }
            }
        }

        if (bridges_used == island_count - 1) {
            std::cout << total_cost << '\n';
        } else {
            std::cout << "IMPOSSIBLE\n";
        }
    }

    return 0;
}
