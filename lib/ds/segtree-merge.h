/**
 * Title: Mergeable Segment Trees
 * Description: Many sparse segment trees over the same positions [0, n) in one node pool.
 *   A tree is a root id (0 = empty). merge combines two trees position-wise with op (leaves
 *   too), destroying both; split cuts a tree at a position. Typical use: small-to-large on
 *   trees (each vertex's tree is merged into its parent's), or sorting ranges.
 * Usage:
 *   MergeableSegTree<MonoidSum<long long>> ms(n);
 *   int a = ms.add(0, p, x);          // a[p] = op(a[p], x); returns the (new) root
 *   int c = ms.merge(a, b);           // a and b may no longer be used
 *   ms.query(c, l, r);
 *   auto [lo, hi] = ms.split(c, k);   // positions < k and >= k
 * Complexity: add, query, split O(log n); all merges together O(total nodes) = O(adds log n).
 */
#pragma once
#include <cassert>

template <class M>
struct MergeableSegTree {
    using T = typename M::T;
    int n;
    vector<int> lc = {0}, rc = {0};  // node 0: the empty tree
    vector<T> val = {M::e()};

    MergeableSegTree(int n_) : n(n_) {}

    int add(int root, int p, const T& x) {
        assert(0 <= p && p < n);
        return add_rec(root, 0, n, p, x);
    }
    int merge(int a, int b) { return merge_rec(a, b, 0, n); }
    T query(int root, int l, int r) const {
        assert(0 <= l && l <= r && r <= n);
        return query_rec(root, 0, n, l, r);
    }
    pair<int, int> split(int root, int k) {
        assert(0 <= k && k <= n);
        return split_rec(root, 0, n, k);
    }

private:
    int new_node() {
        lc.push_back(0), rc.push_back(0), val.push_back(M::e());
        return (int)val.size() - 1;
    }
    void pull(int k) { val[k] = M::op(val[lc[k]], val[rc[k]]); }
    int add_rec(int k, int l, int r, int p, const T& x) {
        if (k == 0) k = new_node();
        if (r - l == 1) {
            val[k] = M::op(val[k], x);
            return k;
        }
        int m = (l + r) / 2;
        if (p < m) {
            int c = add_rec(lc[k], l, m, p, x);
            lc[k] = c;
        } else {
            int c = add_rec(rc[k], m, r, p, x);
            rc[k] = c;
        }
        pull(k);
        return k;
    }
    int merge_rec(int a, int b, int l, int r) {
        if (a == 0 || b == 0) return a + b;
        if (r - l == 1) {
            val[a] = M::op(val[a], val[b]);
            return a;
        }
        int m = (l + r) / 2;
        int x = merge_rec(lc[a], lc[b], l, m), y = merge_rec(rc[a], rc[b], m, r);
        lc[a] = x, rc[a] = y;
        pull(a);
        return a;
    }
    T query_rec(int k, int l, int r, int ql, int qr) const {
        if (k == 0 || qr <= l || r <= ql) return M::e();
        if (ql <= l && r <= qr) return val[k];
        int m = (l + r) / 2;
        return M::op(query_rec(lc[k], l, m, ql, qr), query_rec(rc[k], m, r, ql, qr));
    }
    pair<int, int> split_rec(int k, int l, int r, int cut) {
        if (k == 0) return {0, 0};
        if (cut <= l) return {0, k};
        if (r <= cut) return {k, 0};
        int m = (l + r) / 2;
        int other = new_node();  // the part >= cut gets a fresh copy of this node
        if (cut <= m) {
            auto [a, b] = split_rec(lc[k], l, m, cut);
            lc[k] = a;
            lc[other] = b, rc[other] = rc[k], rc[k] = 0;
        } else {
            auto [a, b] = split_rec(rc[k], m, r, cut);
            rc[k] = a, rc[other] = b;
        }
        pull(k), pull(other);
        return {lc[k] || rc[k] ? k : 0, lc[other] || rc[other] ? other : 0};
    }
};
