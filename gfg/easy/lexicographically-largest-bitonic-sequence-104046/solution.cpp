#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> bitonicArray(int n, int l, int r) {
        long long span = (long long)r - l;
        if (n < 3 || n - 1 > 2 * span) {
            return {-1};
        }

        int p = max(1, (int)(n - 1 - span));
        if (p > n - 2) {
            return {-1};
        }

        vector<int> ans(n);
        ans[p] = r;

        for (int i = p - 1; i >= 0; --i) {
            ans[i] = r - (p - i);
        }
        for (int i = p + 1; i < n; ++i) {
            ans[i] = r - (i - p);
        }

        return ans;
    }
};