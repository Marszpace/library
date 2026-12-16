/**
 * Title: Segment Tree (generic monoid)
 * Description: Point update, range fold over any monoid (associative op with identity;
 *   op need not be commutative: query(l, r) = a[l] * a[l+1] * ... * a[r-1] in order).
 *   The monoid is a struct M with:
 *     using T;  static T e();  static T op(T a, T b);
 *   Ready-made monoids: ds/monoids.h (MonoidSum, MonoidMin, MonoidMax, MonoidAffine, ...).
 * Usage:
 *   struct M { using T = long long; static T e() { return 0; } static T op(T a, T b) { return a + b; } };
 *   SegTree<M> st(n);                 // all e(); or st(vector<T>) in O(n)
 *   st.set(p, x);  st.get(p);
 *   st.query(l, r);                   // fold of [l, r); e() if l == r
 *   st.all();                         // fold of everything
 *   st.max_right(l, pred);            // largest r with pred(query(l, r)) true
 *   st.min_left(r, pred);             // smallest l with pred(query(l, r)) true
 *   pred must be monotone (true, then false as the range grows) and pred(e()) == true.
 * Complexity: build O(n); set, query, max_right, min_left O(log n); get O(1).
 */
#pragma once
#include <cassert>

template <class M>
struct SegTree {
    using T = typename M::T;
    int n, size, log;
    vector<T> d;  // d[size + i] = a[i]; d[k] = op(d[2k], d[2k+1])

    SegTree(int n_ = 0) : SegTree(vector<T>(n_, M::e())) {}
    SegTree(const vector<T>& a) : n((int)a.size()), size(1), log(0) {
        while (size < n) size <<= 1, log++;
        d.assign(2 * size, M::e());
        for (int i = 0; i < n; i++) d[size + i] = a[i];
        for (int k = size - 1; k >= 1; k--) pull(k);
    }

    void set(int p, T x) {
        assert(0 <= p && p < n);
        p += size;
        d[p] = x;
        for (int i = 1; i <= log; i++) pull(p >> i);
    }
    T get(int p) const {
        assert(0 <= p && p < n);
        return d[p + size];
    }
    T all() const { return d[1]; }

    T query(int l, int r) const {
        assert(0 <= l && l <= r && r <= n);
        T left = M::e(), right = M::e();  // folds of the parts taken from each side
        for (l += size, r += size; l < r; l >>= 1, r >>= 1) {
            if (l & 1) left = M::op(left, d[l++]);
            if (r & 1) right = M::op(d[--r], right);
        }
        return M::op(left, right);
    }

    template <class P>
    int max_right(int l, P pred) const {
        assert(0 <= l && l <= n && pred(M::e()));
        if (l == n) return n;
        l += size;
        T acc = M::e();
        do {
            while (l % 2 == 0) l >>= 1;  // climb while l is a left child
            if (!pred(M::op(acc, d[l]))) {
                // The answer is inside node l: descend, preferring the left child.
                while (l < size) {
                    l = 2 * l;
                    if (pred(M::op(acc, d[l]))) acc = M::op(acc, d[l++]);
                }
                return l - size;
            }
            acc = M::op(acc, d[l++]);
        } while ((l & -l) != l);  // stop once l wraps to a power of two (whole suffix taken)
        return n;
    }

    template <class P>
    int min_left(int r, P pred) const {
        assert(0 <= r && r <= n && pred(M::e()));
        if (r == 0) return 0;
        r += size;
        T acc = M::e();
        do {
            r--;
            while (r > 1 && (r % 2)) r >>= 1;  // climb while r is a right child
            if (!pred(M::op(d[r], acc))) {
                while (r < size) {
                    r = 2 * r + 1;
                    if (pred(M::op(d[r], acc))) acc = M::op(d[r--], acc);
                }
                return r + 1 - size;
            }
            acc = M::op(d[r], acc);
        } while ((r & -r) != r);
        return 0;
    }

private:
    void pull(int k) { d[k] = M::op(d[2 * k], d[2 * k + 1]); }
};
