#include <algorithm>
#include <vector>

using namespace std;

class Solution {
public:
    int minDeques(vector<int>& arr) {
        int n = static_cast<int>(arr.size());
        if (n == 0) return 0;

        // Pair each value with its original index in arr, then sort by value
        vector<pair<int, int>> v(n);
        for (int i = 0; i < n; ++i) {
            v[i] = {arr[i], i};
        }
        sort(v.begin(), v.end());

        int deques = 1;
        int dir = 0; // 0: undetermined, -1: decreasing indices, +1: increasing indices

        for (int k = 1; k < n; ++k) {
            int prev_idx = v[k - 1].second;
            int curr_idx = v[k].second;

            if (dir == 0) {
                dir = (curr_idx < prev_idx) ? -1 : 1;
            } else if (dir == -1) {
                if (curr_idx > prev_idx) {
                    dir = 1; // Bottom of the V-shape reached, now increasing
                }
            } else { // dir == 1
                if (curr_idx < prev_idx) {
                    // Peak reached! Cannot continue the same deque.
                    deques++;
                    dir = 0; // Start a fresh deque at rank k
                }
            }
        }

        return deques;
    }
};