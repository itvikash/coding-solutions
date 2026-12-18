# Shortest Path from Source to Destination

![Difficulty](https://img.shields.io/badge/Difficulty-Medium-yellow)

## Problem

Given an undirected weighted graph with **V** vertices numbered from **1** to **V**, represented by an adjacency list **adj[][][]**, where adj[u] contains pairs [v, w] representing an undirected edge between vertices **u** and **v** with weight **w**.

You are also given two vertices **src** and **dest**. Find the shortest path from src to dest.

- If multiple shortest paths exist with the same total weight, return the one whose sequence of vertices is lexicographically smallest.
- If no path exists between src and dest, return {-1}.

 **Note:** The graph contains only positive-weighted edges, and the adjacency list follows 1-based indexing.

 **Examples:** 

```
Input: adj[][][] = [[[2, 2], [4, 1]], [[1, 2], [5, 5], [3, 4]], [[2, 4], [4, 3], [5, 1]], [[1, 1], [3, 3]], [[2, 5], [3, 1]]], src = 1, dest = 5
Output: [1, 4, 3, 5]
Explanation: The shortest path from vertex 1 to vertex 5 is 1 -> 4 -> 3 -> 5 with a total weight of 5.

``` ```
Input: adj[][][] = [[[2, 1], [3, 1]], [[1, 1], [4, 1], [5, 2]], [[1, 1], [4, 1]], [[2, 1], [3, 1], [6, 1]], [[2, 2], [6, 1]], [[4, 1], [5, 1]]], src = 1, dest = 6
Output: [1, 2, 4, 6]
Explanation: There are two shortest paths from 1 to 6 with total weight 3: 1 -> 2 -> 4 -> 6 and 1 -> 3 -> 4 -> 6. 
Since [1, 2, 4, 6] is lexicographically smaller, it is returned.

``` ```
Input: adj[][][] = [[[2, 4]], [[1, 4], [3, 2]], [[2, 2]], [[5, 1]], [[4, 1]]], src = 1, dest = 5
Output: [-1]
Explanation: Since there is no path between vertices 1 and 5, so return [-1].

```

## Solution

**Language:** C++  
**Runtime:** 0.23 s  
**Memory:** N/A  
**Submitted:** 2026-12-18T13:15:36.825Z  

```cpp
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>

using namespace std;

class Solution {
  public:
    vector<int> shortestPath(vector<vector<vector<int>>>& adj, int src, int dest) {
        int V = adj.size();
        const long long INF = 1e18;

        // Step 1: Dijkstra from dest
        vector<long long> dist(V + 1, INF);
        priority_queue<pair<long long, int>, 
                       vector<pair<long long, int>>, 
                       greater<pair<long long, int>>> pq;

        dist[dest] = 0;
        pq.push({0, dest});

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();

            if (d > dist[u]) continue;

            for (const auto& edge : adj[u - 1]) {
                int v = edge[0];
                int w = edge[1];
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    pq.push({dist[v], v});
                }
            }
        }

        // If dest is unreachable from src
        if (dist[src] == INF) return {-1};

        // Step 2: Greedily construct lexicographically smallest shortest path
        vector<int> path;
        int curr = src;
        path.push_back(curr);

        while (curr != dest) {
            int nextNode = V + 1;
            for (const auto& edge : adj[curr - 1]) {
                int v = edge[0];
                int w = edge[1];
                // Check if edge (curr -> v) is on a shortest path to dest
                if (dist[v] != INF && dist[curr] == (long long)w + dist[v]) {
                    nextNode = min(nextNode, v);
                }
            }
            curr = nextNode;
            path.push_back(curr);
        }

        return path;
    }
};
```

---

[View on GeeksforGeeks](https://practice.geeksforgeeks.org/problems/shortest-path-in-weighted-undirected-graph/1)