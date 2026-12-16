// problem: https://judge.yosupo.jp/problem/vertex_set_path_composite
#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "ds/segtree.h"
#include "tree/hld.h"

using mint = Mint<998244353>;
using F = pair<mint, mint>;  // x -> a x + b

F then(const F& f, const F& g) { return {f.first * g.first, f.second * g.first + g.second}; }  // f, then g

// Node: composition left-to-right and right-to-left, for ranges walked either way.
struct PathMonoid {
    using T = pair<F, F>;
    static T e() { return {{1, 0}, {1, 0}}; }
    static T op(const T& l, const T& r) { return {then(l.first, r.first), then(r.second, l.second)}; }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<F> f(n);
    for (auto& [a, b] : f) cin >> a >> b;
    vector<vector<int>> adj(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v), adj[v].push_back(u);
    }
    HLD h(adj, 0);
    vector<PathMonoid::T> init(n);
    for (int v = 0; v < n; v++) init[h.pos[v]] = {f[v], f[v]};
    SegTree<PathMonoid> st(init);
    while (q--) {
        int t;
        cin >> t;
        if (t == 0) {
            int p;
            mint c, d;
            cin >> p >> c >> d;
            st.set(h.pos[p], {{c, d}, {c, d}});
        } else {
            int u, v;
            mint x;
            cin >> u >> v >> x;
            F acc = {1, 0};
            for (auto [l, r, up] : h.path(u, v)) {
                auto node = st.query(l, r);
                acc = then(acc, up ? node.second : node.first);
            }
            cout << acc.first * x + acc.second << '\n';
        }
    }
}
