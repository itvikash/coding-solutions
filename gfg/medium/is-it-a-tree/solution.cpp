#include <iostream>
#include <vector>

using namespace std;

class Solution {
public:
    void dfs(int node, const vector<vector<int>>& adj, vector<bool>& visited, int& count) {
        visited[node] = true;
        count++;
        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                dfs(neighbor, adj, visited, count);
            }
        }
    }

    bool isTree(int V, vector<vector<int>>& edges) {
        // A tree with V vertices must have exactly V - 1 edges
        if ((int)edges.size() != V - 1) {
            return false;
        }

        vector<vector<int>> adj(V);
        for (const auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];
            if (u == v) {
                // Self-loop creates a cycle and wastes an edge
                return false;
            }
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        vector<bool> visited(V, false);
        int visitedCount = 0;
        dfs(0, adj, visited, visitedCount);

        return visitedCount == V;
    }
};