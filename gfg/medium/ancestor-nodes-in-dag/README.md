# Ancestor Nodes in DAG

![Difficulty](https://img.shields.io/badge/Difficulty-Medium-yellow)

## Problem

Given a Directed Acyclic Graph (DAG) with  **V**  vertices numbered from  **0**  to  **V - 1**, represented as an adjacency list  **adj[][]**, where adj[u] contains all vertices directly reachable from vertex u.

Return a 2D array containing all ancestors of each vertex, sorted in ascending order.

A vertex u is considered an ancestor of vertex v if there exists a directed path from u to v in the graph.

 **Examples:** 

```
Input: adj[][] = [[4], [2], [], [], [1, 3]]

Output: [[], [0, 4], [0, 1, 4], [0, 4], [0]]
Explanation: 
There is no ancestor of 0.
Ancestors of 1 are 0, 4.
Ancestors of 2 are 0, 1, 4.
Ancestors of 3 are 0, 4.
Ancestors of 4 is 0.

```

```
Input: adj[][] = [[1, 2], [2], [3], []]

Output: [[], [0], [0, 1], [0, 1, 2]]
Explanation:
There is no ancestor of 0.
Ancestors of 1 is 0.
Ancestors of 2 are 0, 1.
Ancestors of 3 are 0, 1, 2.
```

## Solution

**Language:** C++  
**Runtime:** N/A  
**Memory:** N/A  
**Submitted:** 2026-12-06T13:08:28.013Z  

```cpp
class Solution {
public:
    vector<vector<int>> findAncestors(vector<vector<int>>& adj) {
        int V = static_cast<int>(adj.size());
        vector<vector<int>> rev(V);
        for (int u = 0; u < V; ++u) {
            for (int v : adj[u]) {
                rev[v].push_back(u);
            }
        }

        vector<vector<int>> ans(V);
        for (int i = 0; i < V; ++i) {
            vector<bool> visited(V, false);
            queue<int> q;
            visited[i] = true;
            q.push(i);

            while (!q.empty()) {
                int curr = q.front();
                q.pop();

                for (int prev : rev[curr]) {
                    if (!visited[prev]) {
                        visited[prev] = true;
                        q.push(prev);
                        ans[i].push_back(prev);
                    }
                }
            }

            sort(ans[i].begin(), ans[i].end());
        }

        return ans;
    }
};
```

---

[View on GeeksforGeeks](https://practice.geeksforgeeks.org/problems/ancestor-nodes-in-dag/1)