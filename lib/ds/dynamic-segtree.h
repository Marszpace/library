/**
 * Title: Dynamic (Sparse) Segment Tree
 * Description: Segment tree over positions [0, n) with n up to ~4e18, creating nodes only
 *   on the paths of updated positions. Untouched positions hold e().
 * Usage:
 *   DynamicSegTree<MonoidAffine<mint>> st(1000000000000000000LL);
 *   st.set(p, x);  st.get(p);
 *   st.query(l, r);                   // fold of [l, r) in order
 *   st.reserve(q * 62);               // optional: avoid reallocation
 * Complexity: O(log n) per operation; O(log n) new nodes per set.
 */
#pragma once
#include <cassert>

template <class M>
struct DynamicSegTree {
    using T = typename M::T;
    long long n;
    vector<array<int, 2>> ch;  // children, -1 = absent (all e())
    vector<T> val;

    DynamicSegTree(long long n_) : n(n_) { new_node(); }

    void reserve(int nodes) { ch.reserve(nodes), val.reserve(nodes); }

    void set(long long p, const T& x) {
        assert(0 <= p && p < n);
        vector<int> path;
        int k = 0;
        long long l = 0, r = n;
        while (r - l > 1) {
            path.push_back(k);
            long long m = l + (r - l) / 2;
            int side = p >= m;
            if (side) l = m;
            else r = m;
            if (ch[k][side] == -1) {
                int c = new_node();  // may reallocate: index again below
                ch[k][side] = c;
            }
            k = ch[k][side];
        }
        val[k] = x;
        for (int i = (int)path.size() - 1; i >= 0; i--) {
            int u = path[i];
            val[u] = M::op(value(ch[u][0]), value(ch[u][1]));
        }
    }

    T get(long long p) const { return query(p, p + 1); }

    T query(long long l, long long r) const {
        assert(0 <= l && l <= r && r <= n);
        return query_rec(0, 0, n, l, r);
    }

private:
    int new_node() {
        ch.push_back({-1, -1}), val.push_back(M::e());
        return (int)val.size() - 1;
    }
    T value(int k) const { return k == -1 ? M::e() : val[k]; }
    T query_rec(int k, long long l, long long r, long long ql, long long qr) const {
        if (k == -1 || qr <= l || r <= ql) return M::e();
        if (ql <= l && r <= qr) return val[k];
        long long m = l + (r - l) / 2;
        return M::op(query_rec(ch[k][0], l, m, ql, qr), query_rec(ch[k][1], m, r, ql, qr));
    }
};
