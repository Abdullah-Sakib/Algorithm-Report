#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <cmath>

using namespace std;

const int INF = 1e9;

struct Edge
{
    int from, to, weight;
};

int main()
{
    int caseNumber = 1;
    int n;

    while (cin >> n)
    {
        vector<int> busyness(n + 1);
        for (int i = 1; i <= n; i++)
        {
            cin >> busyness[i];
        }

        int r;
        cin >> r;
        vector<Edge> edges(r);

        for (int i = 0; i < r; i++)
        {
            int u, v;
            cin >> u >> v;
            int w = pow(busyness[v] - busyness[u], 3);
            edges[i] = {u, v, w};
        }

        int q;
        cin >> q;
        vector<int> queries(q);
        for (int i = 0; i < q; i++)
        {
            cin >> queries[i];
        }

        vector<int> dist(n + 1, INF);
        dist[1] = 0;

        // Bellman-Ford relaxation
        for (int i = 1; i <= n - 1; i++)
        {
            for (auto &e : edges)
            {
                if (dist[e.from] != INF && dist[e.from] + e.weight < dist[e.to])
                {
                    dist[e.to] = dist[e.from] + e.weight;
                }
            }
        }

        // Detect negative cycles
        vector<bool> inNegCycle(n + 1, false);
        for (int i = 1; i <= n - 1; i++)
        {
            for (auto &e : edges)
            {
                if (dist[e.from] != INF && dist[e.from] + e.weight < dist[e.to])
                {
                    dist[e.to] = dist[e.from] + e.weight;
                    inNegCycle[e.to] = true;
                }
            }
        }

        // Propagate negative cycles
        vector<bool> visited(n + 1, false);
        for (int i = 1; i <= n; i++)
        {
            if (inNegCycle[i] && !visited[i])
            {
                queue<int> q;
                q.push(i);
                visited[i] = true;
                while (!q.empty())
                {
                    int u = q.front();
                    q.pop();
                    for (auto &e : edges)
                    {
                        if (e.from == u && !visited[e.to])
                        {
                            visited[e.to] = true;
                            inNegCycle[e.to] = true;
                            q.push(e.to);
                        }
                    }
                }
            }
        }

        cout << "Set #" << caseNumber++ << endl;
        for (int query : queries)
        {
            if (dist[query] < 3 || dist[query] == INF || inNegCycle[query])
            {
                cout << "?" << endl;
            }
            else
            {
                cout << dist[query] << endl;
            }
        }
    }

    return 0;
}
