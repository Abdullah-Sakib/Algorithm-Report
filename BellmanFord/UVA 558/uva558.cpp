#include <iostream>
#include <vector>
#include <climits>

using namespace std;

struct Edge
{
    int from, to, weight;
};

int main()
{
    int testCases;
    cin >> testCases;

    while (testCases--)
    {
        int nodes, edgesCount;
        cin >> nodes >> edgesCount;

        vector<Edge> edges(edgesCount);
        for (int i = 0; i < edgesCount; i++)
        {
            cin >> edges[i].from >> edges[i].to >> edges[i].weight;
        }

        vector<long long> distance(nodes, LLONG_MAX);
        distance[0] = 0;

        // Relax edges (Bellman-Ford)
        for (int i = 0; i < nodes - 1; i++)
        {
            for (auto &e : edges)
            {
                if (distance[e.from] != LLONG_MAX && distance[e.from] + e.weight < distance[e.to])
                {
                    distance[e.to] = distance[e.from] + e.weight;
                }
            }
        }

        // Check for negative cycles
        bool negativeCycle = false;
        for (auto &e : edges)
        {
            if (distance[e.from] != LLONG_MAX && distance[e.from] + e.weight < distance[e.to])
            {
                negativeCycle = true;
                break;
            }
        }

        cout << (negativeCycle ? "possible" : "not possible") << "\n";
    }

    return 0;
}
