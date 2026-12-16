/**
 * Title: Persistent Segment Tree
 * Description: Point-update / range-fold segment tree over a monoid where every update
 *   returns a new version (a root id) and leaves the old ones intact; versions share
 *   unchanged nodes. With counts (MonoidSum) over compressed values, the difference of two
 *   prefix versions answers k-th smallest in a range.
 * Usage:
 *   PersistentSegTree<MonoidSum<int>> pst(n);   // positions [0, n)
 *   int v0 = pst.build(a);                       // or pst.build(vector<T>(n, e))
 *   int v1 = pst.set(v0, p, x);                  // new version; v0 still valid
 *   pst.query(v1, l, r);  pst.get(v1, p);
 *   // k-th smallest (0-based) in a[l, r): roots[i] = counts of a[0, i) over values
 *   pst.kth(roots[l], roots[r], k);              // position p (= compressed value)
 * Complexity: build O(n); set, query, kth O(log n) time; set adds O(log n) nodes.
 */
#pragma once
#include <cassert>

template <class M>
struct PersistentSegTree {
    using T = typename M::T;
    int n;
    vector<int> lc, rc;
    vector<T> val;

    PersistentSegTree(int n_) : n(n_) {}

    int build(const vector<T>& a) {
        assert((int)a.size() == n);
        return build_rec(a, 0, n);
    }
    int set(int root, int p, const T& x) {
        assert(0 <= p && p < n);
        return set_rec(root, 0, n, p, x);
    }
    T get(int root, int p) const { return query(root, p, p + 1); }
    T query(int root, int l, int r) const {
        assert(0 <= l && l <= r && r <= n);
        return query_rec(root, 0, n, l, r);
    }

    // Smallest p such that the sum of (hi - lo) over [0, p] exceeds k, i.e. the position of
    // the k-th unit (0-based) of the difference of two count versions; n if none.
    int kth(int lo, int hi, T k) const {
        if (n == 0 || val[hi] - val[lo] <= k) return n;
        int l = 0, r = n;
        while (r - l > 1) {
            int m = (l + r) / 2;
            T left = val[lc[hi]] - val[lc[lo]];
            if (k < left) hi = lc[hi], lo = lc[lo], r = m;
            else k -= left, hi = rc[hi], lo = rc[lo], l = m;
        }
        return l;
    }

private:
    int node(int l, int r, const T& v) {
        lc.push_back(l), rc.push_back(r), val.push_back(v);
        return (int)val.size() - 1;
    }
    int build_rec(const vector<T>& a, int l, int r) {
        if (r - l <= 1) return node(-1, -1, l < r ? a[l] : M::e());
        int m = (l + r) / 2;
        int x = build_rec(a, l, m), y = build_rec(a, m, r);
        return node(x, y, M::op(val[x], val[y]));
    }
    int set_rec(int k, int l, int r, int p, const T& x) {
        if (r - l == 1) return node(-1, -1, x);
        int m = (l + r) / 2;
        int x0 = lc[k], y0 = rc[k];
        if (p < m) x0 = set_rec(x0, l, m, p, x);
        else y0 = set_rec(y0, m, r, p, x);
        return node(x0, y0, M::op(val[x0], val[y0]));
    }
    T query_rec(int k, int l, int r, int ql, int qr) const {
        if (qr <= l || r <= ql) return M::e();
        if (ql <= l && r <= qr) return val[k];
        int m = (l + r) / 2;
        return M::op(query_rec(lc[k], l, m, ql, qr), query_rec(rc[k], m, r, ql, qr));
    }
};
