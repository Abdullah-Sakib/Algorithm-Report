#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true)
    {
        int nodes;
        cin >> nodes;
        if (nodes == 0)
            break;

        int edges;
        cin >> edges;

        vector<vector<int>> adj(nodes);
        for (int i = 0; i < edges; i++)
        {
            int u, v;
            cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        vector<int> nodeColor(nodes, -1);
        queue<int> q;
        nodeColor[0] = 0;
        q.push(0);

        bool bipartite = true;

        while (!q.empty() && bipartite)
        {
            int u = q.front();
            q.pop();

            for (int v : adj[u])
            {
                if (nodeColor[v] == -1)
                {
                    nodeColor[v] = 1 - nodeColor[u];
                    q.push(v);
                }
                else if (nodeColor[v] == nodeColor[u])
                {
                    bipartite = false;
                    break;
                }
            }
        }

        cout << (bipartite ? "BICOLORABLE.\n" : "NOT BICOLORABLE.\n");
    }

    return 0;
}
