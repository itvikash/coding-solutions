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