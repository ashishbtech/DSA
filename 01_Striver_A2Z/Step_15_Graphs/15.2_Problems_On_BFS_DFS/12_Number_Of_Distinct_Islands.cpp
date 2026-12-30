#include <bits/stdc++.h>
using namespace std;

class Solution
{
private:
    void dfsCoords(int row, int col, int baseRow, int baseCol,
                   const vector<vector<int>> &grid, vector<vector<int>> &vis,
                   vector<pair<int, int>> &shape)
    {
        int n = grid.size();
        int m = grid[0].size();

        vis[row][col] = 1;
        shape.push_back({row - baseRow, col - baseCol});

        int dRow[] = {-1, 0, 1, 0};
        int dCol[] = {0, 1, 0, -1};

        for (int i = 0; i < 4; i++)
        {
            int nRow = row + dRow[i];
            int nCol = col + dCol[i];

            if (nRow >= 0 && nRow < n && nCol >= 0 && nCol < m &&
                !vis[nRow][nCol] && grid[nRow][nCol] == 1)
            {
                dfsCoords(nRow, nCol, baseRow, baseCol, grid, vis, shape);
            }
        }
    }

    void bfsCoords(int baseRow, int baseCol, const vector<vector<int>> &grid,
                   vector<vector<int>> &vis, vector<pair<int, int>> &shape)
    {
        int n = grid.size();
        int m = grid[0].size();
        queue<pair<int, int>> q;

        vis[baseRow][baseCol] = 1;
        q.push({baseRow, baseCol});

        int dRow[] = {-1, 0, 1, 0};
        int dCol[] = {0, 1, 0, -1};

        while (!q.empty())
        {
            auto [r, c] = q.front();
            q.pop();
            shape.push_back({r - baseRow, c - baseCol});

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
    }

    void dfsSignature(int row, int col, char moveChar,
                      const vector<vector<int>> &grid, vector<vector<int>> &vis,
                      string &path)
    {
        int n = grid.size();
        int m = grid[0].size();

        vis[row][col] = 1;
        path.push_back(moveChar);

        int dRow[] = {-1, 0, 1, 0};
        int dCol[] = {0, 1, 0, -1};
        char dirChar[] = {'U', 'R', 'D', 'L'};

        for (int i = 0; i < 4; i++)
        {
            int nRow = row + dRow[i];
            int nCol = col + dCol[i];

            if (nRow >= 0 && nRow < n && nCol >= 0 && nCol < m &&
                !vis[nRow][nCol] && grid[nRow][nCol] == 1)
            {
                dfsSignature(nRow, nCol, dirChar[i], grid, vis, path);
            }
        }

        path.push_back('B');
    }

public:
    // APPROACH 1: DFS with Normalized Relative Coordinates (Striver's Standard)
    // Time Complexity: O(N * M * log(N * M)) | Space Complexity: O(N * M)
    int countDistinctIslands(const vector<vector<int>> &grid)
    {
        int n = grid.size();
        int m = grid[0].size();
        vector<vector<int>> vis(n, vector<int>(m, 0));
        set<vector<pair<int, int>>> st;

        for (int r = 0; r < n; r++)
        {
            for (int c = 0; c < m; c++)
            {
                if (!vis[r][c] && grid[r][c] == 1)
                {
                    vector<pair<int, int>> shape;
                    dfsCoords(r, c, r, c, grid, vis, shape);
                    st.insert(shape);
                }
            }
        }

        return st.size();
    }

    // APPROACH 2: BFS with Normalized Relative Coordinates (Iterative)
    // Time Complexity: O(N * M * log(N * M)) | Space Complexity: O(N * M)
    int countDistinctIslandsBFS(const vector<vector<int>> &grid)
    {
        int n = grid.size();
        int m = grid[0].size();
        vector<vector<int>> vis(n, vector<int>(m, 0));
        set<vector<pair<int, int>>> st;

        for (int r = 0; r < n; r++)
        {
            for (int c = 0; c < m; c++)
            {
                if (!vis[r][c] && grid[r][c] == 1)
                {
                    vector<pair<int, int>> shape;
                    bfsCoords(r, c, grid, vis, shape);
                    st.insert(shape);
                }
            }
        }

        return st.size();
    }

    // APPROACH 3: Optimal Hashing (DFS Path Signature + unordered_set)
    // Time Complexity: O(N * M) average | Space Complexity: O(N * M)
    int countDistinctIslandsOptimal(const vector<vector<int>> &grid)
    {
        int n = grid.size();
        int m = grid[0].size();
        vector<vector<int>> vis(n, vector<int>(m, 0));
        unordered_set<string> st;

        for (int r = 0; r < n; r++)
        {
            for (int c = 0; c < m; c++)
            {
                if (!vis[r][c] && grid[r][c] == 1)
                {
                    string path;
                    dfsSignature(r, c, 'S', grid, vis, path);
                    st.insert(path);
                }
            }
        }

        return st.size();
    }
};

int main()
{
    Solution obj;

    vector<vector<int>> grid1 = {
        {1, 1, 0, 0, 0},
        {1, 1, 0, 0, 0},
        {0, 0, 0, 1, 1},
        {0, 0, 0, 1, 1}};

    cout << "Example 1 (DFS Coords):   " << obj.countDistinctIslands(grid1) << "\n";
    cout << "Example 1 (BFS Coords):   " << obj.countDistinctIslandsBFS(grid1) << "\n";
    cout << "Example 1 (DFS Path Sig): " << obj.countDistinctIslandsOptimal(grid1) << "\n";

    vector<vector<int>> grid2 = {
        {1, 1, 0, 1, 1},
        {1, 0, 0, 0, 0},
        {0, 0, 0, 0, 1},
        {1, 1, 0, 1, 1}};

    cout << "\nExample 2 (DFS Coords):   " << obj.countDistinctIslands(grid2) << "\n";
    cout << "Example 2 (BFS Coords):   " << obj.countDistinctIslandsBFS(grid2) << "\n";
    cout << "Example 2 (DFS Path Sig): " << obj.countDistinctIslandsOptimal(grid2) << "\n";

    return 0;
}