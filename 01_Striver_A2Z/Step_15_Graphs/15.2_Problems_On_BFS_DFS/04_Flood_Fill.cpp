#include <bits/stdc++.h>
using namespace std;

class Solution
{
private:
    void dfs(int row, int col, vector<vector<int>> &ans,
             const vector<vector<int>> &image, int newColor, int iniColor)
    {
        ans[row][col] = newColor;
        int n = image.size();
        int m = image[0].size();

        int dRow[] = {-1, 0, 1, 0};
        int dCol[] = {0, 1, 0, -1};

        for (int i = 0; i < 4; i++)
        {
            int nRow = row + dRow[i];
            int nCol = col + dCol[i];

            if (nRow >= 0 && nRow < n && nCol >= 0 && nCol < m &&
                image[nRow][nCol] == iniColor && ans[nRow][nCol] != newColor)
            {
                dfs(nRow, nCol, ans, image, newColor, iniColor);
            }
        }
    }

public:
    // APPROACH 1: Recursive DFS
    // Time Complexity: O(N * M) | Space Complexity: O(N * M)
    vector<vector<int>> floodFill(const vector<vector<int>> &image, int sr, int sc, int newColor)
    {
        int iniColor = image[sr][sc];
        if (iniColor == newColor)
            return image;

        vector<vector<int>> ans = image;
        dfs(sr, sc, ans, image, newColor, iniColor);
        return ans;
    }

    // APPROACH 2: Iterative BFS
    // Time Complexity: O(N * M) | Space Complexity: O(N * M)
    vector<vector<int>> floodFillBFS(const vector<vector<int>> &image, int sr, int sc, int newColor)
    {
        int iniColor = image[sr][sc];
        if (iniColor == newColor)
            return image;

        int n = image.size();
        int m = image[0].size();
        vector<vector<int>> ans = image;
        queue<pair<int, int>> q;

        ans[sr][sc] = newColor;
        q.push({sr, sc});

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
                    image[nRow][nCol] == iniColor && ans[nRow][nCol] != newColor)
                {

                    ans[nRow][nCol] = newColor;
                    q.push({nRow, nCol});
                }
            }
        }

        return ans;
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

    vector<vector<int>> image1 = {
        {1, 1, 1},
        {1, 1, 0},
        {1, 0, 1}};

    cout << "Example 1 (DFS):\n";
    printGrid(obj.floodFill(image1, 1, 1, 2));
    cout << "\nExample 1 (BFS):\n";
    printGrid(obj.floodFillBFS(image1, 1, 1, 2));

    vector<vector<int>> image2 = {
        {0, 0, 0},
        {0, 0, 0}};

    cout << "\nExample 2 (Same color edge case):\n";
    printGrid(obj.floodFill(image2, 0, 0, 0));

    return 0;
}