class Solution {
public:
    int minTime(vector<int>& times) {
        int n = static_cast<int>(times.size());
        sort(times.begin(), times.end());

        long long total = 0;
        int i = n - 1;

        while (i >= 3) {
            long long option1 = static_cast<long long>(times[i]) + times[i - 1] + 2LL * times[0];
            long long option2 = static_cast<long long>(times[i]) + 2LL * times[1] + times[0];
            total += min(option1, option2);
            i -= 2;
        }

        if (i == 2) {
            total += static_cast<long long>(times[0]) + times[1] + times[2];
        } else if (i == 1) {
            total += times[1];
        } else if (i == 0) {
            total += times[0];
        }

        return static_cast<int>(total);
    }
};