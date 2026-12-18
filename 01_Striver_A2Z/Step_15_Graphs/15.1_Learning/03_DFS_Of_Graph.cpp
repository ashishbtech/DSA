#include <bits/stdc++.h>
using namespace std;

class Solution
{
private:
    void dfsHelper(int node, const vector<vector<int>> &adj,
                   vector<int> &vis, vector<int> &dfsOrder)
    {
        vis[node] = 1;
        dfsOrder.push_back(node);

        for (int neighbor : adj[node])
        {
            if (!vis[neighbor])
            {
                dfsHelper(neighbor, adj, vis, dfsOrder);
            }
        }
    }

public:
    // APPROACH 1: Standard Recursive DFS starting from node 0 (GfG Variant)
    // Time Complexity: O(V + 2E) | Space Complexity: O(V)
    vector<int> dfsOfGraph(int V, const vector<vector<int>> &adj)
    {
        vector<int> vis(V, 0);
        vector<int> dfsOrder;

        dfsHelper(0, adj, vis, dfsOrder);
        return dfsOrder;
    }

    // APPROACH 2: Iterative DFS using Explicit Stack (Avoids Recursion Limit)
    // Time Complexity: O(V + 2E) | Space Complexity: O(V + E)
    vector<int> dfsIterative(int V, const vector<vector<int>> &adj)
    {
        vector<int> vis(V, 0);
        vector<int> dfsOrder;
        stack<int> st;

        st.push(0);

        while (!st.empty())
        {
            int node = st.top();
            st.pop();

            if (vis[node])
                continue;

            vis[node] = 1;
            dfsOrder.push_back(node);

            for (auto it = adj[node].rbegin(); it != adj[node].rend(); ++it)
            {
                if (!vis[*it])
                {
                    st.push(*it);
                }
            }
        }

        return dfsOrder;
    }

    // FULL GRAPH VARIANT: Count Connected Components & Traverse Disconnected Graph
    // Time Complexity: O(V + 2E) | Space Complexity: O(V)
    pair<int, vector<int>> dfsAllComponents(int V, const vector<vector<int>> &adj)
    {
        vector<int> vis(V, 0);
        vector<int> dfsOrder;
        int components = 0;

        for (int i = 0; i < V; i++)
        {
            if (!vis[i])
            {
                components++;
                dfsHelper(i, adj, vis, dfsOrder);
            }
        }

        return {components, dfsOrder};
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

    vector<int> recDfs = obj.dfsOfGraph(V, adj);
    cout << "Recursive DFS from node 0: ";
    for (int node : recDfs)
        cout << node << " ";
    cout << "\n";

    vector<int> iterDfs = obj.dfsIterative(V, adj);
    cout << "Iterative DFS from node 0: ";
    for (int node : iterDfs)
        cout << node << " ";
    cout << "\n";

    auto [compCount, fullDfs] = obj.dfsAllComponents(V, adj);
    cout << "Total Connected Components: " << compCount << "\n";

    cout << "Full DFS across all components: ";
    for (int node : fullDfs)
        cout << node << " ";
    cout << "\n";

    return 0;
}