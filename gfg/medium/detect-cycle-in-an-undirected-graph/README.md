# Undirected Graph Cycle

![Difficulty](https://img.shields.io/badge/Difficulty-Medium-yellow)

## Problem

Given an undirected graph with   V   vertices numbered from   0   to   V - 1 , represented by an adjacency list   adj[][] , where adj[u] contains all vertices adjacent to vertex u, find if the graph contains a cycle.

Return true if the graph contains a cycle; otherwise, return false.

  Note:   The graph may consist of multiple connected components.

 **Examples:** 

```
Input: adj[][] = [[1, 2], [0, 2], [0, 1, 3], [2]]
Output: true
Explanation: 

1 -> 2 -> 0 -> 1 is a cycle.

```

```
Input: adj[][] = [[1], [0, 2], [1, 3], [2]]
Output: false
Explanation: 

No cycle in the graph.

```

## Solution

**Language:** C++  
**Runtime:** N/A  
**Memory:** N/A  
**Submitted:** 2026-12-01T13:19:17.400Z  

```cpp
class Solution {
  private:
    bool dfs(int node, int parent, vector<vector<int>>& adj, vector<bool>& visited) {
        visited[node] = true;

        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                if (dfs(neighbor, node, adj, visited)) {
                    return true;
                }
            } else if (neighbor != parent) {
                // Visited neighbor that is not the immediate parent indicates a cycle
                return true;
            }
        }
        return false;
    }

  public:
    bool isCycle(vector<vector<int>>& adj) {
        int V = adj.size();
        vector<bool> visited(V, false);

        // Check all components of the graph
        for (int i = 0; i < V; i++) {
            if (!visited[i]) {
                if (dfs(i, -1, adj, visited)) {
                    return true;
                }
            }
        }
        return false;
    }
};
```

---

[View on GeeksforGeeks](https://practice.geeksforgeeks.org/problems/detect-cycle-in-an-undirected-graph/1)