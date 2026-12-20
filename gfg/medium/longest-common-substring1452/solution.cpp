class Solution {
public:
    int longCommSubstr(string& s1, string& s2) {
        int n = static_cast<int>(s1.size());
        int m = static_cast<int>(s2.size());
        if (n == 0 || m == 0) return 0;

        if (n < m) {
            swap(s1, s2);
            swap(n, m);
        }

        vector<int> dp(m + 1, 0);
        int ans = 0;

        for (int i = 1; i <= n; ++i) {
            for (int j = m; j >= 1; --j) {
                if (s1[i - 1] == s2[j - 1]) {
                    dp[j] = dp[j - 1] + 1;
                    ans = max(ans, dp[j]);
                } else {
                    dp[j] = 0;
                }
            }
        }

        return ans;
    }
};