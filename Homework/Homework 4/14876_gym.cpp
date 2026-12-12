#include <iostream>
#include <vector>
#include <stack>

int main () {
    int m, n, p;
    std::cin >> m >> n >> p;

    std::vector<std::vector<int>> gym(m);

    for (int i = 0; i < n; i++)
    {
        int begin, end;
        std::cin >> begin >> end;
        gym[begin].push_back(end);
    }

    for (int i = 0; i < p; i++)
    {
        int start, target;
        std::cin >> start >> target;

        std::vector<bool> visited(m, false);
        std::stack<std::vector<int>> s;
        visited[start] = true;
        s.push({start, 0});
        bool found = false;

        while (!s.empty())
        {
            int cur = s.top()[0];
            int& next = s.top()[1];

            if (cur == target)
            {
                std::cout << "T\n";
                found = true;
                break;
            }

            if (next == gym[cur].size())
            {
                s.pop();
                continue;
            }
            
            int neighbor = gym[cur][next];
            next++;

            if (!visited[neighbor])
            {
                visited[neighbor] = true;
                s.push({neighbor, 0});
            }
        }
        if (!found) {
            std::cout << "F\n";
        }
    }
    

    return 0;
}