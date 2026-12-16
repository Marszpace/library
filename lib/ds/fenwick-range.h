/**
 * Title: Fenwick Tree with Range Add and Range Sum
 * Description: Two Fenwick trees: with b1 = sum of d[j] and b2 = sum of d[j] * j over the
 *   difference array d, prefix(r) = r * b1(r) - b2(r).
 * Usage:
 *   RangeFenwick<long long> fw(n);       // zeros; or fw(a)
 *   fw.add(l, r, v);                     // a[l..r) += v
 *   fw.sum(l, r);                        // a[l] + ... + a[r-1]
 *   fw.prefix(r);  fw.get(i);
 * Complexity: O(log n) per operation; build O(n).
 * Notes: Intermediate values reach about n * max|sum|, so T must be wide enough.
 */
#pragma once
#include "ds/fenwick-tree.h"
#include <cassert>

template <class T>
struct RangeFenwick {
    int n;
    FenwickTree<T> b1, b2;

    RangeFenwick(int n_ = 0) : n(n_), b1(n_ + 1), b2(n_ + 1) {}
    RangeFenwick(const vector<T>& a) : RangeFenwick((int)a.size()) {
        vector<T> d1(n + 1, T(0)), d2(n + 1, T(0));
        for (int i = 0; i < n; i++) {
            T d = a[i] - (i > 0 ? a[i - 1] : T(0));
            d1[i] += d;
            d2[i] += d * T(i);
        }
        b1 = FenwickTree<T>(d1), b2 = FenwickTree<T>(d2);
    }

    void add(int l, int r, T v) {
        assert(0 <= l && l <= r && r <= n);
        b1.add(l, v), b1.add(r, -v);
        b2.add(l, v * T(l)), b2.add(r, -v * T(r));
    }
    T prefix(int r) const { return b1.prefix(r) * T(r) - b2.prefix(r); }
    T sum(int l, int r) const { return prefix(r) - prefix(l); }
    T get(int i) const { return sum(i, i + 1); }
};
