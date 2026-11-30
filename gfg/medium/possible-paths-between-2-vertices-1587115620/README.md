# Count Paths Between Two Vertices

![Difficulty](https://img.shields.io/badge/Difficulty-Medium-yellow)

## Problem

Given a Directed Acyclic Graph (DAG) with  **V** vertices numbered from  **0**  to **V - 1**, represented by an adjacency list  **adj[][]**, where adj[i] contains all vertices reachable from vertex i through a directed edge.

You are also given two vertices  **u**  and  **v**, count the total number of distinct paths from vertex u to vertex v. If no path exists between vertex u and vertex v, return 0.

 **Note:**  Since the number of distinct paths can be very large, return modulo 109 + 7.

 **Examples:** 

```
Input: adj[][] = [[1, 2, 4], [3, 4], [4], [2], []], u = 0, v = 4
Output: 4
Explanation: 

There are 4 paths from 0 to 4.
0 -> 4
0 -> 1 -> 4
0 -> 2 -> 4
0 -> 1 -> 3 -> 2 -> 4.

```

```
Input: adj[][] = [[1, 3], [2, 3], [3], []], u = 0, v = 3
Output: 3
Explanation:

There are 3 paths from 0 to 3.
0 -> 3
0 -> 1 -> 3
0 -> 1 -> 2 -> 3.

```

## Solution

**Language:** C++  
**Runtime:** N/A  
**Memory:** N/A  
**Submitted:** 2026-11-30T14:49:28.157Z  

```cpp
class Solution {
  public:
    int countPaths(vector<vector<int>>& adj, int u, int v) {
        const int MOD = 1e9 + 7;
        int V = adj.size();
        vector<int> inDegree(V, 0);

        for (int i = 0; i < V; i++) {
            for (int nxt : adj[i]) {
                inDegree[nxt]++;
            }
        }

        queue<int> q;
        for (int i = 0; i < V; i++) {
            if (inDegree[i] == 0) q.push(i);
        }

        vector<long long> ways(V, 0);
        ways[u] = 1;

        while (!q.empty()) {
            int curr = q.front();
            q.pop();

            for (int nxt : adj[curr]) {
                ways[nxt] = (ways[nxt] + ways[curr]) % MOD;
                if (--inDegree[nxt] == 0) {
                    q.push(nxt);
                }
            }
        }

        return (int)ways[v];
    }
};
```

---

[View on GeeksforGeeks](https://practice.geeksforgeeks.org/problems/possible-paths-between-2-vertices-1587115620/1)