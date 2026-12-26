#include <bits/stdc++.h>
using namespace std;

class Solution
{
private:
    void dfs(int row, int col, const vector<vector<char>> &board,
             vector<vector<int>> &vis, const int dRow[], const int dCol[])
    {
        int n = board.size();
        int m = board[0].size();
        vis[row][col] = 1;

        for (int i = 0; i < 4; i++)
        {
            int nRow = row + dRow[i];
            int nCol = col + dCol[i];

            if (nRow >= 0 && nRow < n && nCol >= 0 && nCol < m &&
                !vis[nRow][nCol] && board[nRow][nCol] == 'O')
            {
                dfs(nRow, nCol, board, vis, dRow, dCol);
            }
        }
    }

public:
    // APPROACH 1: Boundary DFS (Striver's Standard)
    // Time Complexity: O(N * M) | Space Complexity: O(N * M)
    vector<vector<char>> solveDFS(const vector<vector<char>> &board)
    {
        int n = board.size();
        if (n == 0)
            return board;
        int m = board[0].size();

        vector<vector<int>> vis(n, vector<int>(m, 0));
        int dRow[] = {-1, 0, 1, 0};
        int dCol[] = {0, 1, 0, -1};

        // Traverse first and last rows
        for (int c = 0; c < m; c++)
        {
            if (!vis[0][c] && board[0][c] == 'O')
            {
                dfs(0, c, board, vis, dRow, dCol);
            }
            if (!vis[n - 1][c] && board[n - 1][c] == 'O')
            {
                dfs(n - 1, c, board, vis, dRow, dCol);
            }
        }

        // Traverse first and last columns
        for (int r = 0; r < n; r++)
        {
            if (!vis[r][0] && board[r][0] == 'O')
            {
                dfs(r, 0, board, vis, dRow, dCol);
            }
            if (!vis[r][m - 1] && board[r][m - 1] == 'O')
            {
                dfs(r, m - 1, board, vis, dRow, dCol);
            }
        }

        // Any unvisited 'O' is completely surrounded -> flip to 'X'
        vector<vector<char>> ans = board;
        for (int r = 0; r < n; r++)
        {
            for (int c = 0; c < m; c++)
            {
                if (!vis[r][c] && ans[r][c] == 'O')
                {
                    ans[r][c] = 'X';
                }
            }
        }

        return ans;
    }

    // APPROACH 2: Boundary Multi-Source BFS (Iterative — Stack-Overflow Safe)
    // Time Complexity: O(N * M) | Space Complexity: O(N * M)
    vector<vector<char>> solveBFS(const vector<vector<char>> &board)
    {
        int n = board.size();
        if (n == 0)
            return board;
        int m = board[0].size();

        vector<vector<int>> vis(n, vector<int>(m, 0));
        queue<pair<int, int>> q;

        // Seed all boundary 'O's into the queue
        for (int r = 0; r < n; r++)
        {
            for (int c = 0; c < m; c++)
            {
                if ((r == 0 || r == n - 1 || c == 0 || c == m - 1) &&
                    board[r][c] == 'O')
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
                    !vis[nRow][nCol] && board[nRow][nCol] == 'O')
                {
                    vis[nRow][nCol] = 1;
                    q.push({nRow, nCol});
                }
            }
        }

        vector<vector<char>> ans = board;
        for (int r = 0; r < n; r++)
        {
            for (int c = 0; c < m; c++)
            {
                if (!vis[r][c] && ans[r][c] == 'O')
                {
                    ans[r][c] = 'X';
                }
            }
        }

        return ans;
    }
};

void printBoard(const vector<vector<char>> &board)
{
    for (const auto &row : board)
    {
        for (char ch : row)
        {
            cout << ch << " ";
        }
        cout << "\n";
    }
}

int main()
{
    Solution obj;

    vector<vector<char>> board1 = {
        {'X', 'X', 'X', 'X'},
        {'X', 'O', 'O', 'X'},
        {'X', 'X', 'O', 'X'},
        {'X', 'O', 'X', 'X'}};

    cout << "Example 1 (Boundary DFS):\n";
    printBoard(obj.solveDFS(board1));
    cout << "\nExample 1 (Boundary BFS):\n";
    printBoard(obj.solveBFS(board1));

    vector<vector<char>> board2 = {
        {'X', 'O', 'X', 'X'},
        {'X', 'O', 'X', 'X'},
        {'X', 'X', 'O', 'X'},
        {'X', 'X', 'X', 'X'}};

    cout << "\nExample 2 (Connected to Boundary):\n";
    printBoard(obj.solveDFS(board2));

    return 0;
}