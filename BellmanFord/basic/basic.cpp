#include <bits/stdc++.h>
using namespace std;

void bellmanFord(vector<int> adj[], vector<int> weight[], int nodes, int start)
{
    vector<int> distance(nodes + 1, INT_MAX);
    vector<int> parent(nodes + 1, -1);

    distance[start] = 0;

    for (int k = 1; k <= nodes - 1; ++k)
    {
        for (int u = 1; u <= nodes; ++u)
        {
            for (size_t j = 0; j < adj[u].size(); ++j)
            {
                int v = adj[u][j];
                int w = weight[u][j];
                if (distance[u] != INT_MAX && distance[u] + w < distance[v])
                {
                    distance[v] = distance[u] + w;
                    parent[v] = u;
                }
            }
        }
    }

    cout << "Shortest distances from node " << start << ":\n";
    for (int i = 1; i <= nodes; ++i)
    {
        cout << distance[i] << " ";
    }
    cout << endl;
}

int main()
{
    int n, m;
    cout << "Number of nodes: ";
    cin >> n;

    vector<int> graph[n + 1], cost[n + 1];

    cout << "Number of edges: ";
    cin >> m;
    cout << "Enter each edge as (u v w):\n";
    for (int i = 0; i < m; ++i)
    {
        int u, v, w;
        cin >> u >> v >> w;
        graph[u].push_back(v);
        cost[u].push_back(w);
    }

    bellmanFord(graph, cost, n, 1);
    return 0;
}
