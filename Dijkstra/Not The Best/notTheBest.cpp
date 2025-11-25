#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using namespace std;

using pii = pair<int, int>;

const int INF = INT_MAX;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    for (int testCase = 1; testCase <= T; testCase++)
    {
        int nodes, edges;
        cin >> nodes >> edges;

        vector<vector<pii>> adj(nodes + 1);

        for (int i = 0; i < edges; i++)
        {
            int u, v, w;
            cin >> u >> v >> w;
            adj[u].emplace_back(v, w);
            adj[v].emplace_back(u, w); // undirected
        }

        vector<int> firstDist(nodes + 1, INF);
        vector<int> secondDist(nodes + 1, INF);

        priority_queue<pii, vector<pii>, greater<pii>> pq;

        firstDist[1] = 0;
        pq.push({0, 1});

        while (!pq.empty())
        {
            int d = pq.top().first;
            int u = pq.top().second;
            pq.pop();

            if (d > secondDist[u])
                continue;

            for (auto &[v, w] : adj[u])
            {
                int newDist = d + w;

                if (newDist < firstDist[v])
                {
                    secondDist[v] = firstDist[v];
                    firstDist[v] = newDist;
                    pq.push({newDist, v});
                }
                else if (newDist > firstDist[v] && newDist < secondDist[v])
                {
                    secondDist[v] = newDist;
                    pq.push({newDist, v});
                }
            }
        }

        cout << "Case " << testCase << ": " << secondDist[nodes] << "\n";
    }

    return 0;
}
