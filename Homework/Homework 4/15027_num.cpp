#include <iostream>
#include <vector>
#include <limits>
#include <functional>
#include <queue>
#include <unordered_map>
#include <cstdint>

using Cost = std::uint64_t;
using Num = std::uint64_t;

int main() {
    Num s, t;
    Cost MAX = std::numeric_limits<Cost>::max();
    std::unordered_map<Num, Cost> dist;
    std::vector<Num> found;
    std::priority_queue<
        std::pair<Cost, Num>,
        std::vector<std::pair<Cost, Num>>,
        std::greater<std::pair<Cost, Num>>
    > q;

    std::cin >> s >> t;
    dist[s] = 0;
    q.push({0, s});

    while (!q.empty())
    {
        auto [cost_sblm, x] = q.top();
        q.pop();

        auto relax = [&](Num next, Cost cost_potential){
            if (cost_sblm > MAX - cost_potential)
            {
                return;
            }

            Cost cost_baru = cost_sblm + cost_potential;
            auto iter = dist.find(next);

            if (iter == dist.end() || cost_baru < iter->second)
            {
                dist[next] = cost_baru;
                q.push({cost_baru, next});
            }
        };

        if (dist[x] != cost_sblm)
        {
            continue;
        }
        
        if (x == t)
        {
            std::cout << cost_sblm << '\n';
            return 0;
        }
        
        if (x <= MAX - 4)
        {
            relax(x + 3, x + 4);
        }
        
        if (x <= MAX - 5 && x >= 5)
        {
            relax(x - 5, x + 5);
        }

        if (x <= MAX / 7 && x <= MAX / 2)
        {
            relax(x * 7, x * 2);
        }

        if (x <= MAX / 3 && x%2 == 0)
        {
            relax(x / 2, x * 3);
        }
    }

    return 0;
}