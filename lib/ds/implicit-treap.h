/**
 * Title: Implicit Treap (sequence with split / merge)
 * Description: Sequences stored as treaps keyed by position, in one node pool; a sequence is
 *   identified by its root (0 = empty). Supports split/merge, insert/erase anywhere, range
 *   fold, range apply of lazy tags and range reverse. L is a lazy spec as in LazySegTree
 *   (ds/monoids.h; LazyNone<M> wraps a plain monoid). op need not be commutative: every node
 *   also keeps the fold of its subtree in reverse order, so reverse stays correct.
 * Usage:
 *   ImplicitTreap<LazyAffineSum<mint>> tr;   // optional: tr.reserve(n + q)
 *   int root = tr.build(leaves);             // vector<T>, O(n)
 *   tr.insert(root, pos, x);  tr.erase(root, pos);         // root is updated in place
 *   tr.query(root, l, r);  tr.apply(root, l, r, f);  tr.reverse(root, l, r);
 *   tr.get(root, p);  tr.set(root, p, x);  tr.size(root);  tr.to_vector(root);
 *   auto [a, b] = tr.split(root, k);         // a = first k elements, b = the rest
 *   root = tr.merge(a, b);
 *   auto [lo, hi] = tr.split_by(root, [&](const T& v) { return v.sum < x; });  // sorted use:
 *                                            // lo = longest prefix with pred true
 * Complexity: expected O(log n) per operation; build O(n).
 * Notes: no beats (fail) support. Recursion depth is O(log n) expected.
 */
#pragma once
#include <cassert>

template <class L>
struct ImplicitTreap {
    using T = typename L::T;
    using F = typename L::F;
    struct Node {
        array<int, 2> ch;
        unsigned pri;
        int size;
        T val, sum, rsum;  // own value; fold of the subtree in order and in reverse order
        F lazy;            // pending for the children (already applied to this node)
        bool rev;          // children pending a reversal (this node's ch already swapped)
    };
    vector<Node> t;
    mt19937 rng{20260101};

    ImplicitTreap() { t.push_back(Node{{0, 0}, 0, 0, L::e(), L::e(), L::e(), L::id(), false}); }

    void reserve(int nodes) { t.reserve(nodes + 1); }

    int make(const T& x) {
        t.push_back(Node{{0, 0}, (unsigned)rng(), 1, x, x, x, L::id(), false});
        return (int)t.size() - 1;
    }

    // Linear-time build: a stack keeps the right spine of the treap built so far.
    int build(const vector<T>& a) {
        vector<int> spine;
        for (const T& x : a) {
            int v = make(x), last = 0;
            while (!spine.empty() && t[spine.back()].pri < t[v].pri) {
                last = spine.back();
                spine.pop_back();
                pull(last);
            }
            t[v].ch[0] = last;
            if (!spine.empty()) t[spine.back()].ch[1] = v;
            spine.push_back(v);
        }
        int root = 0;
        while (!spine.empty()) root = spine.back(), spine.pop_back(), pull(root);
        return root;
    }

    int size(int k) const { return t[k].size; }
    T all(int k) const { return t[k].sum; }

    int merge(int a, int b) {
        if (!a || !b) return a | b;
        if (t[a].pri > t[b].pri) {
            push(a);
            t[a].ch[1] = merge(t[a].ch[1], b);
            pull(a);
            return a;
        }
        push(b);
        t[b].ch[0] = merge(a, t[b].ch[0]);
        pull(b);
        return b;
    }

    // {first cnt elements, the rest}.
    pair<int, int> split(int k, int cnt) {
        if (!k) return {0, 0};
        push(k);
        int left = t[k].ch[0];
        if (t[left].size >= cnt) {
            auto [a, b] = split(left, cnt);
            t[k].ch[0] = b;
            pull(k);
            return {a, k};
        }
        auto [a, b] = split(t[k].ch[1], cnt - t[left].size - 1);
        t[k].ch[1] = a;
        pull(k);
        return {k, b};
    }

    // {longest prefix whose values satisfy pred, the rest}; pred must be true then false.
    template <class P>
    pair<int, int> split_by(int k, P pred) {
        if (!k) return {0, 0};
        push(k);
        if (pred(t[k].val)) {
            auto [a, b] = split_by(t[k].ch[1], pred);
            t[k].ch[1] = a;
            pull(k);
            return {k, b};
        }
        auto [a, b] = split_by(t[k].ch[0], pred);
        t[k].ch[0] = b;
        pull(k);
        return {a, k};
    }

    void insert(int& root, int pos, const T& x) {
        assert(0 <= pos && pos <= size(root));
        int v = make(x);
        auto [a, b] = split(root, pos);
        root = merge(merge(a, v), b);
    }

    void erase(int& root, int pos) {
        assert(0 <= pos && pos < size(root));
        auto [a, b, c] = split3(root, pos, pos + 1);
        root = merge(a, c);
    }

    T query(int& root, int l, int r) {
        auto [a, b, c] = split3(root, l, r);
        T res = t[b].sum;
        root = merge(merge(a, b), c);
        return res;
    }

    void apply(int& root, int l, int r, const F& f) {
        auto [a, b, c] = split3(root, l, r);
        apply_node(b, f);
        root = merge(merge(a, b), c);
    }

    void reverse(int& root, int l, int r) {
        auto [a, b, c] = split3(root, l, r);
        reverse_node(b);
        root = merge(merge(a, b), c);
    }

    T get(int& root, int p) { return query(root, p, p + 1); }

    void set(int& root, int p, const T& x) {
        auto [a, b, c] = split3(root, p, p + 1);
        t[b].val = x;
        pull(b);
        root = merge(merge(a, b), c);
    }

    vector<T> to_vector(int root) {
        vector<T> out;
        auto rec = [&](auto&& self, int k) -> void {
            if (!k) return;
            push(k);
            self(self, t[k].ch[0]);
            out.push_back(t[k].val);
            self(self, t[k].ch[1]);
        };
        rec(rec, root);
        return out;
    }

private:
    array<int, 3> split3(int root, int l, int r) {
        assert(0 <= l && l <= r && r <= size(root));
        auto [ab, c] = split(root, r);
        auto [a, b] = split(ab, l);
        return {a, b, c};
    }

    void pull(int k) {
        auto [l, r] = t[k].ch;
        t[k].size = t[l].size + 1 + t[r].size;
        t[k].sum = L::op(L::op(t[l].sum, t[k].val), t[r].sum);
        t[k].rsum = L::op(L::op(t[r].rsum, t[k].val), t[l].rsum);
    }

    void apply_node(int k, const F& f) {
        if (!k) return;
        t[k].val = L::apply(f, t[k].val);
        t[k].sum = L::apply(f, t[k].sum);
        t[k].rsum = L::apply(f, t[k].rsum);
        t[k].lazy = L::compose(f, t[k].lazy);
    }

    void reverse_node(int k) {
        if (!k) return;
        swap(t[k].ch[0], t[k].ch[1]);
        swap(t[k].sum, t[k].rsum);
        t[k].rev = !t[k].rev;
    }

    void push(int k) {
        if (t[k].rev) {
            reverse_node(t[k].ch[0]), reverse_node(t[k].ch[1]);
            t[k].rev = false;
        }
        apply_node(t[k].ch[0], t[k].lazy), apply_node(t[k].ch[1], t[k].lazy);
        t[k].lazy = L::id();
    }
};
