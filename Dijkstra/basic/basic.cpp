#include <bits/stdc++.h>
using namespace std;

const int MAX_NODES = 20;
vector<int> adj[MAX_NODES], weight[MAX_NODES];
int distanceFromSource[MAX_NODES], parentNode[MAX_NODES];

void dijkstra(int start, int n)
{
    priority_queue<pair<int, int>> pq; // { -distance, node }

    for (int i = 0; i < n; i++)
    {
        distanceFromSource[i] = INT_MAX;
        parentNode[i] = -1;
    }

    distanceFromSource[start] = 0;
    pq.push({0, start});

    while (!pq.empty())
    {
        int u = pq.top().second;
        pq.pop();

        for (size_t i = 0; i < adj[u].size(); i++)
        {
            int v = adj[u][i];
            int w = weight[u][i];

            if (distanceFromSource[u] + w < distanceFromSource[v])
            {
                distanceFromSource[v] = distanceFromSource[u] + w;
                parentNode[v] = u;
                pq.push({-distanceFromSource[v], v});
            }
        }
    }
}

int main()
{
    int n, m;
    cout << "Enter number of vertices and edges: ";
    cin >> n >> m;

    cout << "Enter each edge as (u v w):" << endl;
    for (int i = 0; i < m; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back(v);
        weight[u].push_back(w);
    }

    dijkstra(0, n);

    cout << "Shortest distances from node 0:" << endl;
    for (int i = 0; i < n; i++)
    {
        cout << distanceFromSource[i] << " ";
    }
    cout << endl;

    return 0;
}
