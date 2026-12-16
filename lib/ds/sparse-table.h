/**
 * Title: Sparse Table
 * Description: O(1) range queries for an idempotent associative op (min, max, gcd, and, or)
 *   on a static array: two overlapping power-of-two blocks cover [l, r).
 * Usage:
 *   SparseTable st(a, [](int x, int y) { return min(x, y); });
 *   st.query(l, r);                  // op over a[l..r), requires l < r
 * Complexity: build O(n log n) time and memory; query O(1).
 * Notes: Not for sums (not idempotent): use prefix sums or a disjoint sparse table.
 */
#pragma once
#include <cassert>

template <class T, class F>
struct SparseTable {
    F op;
    vector<vector<T>> t;  // t[k][i] = op over a[i, i + 2^k)

    SparseTable(const vector<T>& a, F f) : op(f), t(1, a) {
        int n = (int)a.size();
        for (int k = 1; (1 << k) <= n; k++) {
            t.emplace_back(n - (1 << k) + 1);
            for (int i = 0; i + (1 << k) <= n; i++) {
                t[k][i] = op(t[k - 1][i], t[k - 1][i + (1 << (k - 1))]);
            }
        }
    }
    T query(int l, int r) const {
        assert(0 <= l && l < r && r <= (int)t[0].size());
        int k = __lg(r - l);
        return op(t[k][l], t[k][r - (1 << k)]);
    }
};
