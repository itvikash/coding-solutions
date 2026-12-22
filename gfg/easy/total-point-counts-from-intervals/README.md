# Total Point Counts from Intervals

![Difficulty](https://img.shields.io/badge/Difficulty-Easy-green)

## Problem

Given an integer **n** representing the number of points numbered from **0** to **n - 1** and a 2D array **intervals[][]**, where each intervals[i] = [l, r, count] represents an operation that adds count to every point in the range [l, r] (inclusive).

Initially, the count at each point is 0. Return an array of size n containing the total count at each point after applying all the given operations.

 **Examples:** 

```
Input: n = 5, intervals[][] = [[0, 1, 9], [1, 3, 5], [2, 4, 7]]
Output: [9, 14, 12, 12, 7]
Explanation: Initially, all points have a count of 0.
Interval [0, 1, 9] updates the counts to [9, 9, 0, 0, 0].
Interval [1, 3, 5] updates the counts to [9, 14, 5, 5, 0].
Interval [2, 4, 7] updates the counts to [9, 14, 12, 12, 7].
``` ```
Input: n = 4, intervals[][] = [[0, 2, 2], [1, 3, 3]]
Output: [2, 5, 5, 3]
Explanation: Initially, all points have a count of 0. 
Interval [0, 2, 2] updates the counts to [2, 2, 2, 0]. 
Interval [1, 3, 3] updates the counts to [2, 5, 5, 3].
```

## Solution

**Language:** C++  
**Runtime:** 0.16 s  
**Memory:** N/A  
**Submitted:** 2026-12-22T13:40:46.855Z  

```cpp
#include <vector>
using namespace std;

class Solution {
public:
    vector<int> pointCounts(int n, vector<vector<int>>& intervals) {
        vector<long long> diff(n + 1, 0);

        for (const auto& iv : intervals) {
            int l = iv[0];
            int r = iv[1];
            long long count = iv[2];

            diff[l] += count;
            if (r + 1 < n) {
                diff[r + 1] -= count;
            }
        }

        vector<int> ans(n, 0);
        long long cur = 0;
        for (int i = 0; i < n; i++) {
            cur += diff[i];
            ans[i] = static_cast<int>(cur);
        }

        return ans;
    }
};
```

---

[View on GeeksforGeeks](https://practice.geeksforgeeks.org/problems/total-point-counts-from-intervals/1)