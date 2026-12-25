#include <bits/stdc++.h>
using namespace std;

class Solution
{
private:
    vector<vector<int>> nearestTargetBFS(const vector<vector<int>> &grid, int target)
    {
        int n = grid.size();
        int m = grid[0].size();

        vector<vector<int>> vis(n, vector<int>(m, 0));
        vector<vector<int>> dist(n, vector<int>(m, 0));

        queue<pair<pair<int, int>, int>> q;

        for (int r = 0; r < n; r++)
        {
            for (int c = 0; c < m; c++)
            {
                if (grid[r][c] == target)
                {
                    q.push({{r, c}, 0});
                    vis[r][c] = 1;
                }
            }
        }

        int dRow[] = {-1, 0, 1, 0};
        int dCol[] = {0, 1, 0, -1};

        while (!q.empty())
        {
            int r = q.front().first.first;
            int c = q.front().first.second;
            int steps = q.front().second;
            q.pop();

            dist[r][c] = steps;

            for (int i = 0; i < 4; i++)
            {
                int nRow = r + dRow[i];
                int nCol = c + dCol[i];

                if (nRow >= 0 && nRow < n && nCol >= 0 && nCol < m && !vis[nRow][nCol])
                {
                    vis[nRow][nCol] = 1;
                    q.push({{nRow, nCol}, steps + 1});
                }
            }
        }

        return dist;
    }

public:
    // APPROACH 1: Brute Force (All-Pairs Manhattan Distance — Nearest 1)
    // Time Complexity: O((N * M)^2) | Space Complexity: O(N * M)
    vector<vector<int>> nearestBrute(const vector<vector<int>> &grid)
    {
        int n = grid.size();
        int m = grid[0].size();
        vector<pair<int, int>> ones;

        for (int r = 0; r < n; r++)
        {
            for (int c = 0; c < m; c++)
            {
                if (grid[r][c] == 1)
                {
                    ones.push_back({r, c});
                }
            }
        }

        vector<vector<int>> dist(n, vector<int>(m, 0));
        for (int r = 0; r < n; r++)
        {
            for (int c = 0; c < m; c++)
            {
                if (grid[r][c] == 0)
                {
                    int minDist = INT_MAX;
                    for (const auto &[r1, c1] : ones)
                    {
                        minDist = min(minDist, abs(r - r1) + abs(c - c1));
                    }
                    dist[r][c] = minDist;
                }
            }
        }

        return dist;
    }

    // APPROACH 2: Optimal Multi-Source BFS
    // Time Complexity: O(N * M) | Space Complexity: O(N * M)
    vector<vector<int>> nearest(const vector<vector<int>> &grid)
    {
        return nearestTargetBFS(grid, 1);
    }

    // APPROACH 2lc: Optimal Multi-Source BFS (Nearest 0)
    // Time Complexity: O(N * M) | Space Complexity: O(N * M)
    vector<vector<int>> updateMatrix(const vector<vector<int>> &mat)
    {
        return nearestTargetBFS(mat, 0);
    }
};

void printGrid(const vector<vector<int>> &grid)
{
    for (const auto &row : grid)
    {
        for (int val : row)
        {
            cout << val << " ";
        }
        cout << "\n";
    }
}

int main()
{
    Solution obj;

    vector<vector<int>> grid1 = {
        {0, 0, 0},
        {0, 1, 0},
        {1, 0, 1}};

    cout << "GfG Variant — Nearest 1 (Brute):\n";
    printGrid(obj.nearestBrute(grid1));
    cout << "\nGfG Variant — Nearest 1 (Optimal BFS):\n";
    printGrid(obj.nearest(grid1));

    vector<vector<int>> mat2 = {
        {0, 0, 0},
        {0, 1, 0},
        {1, 1, 1}};

    cout << "\nLeetCode 542 Variant — Nearest 0 (Optimal BFS):\n";
    printGrid(obj.updateMatrix(mat2));

    return 0;
}