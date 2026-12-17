#include <bits/stdc++.h>
using namespace std;

class Solution
{
private:
    void bfsFromNode(int start, const vector<vector<int>> &adj,
                     vector<int> &vis, vector<int> &bfsOrder)
    {
        queue<int> q;
        vis[start] = 1;
        q.push(start);

        while (!q.empty())
        {
            int node = q.front();
            q.pop();
            bfsOrder.push_back(node);

            for (int neighbor : adj[node])
            {
                if (!vis[neighbor])
                {
                    vis[neighbor] = 1;
                    q.push(neighbor);
                }
            }
        }
    }

public:
    // STANDARD GfG VARIANT: BFS starting from node 0 (Single Connected Component)
    // Time Complexity: O(V + 2E) | Space Complexity: O(V)
    vector<int> bfsOfGraph(int V, const vector<vector<int>> &adj)
    {
        vector<int> vis(V, 0);
        vector<int> bfsOrder;

        bfsFromNode(0, adj, vis, bfsOrder);
        return bfsOrder;
    }

    // FULL GRAPH VARIANT: Count Connected Components & Traverse Entire Disconnected Graph
    // Time Complexity: O(V + 2E) | Space Complexity: O(V)
    pair<int, vector<int>> bfsAllComponents(int V, const vector<vector<int>> &adj)
    {
        vector<int> vis(V, 0);
        vector<int> bfsOrder;
        int components = 0;

        for (int i = 0; i < V; i++)
        {
            if (!vis[i])
            {
                components++;
                bfsFromNode(i, adj, vis, bfsOrder);
            }
        }

        return {components, bfsOrder};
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

    int V = 8;
    vector<vector<int>> adj(V);

    addUndirectedEdge(adj, 0, 1);
    addUndirectedEdge(adj, 0, 2);
    addUndirectedEdge(adj, 1, 3);
    addUndirectedEdge(adj, 1, 4);
    addUndirectedEdge(adj, 2, 4);
    addUndirectedEdge(adj, 5, 6);

    vector<int> singleBfs = obj.bfsOfGraph(V, adj);
    cout << "BFS from node 0 only: ";
    for (int node : singleBfs)
        cout << node << " ";
    cout << "\n";
    // Expected: 0 1 2 3 4

    auto [compCount, fullBfs] = obj.bfsAllComponents(V, adj);
    cout << "Total Connected Components: " << compCount << "\n";
    // Expected: 3

    cout << "Full BFS across all components: ";
    for (int node : fullBfs)
        cout << node << " ";
    cout << "\n";
    // Expected: 0 1 2 3 4 5 6 7

    return 0;
}