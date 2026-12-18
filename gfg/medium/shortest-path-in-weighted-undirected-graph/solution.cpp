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