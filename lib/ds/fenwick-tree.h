/**
 * Title: Fenwick Tree (Binary Indexed Tree)
 * Description: Point add and prefix / range sums over a commutative group (usually +).
 *   lower_bound finds the first prefix reaching a value (all values must be >= 0).
 * Usage:
 *   FenwickTree<long long> fw(n);        // zeros; or fw(a) to build from a vector in O(n)
 *   fw.add(i, v);                        // a[i] += v
 *   fw.prefix(r);                        // a[0] + ... + a[r-1]
 *   fw.sum(l, r);                        // a[l] + ... + a[r-1]
 *   fw.get(i);                           // a[i]
 *   fw.lower_bound(x);                   // smallest i with prefix(i + 1) >= x, n if none
 * Complexity: build O(n); add, prefix, sum, get, lower_bound O(log n).
 */
#pragma once
#include <cassert>

template <class T>
struct FenwickTree {
    int n;
    vector<T> t;  // 1-based: t[i] = sum of a[i - lowbit(i), i)

    FenwickTree(int n_ = 0) : n(n_), t(n_ + 1, T(0)) {}
    FenwickTree(const vector<T>& a) : n((int)a.size()), t(a.size() + 1, T(0)) {
        for (int i = 1; i <= n; i++) {
            t[i] += a[i - 1];
            int j = i + (i & -i);
            if (j <= n) t[j] += t[i];
        }
    }

    void add(int i, T v) {
        assert(0 <= i && i < n);
        for (i++; i <= n; i += i & -i) t[i] += v;
    }
    T prefix(int r) const {
        assert(0 <= r && r <= n);
        T s = T(0);
        for (; r > 0; r -= r & -r) s += t[r];
        return s;
    }
    T sum(int l, int r) const {
        assert(l <= r);
        return prefix(r) - prefix(l);
    }
    T get(int i) const { return sum(i, i + 1); }

    int lower_bound(T x) const {
        // Descend the implicit tree: pos is the largest index with prefix(pos) < x.
        int pos = 0;
        for (int step = n ? 1 << __lg(n) : 0; step > 0; step >>= 1) {
            if (pos + step <= n && t[pos + step] < x) {
                pos += step;
                x -= t[pos];
            }
        }
        return pos;
    }
};
