class Solution {
  private:
    pair<int, int> bfs(int startNode, int V, vector<vector<int>>& adj) {
        vector<int> dist(V, -1);
        queue<int> q;

        q.push(startNode);
        dist[startNode] = 0;

        int farthestNode = startNode;
        int maxDist = 0;

        while (!q.empty()) {
            int curr = q.front();
            q.pop();

            for (int neighbor : adj[curr]) {
                if (dist[neighbor] == -1) {
                    dist[neighbor] = dist[curr] + 1;
                    q.push(neighbor);

                    if (dist[neighbor] > maxDist) {
                        maxDist = dist[neighbor];
                        farthestNode = neighbor;
                    }
                }
            }
        }
        return {farthestNode, maxDist};
    }

  public:
    // Only pass adj as the parameter
    int diameter(vector<vector<int>>& adj) {
        int V = adj.size();

        // Step 1: Find one endpoint of the diameter starting from node 0
        pair<int, int> firstPass = bfs(0, V, adj);

        // Step 2: Find the farthest node from that endpoint to get the diameter
        pair<int, int> secondPass = bfs(firstPass.first, V, adj);

        return secondPass.second;
    }
};