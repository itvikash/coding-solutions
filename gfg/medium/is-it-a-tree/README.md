# Graph is Tree or Not

![Difficulty](https://img.shields.io/badge/Difficulty-Medium-yellow)

## Problem

Given an undirected graph with **V** vertices numbered from **0** to **V - 1** and an edge list **edges[][]**, where each edge is represented as [u, v], indicating an edge between vertices u and v, check whether the graph is a tree.

Return true if the graph is a tree; otherwise, return false.

 **Note:** The input graph can have self-loops and multiple edges.

 **Examples:** 

```
Input: V = 4, edges = [[0, 1], [0, 2], [1, 2], [2, 3]]
 
Output: false
Explanation: The graph contains a cycle, therefore it is not a tree.

``` ```
Input: V = 4, edges = [[0, 1], [1, 2], [2, 3]]
 
Output: true
Explanation: Every node is connected and the graph has no cycles, so it is a tree.

```

## Solution

**Language:** C++  
**Runtime:** 0.26 s  
**Memory:** N/A  
**Submitted:** 2026-12-17T14:17:43.640Z  

```cpp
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
```

---

[View on GeeksforGeeks](https://practice.geeksforgeeks.org/problems/is-it-a-tree/1)