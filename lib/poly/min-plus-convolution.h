/**
 * Title: Min-Plus Convolution (convex inputs)
 * Description: c[k] = min over i + j = k of a[i] + b[j].
 *   min_plus_convex_convex: both convex, so c is convex and its slopes are the merged
 *   slopes of a and b (a Minkowski sum).
 *   min_plus_convex_arbitrary: a convex, b anything. On row k the best j (index into b)
 *   is non-decreasing in k (the matrix a[k - j] + b[j] is Monge where defined), so a
 *   divide-and-conquer over rows with the valid column ranges finds every row's minimum.
 * Usage:
 *   vector<long long> c = min_plus_convex_convex(a, b);      // sizes >= 1
 *   vector<long long> d = min_plus_convex_arbitrary(a, b);   // a convex
 * Complexity: convex-convex O(n + m); convex-arbitrary O((n + m) log(n + m)).
 * Notes: Convex: a[i + 1] - a[i] <= a[i + 2] - a[i + 1].
 */
#pragma once
#include <cassert>

template <class T>
vector<T> min_plus_convex_convex(const vector<T>& a, const vector<T>& b) {
    int n = (int)a.size(), m = (int)b.size();
    assert(n >= 1 && m >= 1);
    vector<T> c(n + m - 1);
    c[0] = a[0] + b[0];
    for (int k = 1, i = 0, j = 0; k < n + m - 1; k++) {  // take the smaller next slope
        if (j == m - 1 || (i < n - 1 && a[i + 1] - a[i] < b[j + 1] - b[j])) {
            c[k] = c[k - 1] + (a[i + 1] - a[i]), i++;
        } else {
            c[k] = c[k - 1] + (b[j + 1] - b[j]), j++;
        }
    }
    return c;
}

template <class T>
vector<T> min_plus_convex_arbitrary(const vector<T>& a, const vector<T>& b) {
    int n = (int)a.size(), m = (int)b.size();
    assert(n >= 1 && m >= 1);
    vector<T> c(n + m - 1);
    // Rows k in [lo, hi) take their best j in [jlo, jhi]; row k may use j in [k - n + 1, k].
    auto rec = [&](auto&& self, int lo, int hi, int jlo, int jhi) -> void {
        if (lo >= hi) return;
        int k = (lo + hi) / 2;
        int from = max(jlo, k - n + 1), to = min(jhi, k), best = from;
        T best_val = a[k - from] + b[from];
        for (int j = from + 1; j <= to; j++) {
            T v = a[k - j] + b[j];
            if (v < best_val) best_val = v, best = j;
        }
        c[k] = best_val;
        self(self, lo, k, jlo, best);
        self(self, k + 1, hi, best, jhi);
    };
    rec(rec, 0, n + m - 1, 0, m - 1);
    return c;
}
