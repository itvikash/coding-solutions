# Minimum Weight Cycle

![Difficulty](https://img.shields.io/badge/Difficulty-Hard-red)

## Problem

Given an undirected and weighted graph represented by an adjacency list  **adj[][][]**, where adj[u] contains pairs [v, w] representing an edge between vertices  **u**  and  **v**  with weight  **w**.

Find the minimum weight cycle in the graph and return its total weight.

 **Note:** The graph is guaranteed to contain at least one cycle.

 **Examples:** 

```
Input: adj[][][] = [[[1, 2], [4, 3]], [[0, 2], [2, 2], [3, 1], [4, 1]], [[1, 2], [3, 4]], [[1, 1], [2, 4]], [[1, 1], [0, 3]]]

Output: 6
Explanation: 

Minimum-weighted cycle is  0 -> 1 -> 4 -> 0 with a total weight of 6(2 + 1 + 3).
```

```
Input: adj[][][] = [[[1, 3], [4, 1]], [[0, 3], [2, 2], [4, 2], [3, 1]], [[1, 2], [3, 3]], [[1, 1], [4, 2], [2, 3]], [[0, 1], [1, 2], [3, 2]]]

Output: 5
Explanation: 

Minimum-weighted cycle is  1 -> 3 -> 4 -> 1 with a total weight of 5(1 + 2 + 2).

```

## Solution

**Language:** C++  
**Runtime:** N/A  
**Memory:** N/A  
**Submitted:** 2026-12-09T16:00:37.097Z  

```cpp
class Solution {
  public:
    int findMinCycle(vector<vector<vector<int>>>& adj) {
        int V = adj.size();
        const int INF = 1e9;

        // Initialize adjacency matrix with INF
        vector<vector<int>> graph(V, vector<int>(V, INF));
        for (int u = 0; u < V; ++u) {
            for (auto& edge : adj[u]) {
                int v = edge[0];
                int w = edge[1];
                graph[u][v] = min(graph[u][v], w);
                graph[v][u] = min(graph[v][u], w);
            }
        }

        vector<vector<int>> dist = graph;
        int minCycle = INF;

        // Floyd-Warshall variation to find minimum weight cycle
        for (int k = 0; k < V; ++k) {
            // Check cycles passing through k as the highest-indexed vertex
            for (int i = 0; i < k; ++i) {
                for (int j = i + 1; j < k; ++j) {
                    if (dist[i][j] != INF && graph[i][k] != INF && graph[k][j] != INF) {
                        minCycle = min(minCycle, dist[i][j] + graph[i][k] + graph[k][j]);
                    }
                }
            }

            // Standard Floyd-Warshall shortest path update
            for (int i = 0; i < V; ++i) {
                for (int j = 0; j < V; ++j) {
                    if (dist[i][k] != INF && dist[k][j] != INF) {
                        dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                    }
                }
            }
        }

        return minCycle;
    }
};
```

---

[View on GeeksforGeeks](https://practice.geeksforgeeks.org/problems/minimum-weight-cycle/1)