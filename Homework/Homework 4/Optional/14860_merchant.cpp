#include <iostream>
#include <vector>
#include <stack>

int main () {
    int m, n, p, q, c1, c2, t1, t2, d;
    std::cin >> m >> n >> p >> q;

    std::vector<std::vector<int>> country(m);
    std::vector<std::vector<int>> hostile(n);
    std::vector<std::vector<std::pair<int, int>>> path(m);

    for (int i = 0; i < m; i++)
    {
        std::cin >> c1 >> t1;
        country[c1].push_back(t1);
    }
    
    for (int i = 0; i < n; i++)
    {
        std::cin >> c1 >> c2;
        hostile[c1].push_back(c2);
    }

    for (int i = 0; i < p; i++)
    {
        std::cin >> t1 >> t2 >> d;

        path[t1].push_back(std::make_pair(t2, d));
        path[t2].push_back(std::make_pair(t1, d));
    }

    for (int i = 0; i < q; i++)
    {
        std::cin >> t1 >> t2;

        std::stack<int> s;
        s.push(t1);
    }

    return 0;
}