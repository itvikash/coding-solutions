class Solution {
public:
    int longestEqualK(vector<int>& arr, int k) {
        int n = arr.size();
        deque<int> dq; // stores indices in decreasing order of values
        long long windowSum = 0;
        int l = 0, maxLen = 0;

        for (int r = 0; r < n; r++) {
            windowSum += arr[r];

            while (!dq.empty() && arr[dq.back()] <= arr[r]) {
                dq.pop_back();
            }
            dq.push_back(r);

            while (!dq.empty()) {
                long long maxVal = arr[dq.front()];
                long long windowLen = r - l + 1;
                long long cost = maxVal * windowLen - windowSum;

                if (cost <= k) break;

                windowSum -= arr[l];
                if (dq.front() == l) {
                    dq.pop_front();
                }
                l++;
            }

            maxLen = max(maxLen, r - l + 1);
        }

        return maxLen;
    }
};