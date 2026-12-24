# Longest Equal Subarray with K Increments

![Difficulty](https://img.shields.io/badge/Difficulty-Medium-yellow)

## Problem

Given an array **arr[]** of positive integers and an integer **k**, find the maximum length of a contiguous subarray whose elements can be made equal using **at most k** increments.

- In one operation, you can increment any element of the array by 1.
- An element can be incremented multiple times, but the total number of operations must not exceed k.

 **Note:** You can only increase the elements, not decrease them.

 **Examples:** 

```
Input: arr[] = [2, 4, 8, 5, 9, 6], k = 6
Output: 3
Explanation: The subarray [8, 5, 9] can be converted into [9, 9, 9] using 5 increments. Hence, the maximum possible length is 3.
``` ```
Input: arr[] = [2, 2, 4], k = 10
Output: 3
Explanation: The entire array can be converted into [4, 4, 4] using 4 increments.
``` ```
Input: arr[] = [1, 2, 3, 4], k = 2
Output: 2
Explanation: The subarray [1, 2] can be converted into [2, 2] using 1 increment. No subarray of length 3 can be made equal within 2 increments.
```

## Solution

**Language:** C++  
**Runtime:** 0.08 s  
**Memory:** N/A  
**Submitted:** 2026-12-24T12:51:29.247Z  

```cpp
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
```

---

[View on GeeksforGeeks](https://practice.geeksforgeeks.org/problems/longest-equal-subarray-with-at-most-k-increments/1)