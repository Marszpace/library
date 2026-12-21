/**
 * Title: Aliens Trick (Lagrangian relaxation, "WQS binary search")
 * Description: g(k) = min cost of a solution using exactly k items, where g is convex in k
 *   with integer slopes. Instead of tracking k in the DP, charge lambda per item:
 *   h(lambda) = min over solutions of cost + lambda * count. Then g(k) = h(lambda) - lambda k
 *   for every lambda whose optimal solutions include one with k items. With solve(lambda)
 *   returning h(lambda) and the SMALLEST count among optimal solutions, that count only
 *   decreases as lambda grows, and the smallest lambda with count <= k works.
 * Usage:
 *   auto solve = [&](long long lambda) -> pair<long long, long long> {
 *       ... DP of cost + lambda per item; on equal values keep the smaller count ...
 *       return {best_value, its_count};
 *   };
 *   long long ans = aliens_trick(k, lo, hi, solve);
 *   lo <= -(largest slope of g), hi >= -(smallest slope of g) (any wide range works, e.g.
 *   +-(max total cost + 1); solve must not overflow there).
 * Complexity: O(log(hi - lo)) calls to solve.
 * Notes: Example: split a[0..n) into exactly k segments minimizing sum of (segment sum)^2,
 *   a >= 0: solve runs dp[i] = min_j dp[j] + (pre[i] - pre[j])^2 + lambda (with a convex
 *   hull trick: O(n) per lambda) and counts segments, preferring fewer on ties. For a max
 *   problem (g concave) negate the costs. k must be achievable.
 */
#pragma once

template <class F>
long long aliens_trick(long long k, long long lo, long long hi, F solve) {
    while (lo < hi) {  // smallest lambda with count(lambda) <= k
        long long mid = lo + (hi - lo) / 2;  // floor of the midpoint, also for negatives
        if (solve(mid).second <= k) hi = mid;
        else lo = mid + 1;
    }
    return solve(lo).first - lo * k;
}
