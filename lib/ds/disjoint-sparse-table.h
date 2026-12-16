/**
 * Title: Disjoint Sparse Table
 * Description: O(1) range folds on a static array for any monoid (no idempotence or
 *   inverse needed, op need not be commutative). Level h stores, for each block of size
 *   2^(h+1), suffix folds of its left half and prefix folds of its right half; a query
 *   [l, r) uses the level where l and r - 1 first fall into different halves.
 * Usage:
 *   DisjointSparseTable<MonoidAffine<mint>> dst(fs);   // monoid as for SegTree
 *   dst.query(l, r);                                   // a[l] * ... * a[r-1]; e() if l == r
 * Complexity: build O(n log n) time and memory; query O(1).
 */
#pragma once
#include <cassert>

template <class M>
struct DisjointSparseTable {
    using T = typename M::T;
    int n;
    vector<T> a;
    vector<vector<T>> t;  // t[h][i]: fold from i to the middle of its 2^(h+1) block

    DisjointSparseTable(const vector<T>& a_) : n((int)a_.size()), a(a_) {
        int levels = 1;
        while ((1 << levels) < n) levels++;
        t.assign(levels, vector<T>(n));
        for (int h = 0; h < levels; h++) {
            int half = 1 << h;
            for (int mid = half; mid < n + half; mid += 2 * half) {
                // left half [mid - half, mid): suffix folds ending at mid
                if (mid - 1 < n) {
                    t[h][mid - 1] = a[mid - 1];
                    for (int i = mid - 2; i >= mid - half; i--) t[h][i] = M::op(a[i], t[h][i + 1]);
                }
                // right half [mid, mid + half): prefix folds starting at mid
                if (mid < n) {
                    t[h][mid] = a[mid];
                    for (int i = mid + 1; i < min(n, mid + half); i++) t[h][i] = M::op(t[h][i - 1], a[i]);
                }
            }
        }
    }

    T query(int l, int r) const {
        assert(0 <= l && l <= r && r <= n);
        if (l == r) return M::e();
        if (r - l == 1) return a[l];
        int h = 31 - __builtin_clz(l ^ (r - 1));  // highest bit where l and r - 1 differ
        return M::op(t[h][l], t[h][r - 1]);
    }
};
