#include <vector>

using namespace std;

class Solution {
private:
    void dfs1(int u, const vector<vector<int>>& adj, vector<bool>& visited, vector<int>& order) {
        visited[u] = true;
        for (int v : adj[u]) {
            if (!visited[v]) {
                dfs1(v, adj, visited, order);
            }
        }
        order.push_back(u);
    }

    void dfs2(int u, const vector<vector<int>>& rev_adj, vector<int>& scc_id, int id) {
        scc_id[u] = id;
        for (int v : rev_adj[u]) {
            if (scc_id[v] == -1) {
                dfs2(v, rev_adj, scc_id, id);
            }
        }
    }

public:
    int reachableRooms(int n, vector<vector<int>>& gates) {
        vector<vector<int>> adj(n + 1), rev_adj(n + 1);
        for (const auto& gate : gates) {
            int u = gate[0];
            int v = gate[1];
            adj[u].push_back(v);
            rev_adj[v].push_back(u);
        }

        // Step 1: Order nodes by finishing time in original graph
        vector<bool> visited(n + 1, false);
        vector<int> order;
        order.reserve(n);
        for (int i = 1; i <= n; ++i) {
            if (!visited[i]) {
                dfs1(i, adj, visited, order);
            }
        }

        // Step 2: Assign SCC IDs on reversed graph
        vector<int> scc_id(n + 1, -1);
        int num_sccs = 0;
        for (int i = n - 1; i >= 0; --i) {
            int u = order[i];
            if (scc_id[u] == -1) {
                dfs2(u, rev_adj, scc_id, num_sccs++);
            }
        }

        // Step 3: Compute size and out-degree of each SCC
        vector<int> scc_size(num_sccs, 0);
        for (int i = 1; i <= n; ++i) {
            scc_size[scc_id[i]]++;
        }

        vector<int> out_degree(num_sccs, 0);
        for (int u = 1; u <= n; ++u) {
            for (int v : adj[u]) {
                if (scc_id[u] != scc_id[v]) {
                    out_degree[scc_id[u]]++;
                }
            }
        }

        // Step 4: Check for a unique sink SCC (out-degree == 0)
        int sink_count = 0;
        int ans = 0;
        for (int id = 0; id < num_sccs; ++id) {
            if (out_degree[id] == 0) {
                sink_count++;
                ans = scc_size[id];
            }
        }

        return (sink_count == 1) ? ans : 0;
    }
};