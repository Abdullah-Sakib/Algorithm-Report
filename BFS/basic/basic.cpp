#include <bits/stdc++.h>
using namespace std;

string nodeColor[10];
int distanceFromSource[10];
int parentNode[10];

void BFS(vector<int> adj[], int start, int n)
{
    for (int i = 0; i < n; i++)
    {
        nodeColor[i] = "white";
        distanceFromSource[i] = INT_MAX;
        parentNode[i] = -1;
    }

    queue<int> q;
    nodeColor[start] = "gray";
    distanceFromSource[start] = 0;
    q.push(start);

    while (!q.empty())
    {
        int u = q.front();
        q.pop();

        for (int v : adj[u])
        {
            if (nodeColor[v] == "white")
            {
                nodeColor[v] = "gray";
                distanceFromSource[v] = distanceFromSource[u] + 1;
                parentNode[v] = u;
                q.push(v);
            }
        }

        nodeColor[u] = "black";
    }
}

void printPath(int start, int end)
{
    if (end == -1)
        return;
    printPath(start, parentNode[end]);
    cout << end << " ";
}

int main()
{
    vector<int> graph[10];

    graph[0].push_back(1);
    graph[1].push_back(0);
    graph[1].push_back(2);
    graph[2].push_back(1);
    graph[2].push_back(3);
    graph[2].push_back(4);
    graph[3].push_back(2);
    graph[4].push_back(2);

    int n = 5; // total nodes
    BFS(graph, 0, n);

    cout << "Distance to node 3: " << distanceFromSource[3] << endl;
    cout << "Path from 0 to 3: ";
    printPath(0, 3);
    cout << endl;

    return 0;
}
