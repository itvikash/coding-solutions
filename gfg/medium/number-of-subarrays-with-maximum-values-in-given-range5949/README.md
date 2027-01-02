# Subarrays with Max in Range

![Difficulty](https://img.shields.io/badge/Difficulty-Medium-yellow)

## Problem

Given an integer array **arr[]** and two integers **l** and **r**, find the number of subarrays whose maximum element lies in the range [l, r] (inclusive).

 **Examples:** 

```
Input: arr[] = [1, 2, 3, 4, 5], l = 2, r = 5
Output: 14
Explanation: Valid subarrays are: [2], [3], [4], [5], [1, 2], [2, 3], [3, 4], [4, 5], [1, 2, 3], [2, 3, 4], [3, 4, 5], [1, 2, 3, 4], [2, 3, 4, 5], [1, 2, 3, 4, 5].
``` ```
Input: arr[] = [3, 1, 6, 4], l = 3, r = 6
Output: 9
Explanation: Valid subarrays are: [3], [6], [4], [3, 1], [1, 6], [6, 4], [3, 1, 6], [1, 6, 4], [3, 1, 6, 4].
``` ```
Input: arr[] = [1, 2, 3, 4], l = 5, r = 7
Output: 0
Explanation: There is no subarray where the maximum is at least 5 and at most 7.
```

## Solution

**Language:** C++  
**Runtime:** 0.04 s  
**Memory:** N/A  
**Submitted:** 2027-01-02T15:50:25.451Z  

```cpp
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
```

---

[View on GeeksforGeeks](https://practice.geeksforgeeks.org/problems/number-of-subarrays-with-maximum-values-in-given-range5949/1)