# Initial Arrangement of Cards

![Difficulty](https://img.shields.io/badge/Difficulty-Medium-yellow)

## Problem

Given **n** cards numbered from **1** to **n**, find an initial arrangement of these cards such that the following process removes the cards in the order 1, 2, 3, …, n.

Do the following for every number k from 1 to n:

- Move the first k cards one at a time. Each time, take the card from the front and place it at the back of the deck.
- After performing these k moves, remove the card at the front of the deck.
- The removed card must be equal to k. If it is, continue to the next value of k. Otherwise, the arrangement is invalid.

Return the initial arrangement of the cards.

 **Note:** Exactly one valid arrangement exists for every n.

 **Examples:** 

```
Input: n = 4
Output: [2, 1, 4, 3]
Explanation:
We initially have [2, 1, 4, 3]
Step1, we move the first card to the end. Deck now is: [1, 4, 3, 2]
Step2, we get 1. Hence we remove it. Deck now is: [4, 3, 2]
Step3, we move the 2 front cards one by one to the end ([4, 3, 2] -> [3, 2, 4] -> [2, 4, 3]). Deck now is: [2, 4, 3]
Step4, we get 2. Hence we remove it. Deck now is: [4, 3]
Step5, we move the first 3 cards, [4, 3] -> [3, 4] -> [4, 3] -> [3, 4]. Deck now is: [3, 4] 
Step6, we get 3. Hence we remove it. Deck now is: [4]. Finally, we're left with a single card and thus, we stop. 
``` ```
Input: n = 3
Output: [3, 1, 2]
Explanation:
We initially have [3, 1, 2]
Step1, we move the first card to the end. Deck now is: [1, 2, 3]
Step2, we get 1. Hence we remove it. Deck now is: [2, 3]
Step3, we move the 2 front cards one by one to the end ([2, 3] -> [3, 2] -> [2, 3]). Deck now is: [2, 3]
Step4, we get 2. Hence we remove it. Deck now is: [3]. Finally, we're left with single card and thus, we stop.
```

## Solution

**Language:** C++  
**Runtime:** N/A  
**Memory:** N/A  
**Submitted:** 2026-12-31T15:45:49.037Z  

```cpp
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
```

---

[View on GeeksforGeeks](https://practice.geeksforgeeks.org/problems/card-rotation5834/1)