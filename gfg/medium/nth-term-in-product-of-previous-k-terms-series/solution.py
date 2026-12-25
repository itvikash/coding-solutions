class Solution:
    def findNthTerm(self, n, arr):
        MOD = 10**9 + 7
        k = len(arr)
        F = [0] * (n + 1)

        curr_prod = 1
        for i in range(k):
            F[i] = arr[i] % MOD
            curr_prod = (curr_prod * F[i]) % MOD

        F[k] = curr_prod

        for i in range(k + 1, n + 1):
            sq = (F[i - 1] * F[i - 1]) % MOD
            inv = pow(F[i - k - 1], MOD - 2, MOD)
            F[i] = (sq * inv) % MOD

        return F[n]