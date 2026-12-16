/**
 * Title: Lazy Segment Tree (generic)
 * Description: Range apply + range fold. One struct L describes the node values (a monoid)
 *   and the tags (maps acting on values, closed under composition):
 *     using T;  static T e();  static T op(T a, T b);          // values: a monoid
 *     using F;  static F id();  static F compose(F f, F g);    // tags: compose = "f after g"
 *     static T apply(F f, T x);                                // apply tag f to a node value
 *   Requirements: apply(id(), x) == x, apply(f, op(a, b)) == op(apply(f, a), apply(f, b)),
 *   apply(compose(f, g), x) == apply(f, apply(g, x)). For sums the node must know its length:
 *   use SumLen from ds/monoids.h. Ready-made specs there: LazyAddSum, LazyAddMin, LazyAddMax,
 *   LazyAssignSum, LazyAssignMin, LazyAssignMax, LazyAffineSum.
 *   Segment tree beats (optional): if L also has  static bool fail(const T& x);  then apply
 *   may give up on an internal node whose summary cannot absorb the tag (it returns any T
 *   with fail(x) true). The tree then pushes the tag into both children and recomputes the
 *   node from them. apply must never fail on a leaf, and op must return non-failed nodes.
 *   Ready-made: LazyChminChmaxAddSum (range chmin/chmax/add/assign, sum/min/max), LazyModSum.
 * Usage:
 *   LazySegTree<LazyAddMin<long long>> st(a);     // a: vector<T>; or st(n) for all e()
 *   st.apply(l, r, f);                // a[i] = apply(f, a[i]) for i in [l, r)
 *   st.apply(p, f);  st.set(p, x);  st.get(p);
 *   st.query(l, r);  st.all();
 *   st.max_right(l, pred);  st.min_left(r, pred);    // same contract as SegTree
 *   using B = LazyChminChmaxAddSum<long long>;     // beats: leaves B::leaf(a[i])
 *   LazySegTree<B> bt(leaves);  bt.apply(l, r, B::chmin(x));  bt.query(l, r).sum;
 * Complexity: build O(n); every operation O(log n). With fail: amortized, depends on the spec
 *   (O(log^2 n) for chmin/chmax/add).
 * Notes: Start from real leaf values (e.g. zeros): applying "add" to an identity like
 *   LLONG_MAX overflows.
 */
#pragma once
#include <cassert>

template <class L>
struct LazySegTree {
    using T = typename L::T;
    using F = typename L::F;
    static constexpr bool beats = requires(const T& x) { { L::fail(x) } -> convertible_to<bool>; };
    int n, size, log;
    vector<T> d;   // node values (already include the node's own tag)
    vector<F> lz;  // tag still to be pushed to the children of internal node k

    LazySegTree(int n_ = 0) : LazySegTree(vector<T>(n_, L::e())) {}
    LazySegTree(const vector<T>& a) : n((int)a.size()), size(1), log(0) {
        while (size < n) size <<= 1, log++;
        d.assign(2 * size, L::e());
        lz.assign(size, L::id());
        for (int i = 0; i < n; i++) d[size + i] = a[i];
        for (int k = size - 1; k >= 1; k--) pull(k);
    }

    void set(int p, T x) {
        assert(0 <= p && p < n);
        p += size;
        for (int i = log; i >= 1; i--) push(p >> i);
        d[p] = x;
        for (int i = 1; i <= log; i++) pull(p >> i);
    }
    T get(int p) {
        assert(0 <= p && p < n);
        p += size;
        for (int i = log; i >= 1; i--) push(p >> i);
        return d[p];
    }
    T all() const { return d[1]; }

    T query(int l, int r) {
        assert(0 <= l && l <= r && r <= n);
        if (l == r) return L::e();
        l += size, r += size;
        push_boundaries(l, r);
        T left = L::e(), right = L::e();
        for (; l < r; l >>= 1, r >>= 1) {
            if (l & 1) left = L::op(left, d[l++]);
            if (r & 1) right = L::op(d[--r], right);
        }
        return L::op(left, right);
    }

    void apply(int p, F f) {
        assert(0 <= p && p < n);
        p += size;
        for (int i = log; i >= 1; i--) push(p >> i);
        d[p] = L::apply(f, d[p]);
        for (int i = 1; i <= log; i++) pull(p >> i);
    }
    void apply(int l, int r, F f) {
        assert(0 <= l && l <= r && r <= n);
        if (l == r) return;
        l += size, r += size;
        push_boundaries(l, r);
        for (int a = l, b = r; a < b; a >>= 1, b >>= 1) {
            if (a & 1) apply_node(a++, f);
            if (b & 1) apply_node(--b, f);
        }
        // Recompute the ancestors of the two boundary nodes.
        for (int i = 1; i <= log; i++) {
            if (((l >> i) << i) != l) pull(l >> i);
            if (((r >> i) << i) != r) pull((r - 1) >> i);
        }
    }

    template <class P>
    int max_right(int l, P pred) {
        assert(0 <= l && l <= n && pred(L::e()));
        if (l == n) return n;
        l += size;
        for (int i = log; i >= 1; i--) push(l >> i);
        T acc = L::e();
        do {
            while (l % 2 == 0) l >>= 1;
            if (!pred(L::op(acc, d[l]))) {
                while (l < size) {
                    push(l);
                    l = 2 * l;
                    if (pred(L::op(acc, d[l]))) acc = L::op(acc, d[l++]);
                }
                return l - size;
            }
            acc = L::op(acc, d[l++]);
        } while ((l & -l) != l);
        return n;
    }

    template <class P>
    int min_left(int r, P pred) {
        assert(0 <= r && r <= n && pred(L::e()));
        if (r == 0) return 0;
        r += size;
        for (int i = log; i >= 1; i--) push((r - 1) >> i);
        T acc = L::e();
        do {
            r--;
            while (r > 1 && (r % 2)) r >>= 1;
            if (!pred(L::op(d[r], acc))) {
                while (r < size) {
                    push(r);
                    r = 2 * r + 1;
                    if (pred(L::op(d[r], acc))) acc = L::op(d[r--], acc);
                }
                return r + 1 - size;
            }
            acc = L::op(d[r], acc);
        } while ((r & -r) != r);
        return 0;
    }

private:
    void pull(int k) { d[k] = L::op(d[2 * k], d[2 * k + 1]); }
    void apply_node(int k, const F& f) {
        d[k] = L::apply(f, d[k]);
        if (k < size) {
            lz[k] = L::compose(f, lz[k]);
            if constexpr (beats) {
                if (L::fail(d[k])) push(k), pull(k);  // the children absorb the tag instead
            }
        }
    }
    void push(int k) {
        apply_node(2 * k, lz[k]);
        apply_node(2 * k + 1, lz[k]);
        lz[k] = L::id();
    }
    // Push tags on the paths to the leaves l and r - 1 (only where the range boundary
    // cuts through a node), so the nodes touched afterwards hold correct values.
    void push_boundaries(int l, int r) {
        for (int i = log; i >= 1; i--) {
            if (((l >> i) << i) != l) push(l >> i);
            if (((r >> i) << i) != r) push((r - 1) >> i);
        }
    }
};
