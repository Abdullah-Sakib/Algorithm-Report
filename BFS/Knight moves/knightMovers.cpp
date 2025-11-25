#include <iostream>
#include <queue>
#include <vector>
#include <string>
#include <cstring>

using namespace std;

struct Knight
{
    int row, col, steps;
};

int moveX[] = {2, 2, 1, 1, -1, -1, -2, -2};
int moveY[] = {1, -1, 2, -2, 2, -2, 1, -1};

bool isInsideBoard(int x, int y)
{
    return (x >= 0 && x < 8 && y >= 0 && y < 8);
}

int minKnightMoves(const string &src, const string &dest)
{
    if (src == dest)
        return 0;

    bool visited[8][8];
    memset(visited, false, sizeof(visited));

    int srcX = src[0] - 'a';
    int srcY = src[1] - '1';
    int destX = dest[0] - 'a';
    int destY = dest[1] - '1';

    queue<Knight> q;
    q.push({srcX, srcY, 0});
    visited[srcX][srcY] = true;

    while (!q.empty())
    {
        Knight k = q.front();
        q.pop();

        for (int i = 0; i < 8; i++)
        {
            int newRow = k.row + moveX[i];
            int newCol = k.col + moveY[i];

            if (isInsideBoard(newRow, newCol) && !visited[newRow][newCol])
            {
                if (newRow == destX && newCol == destY)
                {
                    return k.steps + 1;
                }
                visited[newRow][newCol] = true;
                q.push({newRow, newCol, k.steps + 1});
            }
        }
    }

    return -1; // Should never reach here for a standard chessboard
}

int main()
{
    string startPos, endPos;
    while (cin >> startPos >> endPos)
    {
        int movesRequired = minKnightMoves(startPos, endPos);
        cout << "To move from " << startPos << " to " << endPos
             << " requires " << movesRequired << " knight moves." << endl;
    }
    return 0;
}
