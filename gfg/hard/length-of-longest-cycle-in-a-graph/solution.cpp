class Solution {
  public:
    int longestCycle(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<int> vis_time(n, 0);
        int max_len = -1;
        int time_counter = 1;

        for (int i = 0; i < n; ++i) {
            if (vis_time[i] != 0) continue;

            int curr = i;
            int start_time = time_counter;

            while (curr != -1 && vis_time[curr] == 0) {
                vis_time[curr] = time_counter++;
                curr = adj[curr].empty() ? -1 : adj[curr][0];
            }

            // If we stopped at a node visited in the current traversal, we found a cycle
            if (curr != -1 && vis_time[curr] >= start_time) {
                max_len = max(max_len, time_counter - vis_time[curr]);
            }
        }

        return max_len;
    }
};