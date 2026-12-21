#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    // APPROACH 1: Brute Force (Minute-by-Minute Grid Simulation)
    // Time Complexity: O((N * M)^2) | Space Complexity: O(N * M) for non-mutating copy
    int orangesRottingBrute(const vector<vector<int>> &grid)
    {
        int n = grid.size();
        int m = grid[0].size();
        vector<vector<int>> sim = grid;

        int cntFresh = 0;
        for (int r = 0; r < n; r++)
        {
            for (int c = 0; c < m; c++)
            {
                if (sim[r][c] == 1)
                    cntFresh++;
            }
        }

        int dRow[] = {-1, 0, 1, 0};
        int dCol[] = {0, 1, 0, -1};
        int minutes = 0;

        while (cntFresh > 0)
        {
            bool changed = false;

            for (int r = 0; r < n; r++)
            {
                for (int c = 0; c < m; c++)
                {
                    if (sim[r][c] == 2)
                    {
                        for (int i = 0; i < 4; i++)
                        {
                            int nRow = r + dRow[i];
                            int nCol = c + dCol[i];

                            if (nRow >= 0 && nRow < n && nCol >= 0 && nCol < m &&
                                sim[nRow][nCol] == 1)
                            {
                                sim[nRow][nCol] = 3; // Mark as newly rotted this minute
                                cntFresh--;
                                changed = true;
                            }
                        }
                    }
                }
            }

            if (!changed)
                return -1;

            // Commit newly rotted oranges for the next minute
            for (int r = 0; r < n; r++)
            {
                for (int c = 0; c < m; c++)
                {
                    if (sim[r][c] == 3)
                        sim[r][c] = 2;
                }
            }

            minutes++;
        }

        return minutes;
    }

    // APPROACH 2: Optimal (Multi-Source BFS — Striver's Standard)
    // Time Complexity: O(N * M) | Space Complexity: O(N * M)
    int orangesRotting(const vector<vector<int>> &grid)
    {
        int n = grid.size();
        int m = grid[0].size();

        // Queue stores: {{row, col}, time}
        queue<pair<pair<int, int>, int>> q;
        vector<vector<int>> vis(n, vector<int>(m, 0));
        int cntFresh = 0;

        for (int r = 0; r < n; r++)
        {
            for (int c = 0; c < m; c++)
            {
                if (grid[r][c] == 2)
                {
                    q.push({{r, c}, 0});
                    vis[r][c] = 2;
                }
                else if (grid[r][c] == 1)
                {
                    cntFresh++;
                }
            }
        }

        int maxTime = 0;
        int cntRotted = 0;
        int dRow[] = {-1, 0, 1, 0};
        int dCol[] = {0, 1, 0, -1};

        while (!q.empty())
        {
            int r = q.front().first.first;
            int c = q.front().first.second;
            int t = q.front().second;
            q.pop();

            maxTime = max(maxTime, t);

            for (int i = 0; i < 4; i++)
            {
                int nRow = r + dRow[i];
                int nCol = c + dCol[i];

                if (nRow >= 0 && nRow < n && nCol >= 0 && nCol < m &&
                    vis[nRow][nCol] != 2 && grid[nRow][nCol] == 1)
                {
                    vis[nRow][nCol] = 2;
                    q.push({{nRow, nCol}, t + 1});
                    cntRotted++;
                }
            }
        }

        if (cntRotted != cntFresh)
            return -1;
        return maxTime;
    }
};

int main()
{
    Solution obj;
    // test case0-1
    vector<vector<int>> grid1 = {
        {2, 1, 1},
        {1, 1, 0},
        {0, 1, 1}};
    cout << "Example 1 (Brute):   " << obj.orangesRottingBrute(grid1) << "\n";
    cout << "Example 1 (Optimal): " << obj.orangesRotting(grid1) << "\n";
    // Expected: 4

    // test case
    vector<vector<int>> grid2 = {
        {2, 1, 1},
        {0, 1, 1},
        {1, 0, 1}};
    cout << "Example 2 (Optimal): " << obj.orangesRotting(grid2) << "\n";
    // Expected: -1

    vector<vector<int>> grid3 = {
        {0, 2}};
    cout << "Example 3 (Optimal): " << obj.orangesRotting(grid3) << "\n";
    // Expected: 0

    return 0;
}