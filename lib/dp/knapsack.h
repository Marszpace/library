/**
 * Title: Knapsack Variants
 * Description:
 *   bounded_knapsack: item i has weight w_i >= 0, value v_i and c_i copies; best[x] = max
 *     value with total weight <= x. For each residue mod w_i the update is a sliding-window
 *     maximum (monotone deque), so an item costs O(cap) whatever its count.
 *   subset_sums: which totals in [0, cap] are sums of a sub-multiset. Three or more copies
 *     of x are reduced to one or two copies plus copies of 2x (same reachable multiples),
 *     leaving O(sqrt S) items; each is one shift-or on a packed bitset.
 *   knapsack_by_value: 0/1 knapsack for a huge capacity but a small total value V:
 *     min weight per value, then the best value that fits.
 * Usage:
 *   vector<long long> best = bounded_knapsack(w, v, c, cap);   // vectors of long long
 *   vector<bool> ok = subset_sums(weights, cap);                  // weights >= 0 (ints)
 *   long long b = knapsack_by_value(w, v, cap);                   // v >= 0, sum v small
 * Complexity: bounded O(n cap); subset_sums O(cap sqrt(S) / 64 + cap) with S = sum of
 *   weights; by_value O(n V).
 */
#pragma once
#include <cassert>

inline vector<long long> bounded_knapsack(const vector<long long>& w, const vector<long long>& v,
                                          const vector<long long>& c, int cap) {
    vector<long long> best(cap + 1, 0), cur(cap + 1);
    vector<pair<long long, long long>> dq(cap + 1);  // (k, best[r + k w] - k v), values decrease
    for (size_t i = 0; i < w.size(); i++) {
        assert(w[i] >= 0 && c[i] >= 0);
        if (w[i] == 0) {  // free item: take every copy if it helps
            for (auto& x : best) x += max(0LL, v[i]) * c[i];
            continue;
        }
        if (w[i] > cap) continue;
        long long wi = w[i];
        cur = best;
        for (long long r = 0; r < wi; r++) {
            int head = 0, tail = 0;
            for (long long k = 0; r + k * wi <= cap; k++) {
                long long val = best[r + k * wi] - k * v[i];
                while (tail > head && dq[tail - 1].second <= val) tail--;
                dq[tail++] = {k, val};
                while (dq[head].first < k - c[i]) head++;  // use at most c_i copies
                cur[r + k * wi] = dq[head].second + k * v[i];
            }
        }
        swap(best, cur);
    }
    return best;
}

inline vector<bool> subset_sums(const vector<int>& weights, int cap) {
    using u64 = unsigned long long;
    vector<long long> cnt(cap + 1, 0);
    for (int x : weights) {
        assert(x >= 0);
        if (x >= 1 && x <= cap) cnt[x]++;
    }
    int w = cap / 64 + 1;
    vector<u64> bits(w, 0);
    bits[0] = 1;
    for (int x = 1; x <= cap; x++) {
        if (cnt[x] == 0) continue;
        if (cnt[x] > 2) {  // keep 1 or 2 copies of x, move the rest as pairs to 2x
            long long pairs = (cnt[x] - 1) / 2;
            cnt[x] -= 2 * pairs;
            if (2LL * x <= cap) cnt[2 * x] += pairs;
        }
        int q = x / 64, r = x % 64;
        for (long long rep = 0; rep < cnt[x]; rep++) {
            for (int i = w - 1; i >= q; i--) {  // bits |= bits << x, high words first
                u64 shifted = bits[i - q] << r;
                if (r && i - q - 1 >= 0) shifted |= bits[i - q - 1] >> (64 - r);
                bits[i] |= shifted;
            }
        }
    }
    vector<bool> res(cap + 1);
    for (int s = 0; s <= cap; s++) res[s] = bits[s >> 6] >> (s & 63) & 1;
    return res;
}

inline long long knapsack_by_value(const vector<long long>& w, const vector<long long>& v, long long cap) {
    long long total = 0;
    for (long long x : v) assert(x >= 0), total += x;
    const long long inf = LLONG_MAX / 2;
    vector<long long> min_w(total + 1, inf);  // min weight reaching exactly this value
    min_w[0] = 0;
    long long reach = 0;
    for (size_t i = 0; i < w.size(); i++) {
        reach += v[i];
        for (long long val = reach; val >= v[i]; val--)
            if (min_w[val - v[i]] != inf) min_w[val] = min(min_w[val], min_w[val - v[i]] + w[i]);
    }
    for (long long val = total; val >= 0; val--)
        if (min_w[val] <= cap) return val;
    return 0;
}
