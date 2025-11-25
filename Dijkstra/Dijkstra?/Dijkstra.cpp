#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>

using namespace std;

using ll = long long;
using Edge = pair<int, int>; // {neighbor, weight}

const ll INF = 1e18;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<Edge>> adj(n + 1);

    for (int i = 0; i < m; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].emplace_back(v, w);
        adj[v].emplace_back(u, w); // undirected graph
    }

    vector<ll> distance(n + 1, INF);
    vector<int> parent(n + 1, -1);
    vector<bool> visited(n + 1, false);

    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;

    distance[1] = 0;
    pq.push({0, 1});

    while (!pq.empty())
    {
        auto [currDist, u] = pq.top();
        pq.pop();

        if (visited[u])
            continue;
        visited[u] = true;

        if (u == n)
            break;

        for (auto &[v, weight] : adj[u])
        {
            if (!visited[v] && currDist + weight < distance[v])
            {
                distance[v] = currDist + weight;
                parent[v] = u;
                pq.push({distance[v], v});
            }
        }
    }

    if (distance[n] == INF)
    {
        cout << -1 << "\n";
    }
    else
    {
        vector<int> path;
        for (int v = n; v != -1; v = parent[v])
            path.push_back(v);
        reverse(path.begin(), path.end());

        for (size_t i = 0; i < path.size(); i++)
        {
            cout << path[i] << (i + 1 < path.size() ? " " : "\n");
        }
    }

    return 0;
}
