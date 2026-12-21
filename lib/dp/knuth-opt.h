/**
 * Title: Knuth's DP Optimization (interval DP)
 * Description: dp[l][r] = min_{l < m < r} dp[l][m] + dp[m][r] + cost(l, r) over intervals
 *   [l, r) of n elements, with dp[i][i + 1] = 0. If cost is monotone on inclusion and
 *   satisfies the quadrangle inequality, the optimal split opt[l][r] lies between
 *   opt[l][r - 1] and opt[l + 1][r], so each diagonal costs O(n) in total.
 *   Typical uses: merging adjacent piles (cost = sum of the interval), optimal binary
 *   search trees, cutting a stick at given points.
 * Usage:
 *   auto cost = [&](int l, int r) -> long long { return pre[r] - pre[l]; };
 *   vector<vector<long long>> dp = knuth_interval_dp<long long>(n, cost);
 *   dp[0][n];                                  // answer for the whole range
 * Complexity: O(n^2) time and memory.
 * Notes: Leaves cost 0; for other leaf values add them to every interval's cost or adapt
 *   the base case below. Without the conditions the split window is wrong: use the
 *   plain O(n^3) recurrence.
 */
#pragma once
#include <cassert>

template <class T, class Cost>
vector<vector<T>> knuth_interval_dp(int n, Cost cost) {
    vector<vector<T>> dp(n + 1, vector<T>(n + 1, T(0)));
    vector<vector<int>> opt(n + 1, vector<int>(n + 1, 0));
    for (int i = 0; i < n; i++) opt[i][i + 1] = i + 1;  // base: single elements
    for (int len = 2; len <= n; len++) {
        for (int l = 0, r = len; r <= n; l++, r++) {
            int from = max(l + 1, opt[l][r - 1]), to = min(r - 1, opt[l + 1][r]);
            T best = 0;
            int arg = -1;
            for (int m = from; m <= to; m++) {
                T cand = dp[l][m] + dp[m][r];
                if (arg == -1 || cand < best) best = cand, arg = m;
            }
            assert(arg != -1 && "knuth_interval_dp: cost violates the Knuth conditions");
            dp[l][r] = best + cost(l, r);
            opt[l][r] = arg;
        }
    }
    return dp;
}
