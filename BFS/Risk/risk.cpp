#include <iostream>
#include <vector>
#include <queue>
#include <sstream>
#include <string>
#include <cstring>

using namespace std;

const int MAX_NODES = 21;

vector<int> adjacency[MAX_NODES];
bool visited[MAX_NODES];
int distanceFromStart[MAX_NODES];

int bfs(int start, int end)
{
    if (start == end)
        return 0;

    memset(visited, false, sizeof(visited));
    memset(distanceFromStart, 0, sizeof(distanceFromStart));

    queue<int> q;
    q.push(start);
    visited[start] = true;
    distanceFromStart[start] = 0;

    while (!q.empty())
    {
        int current = q.front();
        q.pop();

        for (int neighbor : adjacency[current])
        {
            if (!visited[neighbor])
            {
                visited[neighbor] = true;
                distanceFromStart[neighbor] = distanceFromStart[current] + 1;

                if (neighbor == end)
                    return distanceFromStart[neighbor];

                q.push(neighbor);
            }
        }
    }

    return -1;
}

int main()
{
    int testCase = 1;
    string inputLine;

    while (true)
    {
        // Clear previous graph
        for (int i = 0; i < MAX_NODES; i++)
            adjacency[i].clear();

        // Build graph for 19 countries
        for (int country = 1; country <= 19; country++)
        {
            if (!getline(cin, inputLine))
                return 0;

            stringstream ss(inputLine);
            int connections;
            ss >> connections;

            for (int j = 0; j < connections; j++)
            {
                int neighbor;
                ss >> neighbor;
                adjacency[country].push_back(neighbor);
                adjacency[neighbor].push_back(country);
            }
        }

        int queries;
        if (!getline(cin, inputLine))
            return 0;
        stringstream ss(inputLine);
        ss >> queries;

        cout << "Test Set #" << testCase << endl;

        for (int i = 0; i < queries; i++)
        {
            if (!getline(cin, inputLine))
                return 0;
            stringstream query_ss(inputLine);
            int start, end;
            query_ss >> start >> end;

            int result = bfs(start, end);

            cout << (start < 10 ? " " : "") << start << " to "
                 << (end < 10 ? " " : "") << end << ": " << result << endl;
        }

        cout << endl;
        testCase++;

        // Skip empty lines
        while (getline(cin, inputLine) && inputLine.empty())
        {
        }
        if (!cin)
            break;

        // Put back non-empty line for next iteration
        if (!inputLine.empty())
        {
            for (int i = inputLine.size(); i >= 0; i--)
                cin.putback(inputLine[i]);
        }
    }

    return 0;
}
