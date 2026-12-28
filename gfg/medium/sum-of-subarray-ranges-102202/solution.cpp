class Solution {
  public:
    int subarrayRanges(vector<int>& arr) {
        int n = arr.size();
        long long sumMax = 0, sumMin = 0;
        stack<int> st;

        // Contribution as maximum
        for (int i = 0; i <= n; ++i) {
            while (!st.empty() && (i == n || arr[st.top()] <= arr[i])) {
                int mid = st.top();
                st.pop();
                int left = st.empty() ? -1 : st.top();
                long long count = 1LL * (mid - left) * (i - mid);
                sumMax += count * arr[mid];
            }
            st.push(i);
        }

        while (!st.empty()) st.pop();

        // Contribution as minimum
        for (int i = 0; i <= n; ++i) {
            while (!st.empty() && (i == n || arr[st.top()] >= arr[i])) {
                int mid = st.top();
                st.pop();
                int left = st.empty() ? -1 : st.top();
                long long count = 1LL * (mid - left) * (i - mid);
                sumMin += count * arr[mid];
            }
            st.push(i);
        }

        return static_cast<int>(sumMax - sumMin);
    }
};