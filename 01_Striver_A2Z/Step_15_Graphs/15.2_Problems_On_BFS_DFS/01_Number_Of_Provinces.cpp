#include <bits/stdc++.h>
using namespace std;

class Solution
{
private:
    void dfsList(int node, const vector<vector<int>> &adj, vector<int> &vis)
    {
        vis[node] = 1;
        for (int neighbor : adj[node])
        {
            if (!vis[neighbor])
            {
                dfsList(neighbor, adj, vis);
            }
        }
    }

    void dfsMatrix(int node, const vector<vector<int>> &isConnected, vector<int> &vis)
    {
        vis[node] = 1;
        int n = isConnected.size();

        for (int neighbor = 0; neighbor < n; neighbor++)
        {
            if (isConnected[node][neighbor] == 1 && !vis[neighbor])
            {
                dfsMatrix(neighbor, isConnected, vis);
            }
        }
    }

    void bfsMatrix(int start, const vector<vector<int>> &isConnected, vector<int> &vis)
    {
        int n = isConnected.size();
        queue<int> q;

        vis[start] = 1;
        q.push(start);

        while (!q.empty())
        {
            int node = q.front();
            q.pop();

            for (int neighbor = 0; neighbor < n; neighbor++)
            {
                if (isConnected[node][neighbor] == 1 && !vis[neighbor])
                {
                    vis[neighbor] = 1;
                    q.push(neighbor);
                }
            }
        }
    }

public:
    // APPROACH 1: Convert Adjacency Matrix to Adjacency List + DFS
    // Time Complexity: O(V^2) | Space Complexity: O(V^2) worst case (dense graph)
    int findCircleNumAdjList(const vector<vector<int>> &isConnected)
    {
        int V = isConnected.size();
        vector<vector<int>> adj(V);

        for (int i = 0; i < V; i++)
        {
            for (int j = 0; j < V; j++)
            {
                if (isConnected[i][j] == 1 && i != j)
                {
                    adj[i].push_back(j);
                }
            }
        }

        vector<int> vis(V, 0);
        int provinces = 0;

        for (int i = 0; i < V; i++)
        {
            if (!vis[i])
            {
                provinces++;
                dfsList(i, adj, vis);
            }
        }

        return provinces;
    }

    // APPROACH 2: Optimal Direct Matrix DFS
    // Time Complexity: O(V^2) | Space Complexity: O(V)
    int findCircleNum(const vector<vector<int>> &isConnected)
    {
        int V = isConnected.size();
        vector<int> vis(V, 0);
        int provinces = 0;

        for (int i = 0; i < V; i++)
        {
            if (!vis[i])
            {
                provinces++;
                dfsMatrix(i, isConnected, vis);
            }
        }

        return provinces;
    }

    // APPROACH 3: Optimal Direct Matrix BFS (Iterative)
    // Time Complexity: O(V^2) | Space Complexity: O(V)
    int findCircleNumBFS(const vector<vector<int>> &isConnected)
    {
        int V = isConnected.size();
        vector<int> vis(V, 0);
        int provinces = 0;

        for (int i = 0; i < V; i++)
        {
            if (!vis[i])
            {
                provinces++;
                bfsMatrix(i, isConnected, vis);
            }
        }

        return provinces;
    }
};

int main()
{
    Solution obj;
    vector<vector<int>> isConnected1 = {
        {1, 1, 0},
        {1, 1, 0},
        {0, 0, 1}};

    cout << "Example 1 (Adj List DFS): " << obj.findCircleNumAdjList(isConnected1) << "\n";
    cout << "Example 1 (Matrix DFS):   " << obj.findCircleNum(isConnected1) << "\n";
    cout << "Example 1 (Matrix BFS):   " << obj.findCircleNumBFS(isConnected1) << "\n";
    vector<vector<int>> isConnected2 = {
        {1, 0, 0},
        {0, 1, 0},
        {0, 0, 1}};

    cout << "Example 2 (Matrix DFS):   " << obj.findCircleNum(isConnected2) << "\n";

    return 0;
}