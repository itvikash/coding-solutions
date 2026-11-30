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