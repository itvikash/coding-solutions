#include <vector>
#include <queue>
using namespace std;

class Solution {
  public:
    int minEdges(vector<vector<int>>& adj, int u, int v) {
        int V = adj.size();
        vector<bool> visited(V, false);
        queue<pair<int, int>> q; // {node, distance}

        q.push({u, 0});
        visited[u] = true;

        while (!q.empty()) {
            int curr = q.front().first;
            int dist = q.front().second;
            q.pop();

            if (curr == v) return dist;

            for (int neighbor : adj[curr]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    q.push({neighbor, dist + 1});
                }
            }
        }

        return -1;
    }
};