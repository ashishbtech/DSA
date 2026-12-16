#include <bits/stdc++.h>
using namespace std;

class GraphBasics
{
public:
    // PROBLEM 1: Count total possible undirected graphs with N vertices
    // Time Complexity: O(1) | Space Complexity: O(1)
    long long countUndirectedGraphs(int n)
    {
        long long maxEdges = 1LL * n * (n - 1) / 2;
        return 1LL << maxEdges;
    }

    // REPRESENTATION 1: Adjacency Matrix (1-based indexing)
    // Time Complexity: O(E) | Space Complexity: O(N^2)
    vector<vector<int>> buildAdjMatrix(int n, const vector<pair<int, int>> &edges, bool isDirected = false)
    {
        vector<vector<int>> adj(n + 1, vector<int>(n + 1, 0));

        for (const auto &[u, v] : edges)
        {
            adj[u][v] = 1;
            if (!isDirected)
            {
                adj[v][u] = 1;
            }
        }
        return adj;
    }

    // REPRESENTATION 2: Optimal Adjacency List (1-based indexing)
    // Time Complexity: O(E) | Space Complexity: O(2E) undirected / O(E) directed
    vector<vector<int>> buildAdjList(int n, const vector<pair<int, int>> &edges, bool isDirected = false)
    {
        vector<vector<int>> adj(n + 1);

        for (const auto &[u, v] : edges)
        {
            adj[u].push_back(v);
            if (!isDirected)
            {
                adj[v].push_back(u);
            }
        }
        return adj;
    }

    // REPRESENTATION 3: Weighted Adjacency List ({neighbor, weight})
    // Time Complexity: O(E) | Space Complexity: O(2E) undirected / O(E) directed
    vector<vector<pair<int, int>>> buildWeightedAdjList(int n, const vector<tuple<int, int, int>> &edges, bool isDirected = false)
    {
        vector<vector<pair<int, int>>> adj(n + 1);

        for (const auto &[u, v, wt] : edges)
        {
            adj[u].push_back({v, wt});
            if (!isDirected)
            {
                adj[v].push_back({u, wt});
            }
        }
        return adj;
    }
};

void printAdjList(const vector<vector<int>> &adj)
{
    for (int i = 1; i < (int)adj.size(); i++)
    {
        cout << i << " -> ";
        for (int neighbor : adj[i])
        {
            cout << neighbor << " ";
        }
        cout << "\n";
    }
}

void printWeightedAdjList(const vector<vector<pair<int, int>>> &adj)
{
    for (int i = 1; i < (int)adj.size(); i++)
    {
        cout << i << " -> ";
        for (const auto &[neighbor, wt] : adj[i])
        {
            cout << "(" << neighbor << ", w=" << wt << ") ";
        }
        cout << "\n";
    }
}

int main()
{
    GraphBasics obj;

    int n = 5;
    cout << "Total undirected graphs with " << n << " vertices: "
         << obj.countUndirectedGraphs(n) << "\n\n";
    // Expected: 1024 (2^10)

    // Unweighted Undirected Graph:
    //   1 --- 2
    //   |   / |
    //   |  /  |
    //   3 --- 4 --- 5
    vector<pair<int, int>> edges = {
        {1, 2}, {1, 3}, {2, 3}, {2, 4}, {3, 4}, {4, 5}};

    vector<vector<int>> adjList = obj.buildAdjList(n, edges, false);
    cout << "Undirected Adjacency List:\n";
    printAdjList(adjList);
    cout << "\n";

    // Weighted Directed Graph
    vector<tuple<int, int, int>> weightedEdges = {
        {1, 2, 4}, {1, 3, 2}, {2, 4, 7}, {3, 4, 1}, {4, 5, 3}};

    vector<vector<pair<int, int>>> wAdjList = obj.buildWeightedAdjList(n, weightedEdges, true);
    cout << "Weighted Directed Adjacency List:\n";
    printWeightedAdjList(wAdjList);

    return 0;
}