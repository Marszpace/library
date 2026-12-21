/**
 * Title: Divide and Conquer DP Optimization
 * Description: One layer of nxt[i] = min_{0 <= j < i} prev[j] + cost(j, i), for i = 0..n,
 *   when the (leftmost) optimal j is non-decreasing in i. That holds when cost satisfies the
 *   quadrangle inequality cost(a, c) + cost(b, d) <= cost(a, d) + cost(b, c) for
 *   a <= b <= c <= d (e.g. cost(j, i) = (sum of a[j..i))^2 with a >= 0, or any convex
 *   function of the segment sum). Entries equal to inf are unreachable and skipped.
 *   min_partition_cost splits [0, n) into exactly t nonempty segments for each t <= k.
 * Usage:
 *   auto cost = [&](int j, int i) -> long long { ... };   // segment [j, i), j < i
 *   vector<long long> nxt = dc_opt_layer(prev, cost);      // prev.size() = n + 1
 *   vector<long long> best = min_partition_cost<long long>(n, k, cost);
 *   best[t];                                // min total cost with exactly t segments, or inf
 * Complexity: dc_opt_layer O(n log n) cost calls; min_partition_cost O(k n log n).
 * Notes: inf defaults to numeric_limits<T>::max(); costs must not overflow when added to a
 *   finite prev value. For cost(j, i) needing O(1) evaluation, precompute prefix sums.
 *   Knuth (knuth-opt) is O(n^2) for interval DP; Aliens (aliens-trick) removes the k.
 */
#pragma once

template <class T, class Cost>
vector<T> dc_opt_layer(const vector<T>& prev, Cost cost, T inf = numeric_limits<T>::max()) {
    int n = (int)prev.size() - 1;
    vector<T> nxt(n + 1, inf);
    // nxt[lo..hi] with optimal j known to lie in [opt_lo, opt_hi]
    auto solve = [&](auto&& self, int lo, int hi, int opt_lo, int opt_hi) -> void {
        if (lo > hi) return;
        int mid = (lo + hi) / 2, best_j = opt_lo;
        for (int j = opt_lo; j <= min(mid - 1, opt_hi); j++) {
            if (prev[j] == inf) continue;
            T cand = prev[j] + cost(j, mid);
            if (cand < nxt[mid]) nxt[mid] = cand, best_j = j;
        }
        self(self, lo, mid - 1, opt_lo, best_j);
        self(self, mid + 1, hi, best_j, opt_hi);
    };
    solve(solve, 0, n, 0, n);
    return nxt;
}

template <class T, class Cost>
vector<T> min_partition_cost(int n, int k, Cost cost, T inf = numeric_limits<T>::max()) {
    vector<T> dp(n + 1, inf), best(k + 1, inf);
    dp[0] = 0;  // dp[i] = best split of [0, i) into t segments
    best[0] = n == 0 ? T(0) : inf;
    for (int t = 1; t <= k; t++) {
        dp = dc_opt_layer(dp, cost, inf);
        best[t] = dp[n];
    }
    return best;
}
