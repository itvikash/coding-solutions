# Minimum Deques to Sort Array

![Difficulty](https://img.shields.io/badge/Difficulty-Medium-yellow)

## Problem

Given an array **arr[]** of distinct integers, find the minimum number of deques required to arrange the elements in increasing order.

- Process the elements from left to right.
- Each element must be inserted at either the front or the back of any existing deque, or into a new empty deque.
- Once inserted, an element cannot be moved or removed.
- After processing all elements, each deque must contain its elements in increasing order.
- The deques can be arranged in some order such that concatenating them gives the sorted array.

 **Examples:** 

```
Input: arr[] = [3, 6, 0, 9, 5, 4]
Output: 2
Explanation: After inserting 3, 6, 0, 9, deque holds [0, 3, 6, 9], and 5 cannot be inserted at either end while maintaining the increasing order. Hence, one deque is not enough. The elements can be arranged into two deques: [0, 3] and [4, 5, 6, 9]. Concatenating them forms a sorted array. Hence, the minimum number of deques required is 2.
``` ```
Input: arr[] = [50, 45, 55, 60, 65, 40, 70, 35, 30, 75]
Output: 1
Explanation: All elements can be inserted into a single deque to obtain [30, 35, 40, 45, 50, 55, 60, 65, 70, 75]. Hence, only one deque is required.
```

## Solution

**Language:** C++  
**Runtime:** 0.13 s  
**Memory:** N/A  
**Submitted:** 2026-12-26T13:56:30.791Z  

```cpp
#include <algorithm>
#include <vector>

using namespace std;

class Solution {
public:
    int minDeques(vector<int>& arr) {
        int n = static_cast<int>(arr.size());
        if (n == 0) return 0;

        // Pair each value with its original index in arr, then sort by value
        vector<pair<int, int>> v(n);
        for (int i = 0; i < n; ++i) {
            v[i] = {arr[i], i};
        }
        sort(v.begin(), v.end());

        int deques = 1;
        int dir = 0; // 0: undetermined, -1: decreasing indices, +1: increasing indices

        for (int k = 1; k < n; ++k) {
            int prev_idx = v[k - 1].second;
            int curr_idx = v[k].second;

            if (dir == 0) {
                dir = (curr_idx < prev_idx) ? -1 : 1;
            } else if (dir == -1) {
                if (curr_idx > prev_idx) {
                    dir = 1; // Bottom of the V-shape reached, now increasing
                }
            } else { // dir == 1
                if (curr_idx < prev_idx) {
                    // Peak reached! Cannot continue the same deque.
                    deques++;
                    dir = 0; // Start a fresh deque at rank k
                }
            }
        }

        return deques;
    }
};
```

---

[View on GeeksforGeeks](https://practice.geeksforgeeks.org/problems/minimum-deques-to-sort-an-array/1)