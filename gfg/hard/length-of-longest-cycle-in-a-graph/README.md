# Longest Cycle in Special Graph

![Difficulty](https://img.shields.io/badge/Difficulty-Hard-red)

## Problem

Given a directed special graph where each vertex has at most one outgoing edge, find the length of the longest cycle in the graph.  The graph is given as adjacency list  **adj[][]**.

Return -1 if the graph contains no cycle.

 **Examples:** 

```
Input: adj[][] = [[5], [0], [4], [1], [6], [6], [3]]

Output: 5
Explanation: The longest cycle in the graph is: 0 -> 5 -> 6 -> 3 -> 1 -> 0.The cycle contains 5 distinct vertices, so its length is 5.
```

```
Input: adj[][] = [[1], [2], [3], [0], [1], [4], [2], [6]]

Output: 4
Explanation: The longest cycle in the graph is: 0 -> 1 -> 2 -> 3 -> 0. Therefore, the longest cycle has length 4.
```

## Solution

**Language:** C++  
**Runtime:** N/A  
**Memory:** N/A  
**Submitted:** 2026-12-13T15:11:36.581Z  

```cpp
class Solution {
  public:
    int longestCycle(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<int> vis_time(n, 0);
        int max_len = -1;
        int time_counter = 1;

        for (int i = 0; i < n; ++i) {
            if (vis_time[i] != 0) continue;

            int curr = i;
            int start_time = time_counter;

            while (curr != -1 && vis_time[curr] == 0) {
                vis_time[curr] = time_counter++;
                curr = adj[curr].empty() ? -1 : adj[curr][0];
            }

            // If we stopped at a node visited in the current traversal, we found a cycle
            if (curr != -1 && vis_time[curr] >= start_time) {
                max_len = max(max_len, time_counter - vis_time[curr]);
            }
        }

        return max_len;
    }
};
```

---

[View on GeeksforGeeks](https://practice.geeksforgeeks.org/problems/length-of-longest-cycle-in-a-graph/1)