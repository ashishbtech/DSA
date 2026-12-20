#include <bits/stdc++.h>
using namespace std;

class Solution
{
private:
    void bfs4Dir(int startRow, int startCol, const vector<vector<char>> &grid,
                 vector<vector<int>> &vis)
    {
        int n = grid.size();
        int m = grid[0].size();
        queue<pair<int, int>> q;

        vis[startRow][startCol] = 1;
        q.push({startRow, startCol});

        int dRow[] = {-1, 0, 1, 0};
        int dCol[] = {0, 1, 0, -1};

        while (!q.empty())
        {
            auto [row, col] = q.front();
            q.pop();

            for (int i = 0; i < 4; i++)
            {
                int nRow = row + dRow[i];
                int nCol = col + dCol[i];

                if (nRow >= 0 && nRow < n && nCol >= 0 && nCol < m &&
                    grid[nRow][nCol] == '1' && !vis[nRow][nCol])
                {
                    vis[nRow][nCol] = 1;
                    q.push({nRow, nCol});
                }
            }
        }
    }

    void dfs4Dir(int row, int col, const vector<vector<char>> &grid,
                 vector<vector<int>> &vis)
    {
        int n = grid.size();
        int m = grid[0].size();
        vis[row][col] = 1;

        int dRow[] = {-1, 0, 1, 0};
        int dCol[] = {0, 1, 0, -1};

        for (int i = 0; i < 4; i++)
        {
            int nRow = row + dRow[i];
            int nCol = col + dCol[i];

            if (nRow >= 0 && nRow < n && nCol >= 0 && nCol < m &&
                grid[nRow][nCol] == '1' && !vis[nRow][nCol])
            {
                dfs4Dir(nRow, nCol, grid, vis);
            }
        }
    }

    void bfs8Dir(int startRow, int startCol, const vector<vector<char>> &grid,
                 vector<vector<int>> &vis)
    {
        int n = grid.size();
        int m = grid[0].size();
        queue<pair<int, int>> q;

        vis[startRow][startCol] = 1;
        q.push({startRow, startCol});

        while (!q.empty())
        {
            auto [row, col] = q.front();
            q.pop();

            for (int delRow = -1; delRow <= 1; delRow++)
            {
                for (int delCol = -1; delCol <= 1; delCol++)
                {
                    int nRow = row + delRow;
                    int nCol = col + delCol;

                    if (nRow >= 0 && nRow < n && nCol >= 0 && nCol < m &&
                        grid[nRow][nCol] == '1' && !vis[nRow][nCol])
                    {
                        vis[nRow][nCol] = 1;
                        q.push({nRow, nCol});
                    }
                }
            }
        }
    }

public:
    // APPROACH 1: Grid BFS — 4-Directional (LeetCode 200)
    // Time Complexity: O(N * M) | Space Complexity: O(N * M)
    int numIslandsBFS(const vector<vector<char>> &grid)
    {
        int n = grid.size();
        int m = grid[0].size();
        vector<vector<int>> vis(n, vector<int>(m, 0));
        int islands = 0;

        for (int r = 0; r < n; r++)
        {
            for (int c = 0; c < m; c++)
            {
                if (grid[r][c] == '1' && !vis[r][c])
                {
                    islands++;
                    bfs4Dir(r, c, grid, vis);
                }
            }
        }

        return islands;
    }

    // APPROACH 2: Grid DFS — 4-Directional (LeetCode 200)
    // Time Complexity: O(N * M) | Space Complexity: O(N * M)
    int numIslandsDFS(const vector<vector<char>> &grid)
    {
        int n = grid.size();
        int m = grid[0].size();
        vector<vector<int>> vis(n, vector<int>(m, 0));
        int islands = 0;

        for (int r = 0; r < n; r++)
        {
            for (int c = 0; c < m; c++)
            {
                if (grid[r][c] == '1' && !vis[r][c])
                {
                    islands++;
                    dfs4Dir(r, c, grid, vis);
                }
            }
        }

        return islands;
    }

    // GfG / STRIVER VARIANT: Grid BFS — 8-Directional (Includes Diagonals)
    // Time Complexity: O(N * M) | Space Complexity: O(N * M)
    int numIslands8Dir(const vector<vector<char>> &grid)
    {
        int n = grid.size();
        int m = grid[0].size();
        vector<vector<int>> vis(n, vector<int>(m, 0));
        int islands = 0;

        for (int r = 0; r < n; r++)
        {
            for (int c = 0; c < m; c++)
            {
                if (grid[r][c] == '1' && !vis[r][c])
                {
                    islands++;
                    bfs8Dir(r, c, grid, vis);
                }
            }
        }

        return islands;
    }
};

int main()
{
    Solution obj;

    vector<vector<char>> grid = {
        {'1', '1', '0', '0', '0'},
        {'1', '1', '0', '0', '0'},
        {'0', '0', '1', '0', '0'},
        {'0', '0', '0', '1', '1'}};

    cout << "Islands (4-Dir BFS - LeetCode): " << obj.numIslandsBFS(grid) << "\n";
    cout << "Islands (4-Dir DFS - LeetCode): " << obj.numIslandsDFS(grid) << "\n";

    cout << "Islands (8-Dir BFS - GfG):      " << obj.numIslands8Dir(grid) << "\n";

    return 0;
}