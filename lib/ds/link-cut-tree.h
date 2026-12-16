/**
 * Title: Link-Cut Tree
 * Description: Dynamic forest on vertices 0..n-1 with values on vertices: link and cut edges,
 *   connectivity, LCA under a chosen root, and fold / lazy apply along the path u -> v.
 *   L is a lazy spec as in LazySegTree (ds/monoids.h; LazyNone<M> wraps a plain monoid);
 *   op need not be commutative (path folds are in order from u to v).
 * Usage:
 *   LinkCutTree<LazyNone<MonoidSum<long long>>> lct(a);     // a: vector<T>; or lct(n)
 *   lct.link(u, v);  lct.cut(u, v);  lct.connected(u, v);
 *   lct.query(u, v);                  // fold of the values on the path u -> v
 *   lct.apply(u, v, f);               // every value on the path: x = apply(f, x)
 *   lct.get(v);  lct.set(v, x);
 *   lct.lca(r, u, v);                 // LCA of u and v in their tree rooted at r
 * Complexity: amortized O(log n) per operation.
 * Notes: link requires u, v in different trees; cut requires the edge u-v to exist.
 *   For values on edges, add a vertex per edge and link u - e - v. No beats (fail) support.
 */
#pragma once
#include <cassert>

template <class L>
struct LinkCutTree {
    using T = typename L::T;
    using F = typename L::F;
    struct Node {
        array<int, 2> ch;
        int p;             // splay parent, or path-parent if this is a splay root
        T val, sum, rsum;  // own value; fold of its splay subtree in order and reversed
        F lazy;            // pending for the children (already applied to this node)
        bool rev;          // children pending a reversal (this node's ch already swapped)
    };
    vector<Node> t;  // vertex v is node v + 1; node 0 is null

    LinkCutTree(int n) : LinkCutTree(vector<T>(n, L::e())) {}
    LinkCutTree(const vector<T>& a) {
        t.push_back(Node{{0, 0}, 0, L::e(), L::e(), L::e(), L::id(), false});
        for (const T& x : a) t.push_back(Node{{0, 0}, 0, x, x, x, L::id(), false});
    }

    void link(int u, int v) {
        u++, v++;
        reroot(u);
        assert(find_root(v) != u);
        t[u].p = v;
    }

    void cut(int u, int v) {
        u++, v++;
        reroot(u);
        access(v);
        assert(t[v].ch[0] == u && t[u].ch[1] == 0);  // the edge u-v exists
        t[v].ch[0] = t[u].p = 0;
        pull(v);
    }

    bool connected(int u, int v) { return find_root(u + 1) == find_root(v + 1); }

    int lca(int r, int u, int v) {
        assert(connected(r, u) && connected(r, v));
        reroot(r + 1);
        access(u + 1);
        return access(v + 1) - 1;
    }

    T query(int u, int v) {
        assert(connected(u, v));
        expose_path(u + 1, v + 1);
        return t[v + 1].sum;
    }

    void apply(int u, int v, const F& f) {
        assert(connected(u, v));
        expose_path(u + 1, v + 1);
        apply_node(v + 1, f);
    }

    T get(int v) {
        splay(v + 1);
        return t[v + 1].val;
    }

    void set(int v, const T& x) {
        splay(++v);
        t[v].val = x;
        pull(v);
    }

private:
    bool is_splay_root(int x) const {
        int p = t[x].p;
        return p == 0 || (t[p].ch[0] != x && t[p].ch[1] != x);
    }
    int side(int x) const { return t[t[x].p].ch[1] == x; }

    void pull(int x) {
        auto [l, r] = t[x].ch;
        t[x].sum = L::op(L::op(t[l].sum, t[x].val), t[r].sum);
        t[x].rsum = L::op(L::op(t[r].rsum, t[x].val), t[l].rsum);
    }

    void apply_node(int x, const F& f) {
        if (!x) return;
        t[x].val = L::apply(f, t[x].val);
        t[x].sum = L::apply(f, t[x].sum);
        t[x].rsum = L::apply(f, t[x].rsum);
        t[x].lazy = L::compose(f, t[x].lazy);
    }

    void reverse_node(int x) {
        if (!x) return;
        swap(t[x].ch[0], t[x].ch[1]);
        swap(t[x].sum, t[x].rsum);
        t[x].rev = !t[x].rev;
    }

    void push(int x) {
        if (t[x].rev) {
            reverse_node(t[x].ch[0]), reverse_node(t[x].ch[1]);
            t[x].rev = false;
        }
        apply_node(t[x].ch[0], t[x].lazy), apply_node(t[x].ch[1], t[x].lazy);
        t[x].lazy = L::id();
    }

    void rotate(int x) {
        int y = t[x].p, z = t[y].p, d = side(x);
        if (!is_splay_root(y)) t[z].ch[side(y)] = x;
        t[x].p = z;
        int b = t[x].ch[!d];
        t[y].ch[d] = b;
        if (b) t[b].p = y;
        t[x].ch[!d] = y;
        t[y].p = x;
        pull(y), pull(x);
    }

    void splay(int x) {
        static vector<int> stk;  // push pending tags from the splay root down to x
        stk.push_back(x);
        for (int y = x; !is_splay_root(y); y = t[y].p) stk.push_back(t[y].p);
        while (!stk.empty()) push(stk.back()), stk.pop_back();
        while (!is_splay_root(x)) {
            int y = t[x].p;
            if (!is_splay_root(y)) rotate(side(x) == side(y) ? y : x);
            rotate(x);
        }
    }

    // Makes root..x the preferred path, with x at the top of its splay tree.
    // Returns the last vertex where the path switched splay trees (used by lca).
    int access(int x) {
        int last = 0;
        for (int y = x; y; y = t[y].p) {
            splay(y);
            t[y].ch[1] = last;
            pull(y);
            last = y;
        }
        splay(x);
        return last;
    }

    void reroot(int x) {
        access(x);
        reverse_node(x);
    }

    int find_root(int x) {
        access(x);
        while (true) {
            push(x);
            if (!t[x].ch[0]) break;
            x = t[x].ch[0];
        }
        splay(x);
        return x;
    }

    // Afterwards the splay tree of v holds exactly the path u -> v, in order.
    void expose_path(int u, int v) {
        reroot(u);
        access(v);
    }
};
