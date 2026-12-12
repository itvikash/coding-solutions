class Solution {
  public:
    vector<int> minHeightRoot(vector<vector<int>>& adj) {
        int V = adj.size();
        // Edge case: single node tree
        if (V == 1) return {0};

        vector<int> degree(V, 0);
        for (int i = 0; i < V; i++) {
            degree[i] = adj[i].size();
        }

        queue<int> leaves;
        for (int i = 0; i < V; i++) {
            if (degree[i] == 1) {
                leaves.push(i);
            }
        }

        int remainingNodes = V;
        // Trim leaves until 1 or 2 center nodes remain
        while (remainingNodes > 2) {
            int leafCount = leaves.size();
            remainingNodes -= leafCount;

            for (int i = 0; i < leafCount; i++) {
                int curr = leaves.front();
                leaves.pop();

                for (int neighbor : adj[curr]) {
                    degree[neighbor]--;
                    if (degree[neighbor] == 1) {
                        leaves.push(neighbor);
                    }
                }
            }
        }

        vector<int> result;
        while (!leaves.empty()) {
            result.push_back(leaves.front());
            leaves.pop();
        }

        return result;
    }
};