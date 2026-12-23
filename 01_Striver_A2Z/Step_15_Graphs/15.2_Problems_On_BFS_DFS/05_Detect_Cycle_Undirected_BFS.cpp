#include <bits/stdc++.h>
using namespace std;

class Solution
{
private:
    bool detectCycleBFS(int src, const vector<vector<int>> &adj, vector<int> &vis)
    {
        vis[src] = 1;

        queue<pair<int, int>> q;
        q.push({src, -1});

        while (!q.empty())
        {
            auto [node, parent] = q.front();
            q.pop();

            for (int neighbor : adj[node])
            {
                if (!vis[neighbor])
                {
                    vis[neighbor] = 1;
                    q.push({neighbor, node});
                }
                else if (neighbor != parent)
                {

                    return true;
                }
            }
        }

        return false;
    }

    bool detectCycleParentArr(int src, const vector<vector<int>> &adj,
                              vector<int> &vis, vector<int> &parent)
    {
        vis[src] = 1;
        parent[src] = -1;
        queue<int> q;
        q.push(src);

        while (!q.empty())
        {
            int node = q.front();
            q.pop();

            for (int neighbor : adj[node])
            {
                if (!vis[neighbor])
                {
                    vis[neighbor] = 1;
                    parent[neighbor] = node;
                    q.push(neighbor);
                }
                else if (neighbor != parent[node])
                {
                    return true;
                }
            }
        }

        return false;
    }

public:
    // APPROACH 1: BFS with {node, parent} Pair (Striver's Standard)
    // Time Complexity: O(V + 2E) + O(V) | Space Complexity: O(V)
    bool isCycle(int V, const vector<vector<int>> &adj)
    {
        vector<int> vis(V, 0);

        for (int i = 0; i < V; i++)
        {
            if (!vis[i])
            {
                if (detectCycleBFS(i, adj, vis))
                {
                    return true;
                }
            }
        }

        return false;
    }

    // APPROACH 2: BFS with Separate Parent Array
    // Time Complexity: O(V + 2E) + O(V) | Space Complexity: O(V)
    bool isCycleParentArray(int V, const vector<vector<int>> &adj)
    {
        vector<int> vis(V, 0);
        vector<int> parent(V, -1);

        for (int i = 0; i < V; i++)
        {
            if (!vis[i])
            {
                if (detectCycleParentArr(i, adj, vis, parent))
                {
                    return true;
                }
            }
        }

        return false;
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

    int V1 = 7;
    vector<vector<int>> adj1(V1);
    addUndirectedEdge(adj1, 0, 1);
    addUndirectedEdge(adj1, 0, 2);
    addUndirectedEdge(adj1, 1, 4);
    addUndirectedEdge(adj1, 2, 3);
    addUndirectedEdge(adj1, 2, 5);
    addUndirectedEdge(adj1, 4, 6);
    addUndirectedEdge(adj1, 5, 6);

    cout << "Example 1 (Pair BFS):      " << (obj.isCycle(V1, adj1) ? "True" : "False") << "\n";
    cout << "Example 1 (ParentArr BFS): " << (obj.isCycleParentArray(V1, adj1) ? "True" : "False") << "\n";

    int V2 = 6;
    vector<vector<int>> adj2(V2);
    addUndirectedEdge(adj2, 0, 1);
    addUndirectedEdge(adj2, 1, 2);
    addUndirectedEdge(adj2, 3, 4);
    addUndirectedEdge(adj2, 4, 5);
    addUndirectedEdge(adj2, 5, 3);

    cout << "Example 2 (Disconnected):  " << (obj.isCycle(V2, adj2) ? "True" : "False") << "\n";

    int V3 = 4;
    vector<vector<int>> adj3(V3);
    addUndirectedEdge(adj3, 0, 1);
    addUndirectedEdge(adj3, 2, 3);

    cout << "Example 3 (Acyclic):       " << (obj.isCycle(V3, adj3) ? "True" : "False") << "\n";

    return 0;
}