#include "test-utils.h"
#include "math/modint.h"
#include "ds/monoids.h"
#include "ds/link-cut-tree.h"

using mint = Mint<998244353>;
using F = pair<mint, mint>;

// Brute-force forest.
struct Forest {
    int n;
    vector<set<int>> adj;
    Forest(int n_) : n(n_), adj(n_) {}
    vector<int> path(int u, int v) const {  // u ... v, empty if disconnected
        vector<int> par(n, -2);
        vector<int> st = {u};
        par[u] = -1;
        while (!st.empty()) {
            int x = st.back();
            st.pop_back();
            for (int y : adj[x])
                if (par[y] == -2) par[y] = x, st.push_back(y);
        }
        if (par[v] == -2) return {};
        vector<int> p;
        for (int x = v; x != -1; x = par[x]) p.push_back(x);
        reverse(p.begin(), p.end());
        return p;
    }
};

F rand_f() { return {test::rand_int(0, 9), test::rand_int(0, 9)}; }

// Non-commutative path folds, link / cut / lca.
void test_composite() {
    using M = MonoidAffine<mint>;
    int n = test::rand_int(1, 10);
    vector<F> a(n);
    for (auto& f : a) f = rand_f();
    LinkCutTree<LazyNone<M>> lct(a);
    Forest g(n);
    for (int k = 0; k < 100; k++) {
        int type = test::rand_int(0, 5), u = test::rand_int(0, n - 1), v = test::rand_int(0, n - 1);
        auto p = g.path(u, v);
        if (type == 0) {
            if (!p.empty()) continue;
            lct.link(u, v);
            g.adj[u].insert(v), g.adj[v].insert(u);
        } else if (type == 1) {
            if (g.adj[u].empty()) continue;
            int w = *next(g.adj[u].begin(), test::rand_int(0, (int)g.adj[u].size() - 1));
            if (test::rand_int(0, 1)) lct.cut(u, w);
            else lct.cut(w, u);
            g.adj[u].erase(w), g.adj[w].erase(u);
        } else if (type == 2) {
            CHECK_EQ(lct.connected(u, v), !p.empty());
        } else if (type == 3) {
            F x = rand_f();
            lct.set(u, x);
            a[u] = x;
        } else if (type == 4) {
            if (p.empty()) continue;
            int r = test::rand_int(0, n - 1);
            auto pr = g.path(r, u);
            if (pr.empty()) continue;
            // LCA rooted at r: the vertex of path(u, v) closest to r.
            set<int> on(p.begin(), p.end());
            int expect = -1;
            for (int x : pr)
                if (on.count(x)) {
                    expect = x;
                    break;
                }
            CHECK_EQ(lct.lca(r, u, v), expect);
        } else {
            if (p.empty()) continue;
            F expect = M::e();
            for (int x : p) expect = M::op(expect, a[x]);
            CHECK_EQ(lct.query(u, v), expect);
        }
        CHECK_EQ(lct.get(u), a[u]);
    }
}

// Lazy path updates (affine) with sums.
void test_lazy() {
    using S = SumLen<mint>;
    int n = test::rand_int(1, 10);
    vector<mint> a(n);
    vector<S> leaves(n);
    for (int i = 0; i < n; i++) a[i] = test::rand_int(0, 9), leaves[i] = S::leaf(a[i]);
    LinkCutTree<LazyAffineSum<mint>> lct(leaves);
    Forest g(n);
    for (int k = 0; k < 100; k++) {
        int type = test::rand_int(0, 3), u = test::rand_int(0, n - 1), v = test::rand_int(0, n - 1);
        auto p = g.path(u, v);
        if (type == 0) {
            if (!p.empty()) continue;
            lct.link(u, v);
            g.adj[u].insert(v), g.adj[v].insert(u);
        } else if (type == 1) {
            if (g.adj[u].empty()) continue;
            int w = *g.adj[u].begin();
            lct.cut(u, w);
            g.adj[u].erase(w), g.adj[w].erase(u);
        } else if (type == 2) {
            if (p.empty()) continue;
            F f = rand_f();
            lct.apply(u, v, f);
            for (int x : p) a[x] = f.first * a[x] + f.second;
        } else {
            if (p.empty()) continue;
            mint s = 0;
            for (int x : p) s += a[x];
            auto got = lct.query(u, v);
            CHECK_EQ(got.sum, s);
            CHECK_EQ(got.len, mint((int)p.size()));
        }
    }
    for (int i = 0; i < n; i++) CHECK_EQ(lct.get(i).sum, a[i]);
}

int main() {
    for (long long it = 0; it < test::iters(1500); it++) {
        test_composite();
        test_lazy();
    }
    test::pass();
}
