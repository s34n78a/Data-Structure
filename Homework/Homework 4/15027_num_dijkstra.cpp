#include <cstdint>
#include <functional>
#include <iostream>
#include <limits>
#include <queue>
#include <unordered_map>
#include <utility>

using Cost = std::uint64_t;
using Number = std::uint64_t;

int main() {
    Number start, target;
    std::cin >> start >> target;

    const Cost MAX_COST = std::numeric_limits<Cost>::max();
    std::unordered_map<Number, Cost> distance;
    std::priority_queue<
        std::pair<Cost, Number>,
        std::vector<std::pair<Cost, Number>>,
        std::greater<std::pair<Cost, Number>>
    > queue;

    distance[start] = 0;
    queue.push({0, start});

    while (!queue.empty()) {
        const auto [cost_so_far, x] = queue.top();
        queue.pop();

        if (distance[x] != cost_so_far) {
            continue;
        }

        if (x == target) {
            std::cout << cost_so_far << '\n';
            return 0;
        }

        const auto relax = [&](Number next, Cost operation_cost) {
            if (cost_so_far > MAX_COST - operation_cost) {
                return;
            }

            const Cost new_cost = cost_so_far + operation_cost;
            const auto it = distance.find(next);
            if (it == distance.end() || new_cost < it->second) {
                distance[next] = new_cost;
                queue.push({new_cost, next});
            }
        };

        // x -> x + 3, with cost x + 4.
        if (x <= MAX_COST - 4) {
            relax(x + 3, x + 4);
        }

        // x -> x - 5, allowed only when the result is non-negative.
        if (x >= 5 && x <= MAX_COST - 5) {
            relax(x - 5, x + 5);
        }

        // x -> 7x, with cost 2x.
        if (x <= MAX_COST / 7 && x <= MAX_COST / 2) {
            relax(x * 7, x * 2);
        }

        // x -> x / 2, allowed only for even x, with cost 3x.
        if (x % 2 == 0 && x <= MAX_COST / 3) {
            relax(x / 2, x * 3);
        }
    }

    return 0;
}
