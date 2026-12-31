#include <vector>
using namespace std;

class Solution {
public:
    vector<int> rotation(int n) {
        vector<int> bit(n + 1, 0);
        int max_pow = 1;
        while ((max_pow << 1) <= n) max_pow <<= 1;

        // Build BIT where each slot starts as available (1)
        for (int i = 1; i <= n; ++i) {
            bit[i] += 1;
            int parent = i + (i & -i);
            if (parent <= n) bit[parent] += bit[i];
        }

        auto add = [&](int idx, int val) {
            for (; idx <= n; idx += idx & -idx) bit[idx] += val;
        };

        auto find_kth = [&](int target) {
            int idx = 0;
            for (int step = max_pow; step > 0; step >>= 1) {
                int next = idx + step;
                if (next <= n && bit[next] < target) {
                    target -= bit[next];
                    idx = next;
                }
            }
            return idx + 1;
        };

        vector<int> ans(n, 0);
        long long pos = 0;

        for (int k = 1; k <= n; ++k) {
            int rem = n - k + 1;
            pos = (pos + k) % rem;
            int idx = find_kth(static_cast<int>(pos) + 1);
            ans[idx - 1] = k;
            add(idx, -1);
        }

        return ans;
    }
};