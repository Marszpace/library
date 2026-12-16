/**
 * Title: Prefix Sums (1D and 2D)
 * Description: Static range sums after O(n) / O(nm) preprocessing.
 *   Ranges are half-open: sum(l, r) = a[l] + ... + a[r-1].
 * Usage:
 *   PrefixSum<long long> ps(a);                 // a: vector<T>
 *   ps.sum(l, r);                               // 0 if l == r
 *   PrefixSum2D<long long> ps2(grid);           // grid: vector<vector<T>>, n x m
 *   ps2.sum(x1, y1, x2, y2);                    // rows [x1, x2), columns [y1, y2)
 * Complexity: build O(n) / O(nm); query O(1).
 * Notes: Use a wide enough T (long long, or a modint) for the totals, not just the values.
 */
#pragma once
#include <cassert>

template <class T>
struct PrefixSum {
    vector<T> pre;  // pre[i] = a[0] + ... + a[i-1]

    PrefixSum(const vector<T>& a) : pre(a.size() + 1, T(0)) {
        for (size_t i = 0; i < a.size(); i++) pre[i + 1] = pre[i] + a[i];
    }
    T sum(int l, int r) const {
        assert(0 <= l && l <= r && r < (int)pre.size());
        return pre[r] - pre[l];
    }
};

template <class T>
struct PrefixSum2D {
    vector<vector<T>> pre;  // pre[i][j] = sum of grid[0..i)[0..j)

    PrefixSum2D(const vector<vector<T>>& g) {
        int n = (int)g.size(), m = n ? (int)g[0].size() : 0;
        pre.assign(n + 1, vector<T>(m + 1, T(0)));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                pre[i + 1][j + 1] = g[i][j] + pre[i][j + 1] + pre[i + 1][j] - pre[i][j];
            }
        }
    }
    T sum(int x1, int y1, int x2, int y2) const {
        assert(0 <= x1 && x1 <= x2 && x2 < (int)pre.size());
        assert(0 <= y1 && y1 <= y2 && y2 < (int)pre[0].size());
        return pre[x2][y2] - pre[x1][y2] - pre[x2][y1] + pre[x1][y1];
    }
};
