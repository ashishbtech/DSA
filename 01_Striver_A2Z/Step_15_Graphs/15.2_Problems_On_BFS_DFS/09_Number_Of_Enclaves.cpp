#include <bits/stdc++.h>
using namespace std;

class Solution
{
private:
    void dfs(int row, int col, const vector<vector<int>> &grid,
             vector<vector<int>> &vis, const int dRow[], const int dCol[])
    {
        int n = grid.size();
        int m = grid[0].size();
        vis[row][col] = 1;

        for (int i = 0; i < 4; i++)
        {
            int nRow = row + dRow[i];
            int nCol = col + dCol[i];

            if (nRow >= 0 && nRow < n && nCol >= 0 && nCol < m &&
                !vis[nRow][nCol] && grid[nRow][nCol] == 1)
            {
                dfs(nRow, nCol, grid, vis, dRow, dCol);
            }
        }
    }

public:
    // APPROACH 1: Boundary Multi-Source BFS (Striver's Standard)
    // Time Complexity: O(N * M) | Space Complexity: O(N * M)
    int numEnclaves(const vector<vector<int>> &grid)
    {
        int n = grid.size();
        int m = grid[0].size();

        vector<vector<int>> vis(n, vector<int>(m, 0));
        queue<pair<int, int>> q;

        for (int r = 0; r < n; r++)
        {
            for (int c = 0; c < m; c++)
            {
                if ((r == 0 || r == n - 1 || c == 0 || c == m - 1) &&
                    grid[r][c] == 1)
                {
                    vis[r][c] = 1;
                    q.push({r, c});
                }
            }
        }

        int dRow[] = {-1, 0, 1, 0};
        int dCol[] = {0, 1, 0, -1};

        while (!q.empty())
        {
            auto [r, c] = q.front();
            q.pop();

            for (int i = 0; i < 4; i++)
            {
                int nRow = r + dRow[i];
                int nCol = c + dCol[i];

                if (nRow >= 0 && nRow < n && nCol >= 0 && nCol < m &&
                    !vis[nRow][nCol] && grid[nRow][nCol] == 1)
                {
                    vis[nRow][nCol] = 1;
                    q.push({nRow, nCol});
                }
            }
        }

        int enclaves = 0;
        for (int r = 0; r < n; r++)
        {
            for (int c = 0; c < m; c++)
            {
                if (grid[r][c] == 1 && !vis[r][c])
                {
                    enclaves++;
                }
            }
        }

        return enclaves;
    }

    // APPROACH 2: Boundary DFS (Recursive Alternative)
    // Time Complexity: O(N * M) | Space Complexity: O(N * M)
    int numEnclavesDFS(const vector<vector<int>> &grid)
    {
        int n = grid.size();
        int m = grid[0].size();

        vector<vector<int>> vis(n, vector<int>(m, 0));
        int dRow[] = {-1, 0, 1, 0};
        int dCol[] = {0, 1, 0, -1};

        // First and last rows
        for (int c = 0; c < m; c++)
        {
            if (!vis[0][c] && grid[0][c] == 1)
            {
                dfs(0, c, grid, vis, dRow, dCol);
            }
            if (!vis[n - 1][c] && grid[n - 1][c] == 1)
            {
                dfs(n - 1, c, grid, vis, dRow, dCol);
            }
        }

        // First and last columns
        for (int r = 0; r < n; r++)
        {
            if (!vis[r][0] && grid[r][0] == 1)
            {
                dfs(r, 0, grid, vis, dRow, dCol);
            }
            if (!vis[r][m - 1] && grid[r][m - 1] == 1)
            {
                dfs(r, m - 1, grid, vis, dRow, dCol);
            }
        }

        int enclaves = 0;
        for (int r = 0; r < n; r++)
        {
            for (int c = 0; c < m; c++)
            {
                if (grid[r][c] == 1 && !vis[r][c])
                {
                    enclaves++;
                }
            }
        }

        return enclaves;
    }
};

int main()
{
    Solution obj;

    vector<vector<int>> grid1 = {
        {0, 0, 0, 0},
        {1, 0, 1, 0},
        {0, 1, 1, 0},
        {0, 0, 0, 0}};

    cout << "Example 1 (Multi-Source BFS): " << obj.numEnclaves(grid1) << "\n";
    cout << "Example 1 (Boundary DFS):     " << obj.numEnclavesDFS(grid1) << "\n";

    vector<vector<int>> grid2 = {
        {0, 1, 1, 0},
        {0, 0, 1, 0},
        {0, 0, 1, 0},
        {0, 0, 0, 0}};

    cout << "Example 2 (Multi-Source BFS): " << obj.numEnclaves(grid2) << "\n";

    return 0;
}