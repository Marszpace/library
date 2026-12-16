// problem: https://judge.yosupo.jp/problem/dynamic_tree_vertex_set_path_composite
#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "ds/monoids.h"
#include "ds/link-cut-tree.h"

using mint = Mint<998244353>;
using M = MonoidAffine<mint>;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<M::T> a(n);
    for (auto& [c, d] : a) cin >> c >> d;
    LinkCutTree<LazyNone<M>> lct(a);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        lct.link(u, v);
    }
    while (q--) {
        int t;
        cin >> t;
        if (t == 0) {
            int u, v, w, x;
            cin >> u >> v >> w >> x;
            lct.cut(u, v);
            lct.link(w, x);
        } else if (t == 1) {
            int p;
            mint c, d;
            cin >> p >> c >> d;
            lct.set(p, {c, d});
        } else {
            int u, v;
            mint x;
            cin >> u >> v >> x;
            cout << M::eval(lct.query(u, v), x) << '\n';
        }
    }
}
