#include <bits/stdc++.h>
using namespace std;

class Solution
{
private:
    bool checkBFS(int start, const vector<vector<int>> &adj, vector<int> &color)
    {
        queue<int> q;
        color[start] = 0;
        q.push(start);

        while (!q.empty())
        {
            int node = q.front();
            q.pop();

            for (int neighbor : adj[node])
            {
                if (color[neighbor] == -1)
                {
                    color[neighbor] = 1 - color[node];
                    q.push(neighbor);
                }
                else if (color[neighbor] == color[node])
                {
                    return false;
                }
            }
        }

        return true;
    }

    bool checkDFS(int node, int col, const vector<vector<int>> &adj, vector<int> &color)
    {
        color[node] = col;

        for (int neighbor : adj[node])
        {
            if (color[neighbor] == -1)
            {
                if (!checkDFS(neighbor, 1 - col, adj, color))
                {
                    return false;
                }
            }
            else if (color[neighbor] == col)
            {
                return false;
            }
        }

        return true;
    }

public:
    // APPROACH 1: BFS 2-Coloring (Striver G-17)
    // Time Complexity: O(V + 2E) + O(V) | Space Complexity: O(V)
    bool isBipartiteBFS(int V, const vector<vector<int>> &adj)
    {
        vector<int> color(V, -1);

        for (int i = 0; i < V; i++)
        {
            if (color[i] == -1)
            {
                if (!checkBFS(i, adj, color))
                {
                    return false;
                }
            }
        }

        return true;
    }

    // APPROACH 2: DFS 2-Coloring (Striver G-18)
    // Time Complexity: O(V + 2E) + O(V) | Space Complexity: O(V)
    bool isBipartiteDFS(int V, const vector<vector<int>> &adj)
    {
        vector<int> color(V, -1);

        for (int i = 0; i < V; i++)
        {
            if (color[i] == -1)
            {
                if (!checkDFS(i, 0, adj, color))
                {
                    return false;
                }
            }
        }

        return true;
    }
};

void addUndirectedEdge(vector<vector<int>> &adj, int u, int v)
{
    adj[u].push_back(v);
    adj[v].push_back(u);
}

int main()
{
    Solution obj;

    int V1 = 4;
    vector<vector<int>> adj1(V1);
    addUndirectedEdge(adj1, 0, 1);
    addUndirectedEdge(adj1, 1, 2);
    addUndirectedEdge(adj1, 2, 3);
    addUndirectedEdge(adj1, 3, 0);

    cout << "Example 1 (Even Cycle - BFS):   " << (obj.isBipartiteBFS(V1, adj1) ? "True" : "False") << "\n";
    cout << "Example 1 (Even Cycle - DFS):   " << (obj.isBipartiteDFS(V1, adj1) ? "True" : "False") << "\n";

    int V2 = 4;
    vector<vector<int>> adj2(V2);
    addUndirectedEdge(adj2, 0, 1);
    addUndirectedEdge(adj2, 1, 2);
    addUndirectedEdge(adj2, 2, 0);
    addUndirectedEdge(adj2, 2, 3);

    cout << "\nExample 2 (Odd Cycle - BFS):    " << (obj.isBipartiteBFS(V2, adj2) ? "True" : "False") << "\n";
    cout << "Example 2 (Odd Cycle - DFS):    " << (obj.isBipartiteDFS(V2, adj2) ? "True" : "False") << "\n";

    int V3 = 5;
    vector<vector<int>> adj3(V3);
    addUndirectedEdge(adj3, 0, 1);
    addUndirectedEdge(adj3, 2, 3);
    addUndirectedEdge(adj3, 3, 4);
    addUndirectedEdge(adj3, 4, 2);

    cout << "\nExample 3 (Disconnected - BFS): " << (obj.isBipartiteBFS(V3, adj3) ? "True" : "False") << "\n";
    cout << "Example 3 (Disconnected - DFS): " << (obj.isBipartiteDFS(V3, adj3) ? "True" : "False") << "\n";

    return 0;
}