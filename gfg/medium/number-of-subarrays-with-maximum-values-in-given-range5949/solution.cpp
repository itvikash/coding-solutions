class Solution {
public:
    long long countSubarrays(vector<int>& arr, int l, int r) {
        return countAtMost(arr, r) - countAtMost(arr, l - 1);
    }

private:
    long long countAtMost(const vector<int>& arr, int bound) {
        long long total = 0;
        long long currLen = 0;

        for (int x : arr) {
            if (x <= bound) {
                currLen++;
                total += currLen;
            } else {
                currLen = 0;
            }
        }
        return total;
    }
};