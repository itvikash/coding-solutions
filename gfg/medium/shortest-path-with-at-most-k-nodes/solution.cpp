#include <iostream>
#include <vector>
#include <queue>
#include <tuple>
#include <climits>

using namespace std;

class Solution {
public:
    int findCheapestCost(int n, vector<vector<int>>& edges, int src, int dst, int k) {
        if (src == dst) return 0;

        vector<vector<pair<int, int>>> adj(n);
        for (const auto& edge : edges) {
            adj[edge[0]].push_back({edge[1], edge[2]});
        }

        vector<vector<int>> dist(n, vector<int>(k + 2, INT_MAX));
        dist[src][0] = 0;

        priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<tuple<int, int, int>>> pq;
        pq.push({0, src, 0});

        while (!pq.empty()) {
            auto [cost, u, stops] = pq.top();
            pq.pop();

            if (u == dst) return cost;
            if (stops > k || cost > dist[u][stops]) continue;

            for (const auto& [v, w] : adj[u]) {
                if (stops + 1 <= k + 1 && cost + w < dist[v][stops + 1]) {
                    dist[v][stops + 1] = cost + w;
                    pq.push({dist[v][stops + 1], v, stops + 1});
                }
            }
        }

        return -1;
    }
};