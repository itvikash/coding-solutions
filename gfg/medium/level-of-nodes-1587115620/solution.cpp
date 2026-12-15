class Solution {
  public:
    int nodeLevel(vector<vector<int>>& adj, int x) {
        int V = adj.size();
        if (x == 0) return 0;

        vector<bool> visited(V, false);
        queue<pair<int, int>> q;

        visited[0] = true;
        q.push({0, 0});

        while (!q.empty()) {
            auto [u, level] = q.front();
            q.pop();

            for (int v : adj[u]) {
                if (v == x) {
                    return level + 1;
                }
                if (!visited[v]) {
                    visited[v] = true;
                    q.push({v, level + 1});
                }
            }
        }

        return -1;
    }
};