/**
 * Title: Longest Chain under k-Dimensional Dominance
 * Description: For points p_0..p_{n-1} in k dimensions, dp[i] = length of the longest chain
 *   ending at p_i where each point is strictly smaller than the next in every coordinate.
 *   chain_lengths_kd (any k) uses bitsets: below[t] = points strictly dominated by t,
 *   built by one sweep per coordinate. Points are then processed in lexicographic order
 *   (dominated points come first); a point meeting chain level v also meets every lower
 *   level, so its level is found by binary search over the level bitsets. Level bitsets
 *   reuse the slots of points already processed, so memory stays n^2 bits.
 *   longest_chain_2d is the usual O(n log n) reduction to LIS.
 * Usage:
 *   vector<vector<int>> pts(n, vector<int>(k));
 *   vector<int> dp = chain_lengths_kd(pts);      // max(dp) = longest chain
 *   int len = longest_chain_2d(xs, ys);           // strict in both coordinates
 * Complexity: chain_lengths_kd O((k + log n) n^2 / 64) time, n^2 / 8 bytes;
 *   longest_chain_2d O(n log n).
 * Notes: n = 30000 needs about 110 MB for the bitsets. For k = 3 and large n, CDQ divide
 *   and conquer with a Fenwick tree (O(n log^2 n)) is the alternative.
 * Source: idea from ttamx/icpc-book (kd-lis).
 */
#pragma once
#include "dp/lis.h"
#include <cassert>

using ull = unsigned long long;

template <class T>
vector<int> chain_lengths_kd(const vector<vector<T>>& p) {
    int n = (int)p.size(), k = n ? (int)p[0].size() : 0, w = (n + 63) / 64;
    vector<int> ord(n);  // ord[t] = point with lexicographic rank t; bits index ranks
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int i, int j) { return p[i] < p[j]; });
    vector<ull> bits((size_t)n * w, ~0ULL);  // row t: ranks dominated by rank t (so far)
    auto row = [&](int t) { return bits.data() + (size_t)t * w; };
    vector<int> by(n);
    vector<ull> smaller(w);
    for (int d = 0; d < k; d++) {
        iota(by.begin(), by.end(), 0);
        sort(by.begin(), by.end(), [&](int a, int b) { return p[ord[a]][d] < p[ord[b]][d]; });
        fill(smaller.begin(), smaller.end(), 0);  // ranks with a strictly smaller coordinate d
        for (int i = 0, j = 0; i < n; i = j) {
            while (j < n && p[ord[by[j]]][d] == p[ord[by[i]]][d]) j++;
            for (int t = i; t < j; t++) {
                ull* r = row(by[t]);
                for (int x = 0; x < w; x++) r[x] &= smaller[x];
            }
            for (int t = i; t < j; t++) smaller[by[t] >> 6] |= 1ULL << (by[t] & 63);
        }
    }
    vector<int> dp(n);
    int levels = 0;  // level v (chain length v + 1) is stored in row(v); v < levels <= t
    for (int t = 0; t < n; t++) {
        const ull* dom = row(t);
        auto meets = [&](int v) {
            const ull* lv = row(v);
            for (int x = 0; x < w; x++)
                if (dom[x] & lv[x]) return true;
            return false;
        };
        int lo = 0, hi = levels;  // number of levels met: largest m with meets(m - 1)
        while (lo < hi) {
            int mid = (lo + hi + 1) / 2;
            if (meets(mid - 1)) lo = mid;
            else hi = mid - 1;
        }
        dp[ord[t]] = lo + 1;
        if (lo == levels) {  // a new level reuses the row of rank `levels` <= t (no longer read)
            assert(levels <= t);
            fill(row(levels), row(levels) + w, 0);
            levels++;
        }
        row(lo)[t >> 6] |= 1ULL << (t & 63);
    }
    return dp;
}

template <class T>
int longest_chain_2d(const vector<T>& xs, const vector<T>& ys) {
    int n = (int)xs.size();
    vector<int> ord(n);
    iota(ord.begin(), ord.end(), 0);
    // x ascending; equal x by y descending, so two points with the same x never chain
    sort(ord.begin(), ord.end(), [&](int i, int j) { return xs[i] != xs[j] ? xs[i] < xs[j] : ys[i] > ys[j]; });
    vector<T> seq(n);
    for (int i = 0; i < n; i++) seq[i] = ys[ord[i]];
    return (int)lis(seq).size();
}
