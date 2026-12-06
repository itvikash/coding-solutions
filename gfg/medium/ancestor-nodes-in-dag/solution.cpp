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